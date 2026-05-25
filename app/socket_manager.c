#include "socket_manager.h"
#include "posInterface.h"
#include "crossCutting.h"

#define SOCKET_CONNECTION_TIMEOUT   5000    // کاهش از 8000 به 5000ms
#define SOCKET_RETRY_INTERVAL       300     // کاهش از 500 به 300ms 
#define SOCKET_MAX_ATTEMPTS         2       // 2 تلاش
#define SOCKET_TIMER_ID             10       

// Socket task status enumeration
typedef enum
{
    SOCKET_TASK_STATUS_IDLE = 0,
    SOCKET_TASK_STATUS_CONNECTING = 1,
    SOCKET_TASK_STATUS_CONNECTED = 2,
    SOCKET_TASK_STATUS_FAILED = 3,
    SOCKET_TASK_STATUS_DESTROY = 4
} SOCKET_TASK_STATUS;

// Socket connection task instance structure
typedef struct
{
    SOCKET_TASK_STATUS taskStatus;
    int titleId;
    char ip[32];
    char port[16];
    int useSsl;
    int socketId;
    int result;
    u32 startConnectTime;
    u32 lastAttemptTime;
    bool taskActive;
    bool connectionInProgress;
    int connectionAttempts;
    int maxAttempts;
    u32 taskTimerId;
    bool forceImmediate;
} SocketTaskInstance;

// Global variables
static SocketTaskInstance *g_socketTask = NULL;
static bool g_socketManagerInitialized = false;

/**
 * Log connection progress
 */
static void logConnectionProgress(SocketTaskInstance *task)
{
    if (task->connectionAttempts <= 1) // فقط لاگ اول
        TraceTxt("Socket connecting to %s:%s attempt %d", task->ip, task->port, task->connectionAttempts);
}

/**
 * Check if connection is healthy
 */
static bool isConnectionHealthy(int socketId)
{
    return (socketId >= 0);
}

/**
 * Handle connection errors
 */
static int handleConnectionError(int result, SocketTaskInstance *task)
{
    if (task->connectionAttempts < task->maxAttempts) {
        task->socketId = -1;
        return SDK_ERR; // Signal for retry
    }
    return result;
}

/**
 * بهینه‌سازی connectSocketBlocking برای سرعت
 */
static int connectSocketBlocking(SocketTaskInstance *task)
{
    char _ip[32] = {0};
    u16 _port = (u16)my_atoi(task->port);
    
    pubRemoveIpAddressLeadingZero(task->ip, strlen(task->ip), _ip);
    
    // تلاش سریع بدون retry داخلی
    int result = commOpenSocket(_ip, _port, task->useSsl, 0, &task->socketId);
    
    if (result == SDK_OK && task->socketId >= 0)
    {
        if (task->useSsl)
        {
            result = commOpenSsl(task->socketId, _ip);
            if (result < 0)
            {
                commCloseSocket(&task->socketId);
                task->socketId = -1;
                return result;
            }
        }
        return SDK_OK;
    }
    
    return result;
}


static void updateSocketTaskStatus(void)
{
    if (g_socketTask == NULL || !g_socketTask->taskActive)
        return;
    
    u32 currentTime = sysGetTicks();
    
    if (currentTime - g_socketTask->startConnectTime > SOCKET_CONNECTION_TIMEOUT)
    {
        g_socketTask->taskStatus = SOCKET_TASK_STATUS_FAILED;
        g_socketTask->connectionInProgress = false;
        g_socketTask->result = SDK_TIME_OUT;
        return;
    }
    
    switch (g_socketTask->taskStatus)
    {
        case SOCKET_TASK_STATUS_IDLE:
            g_socketTask->taskStatus = SOCKET_TASK_STATUS_CONNECTING;
            g_socketTask->connectionInProgress = true;
            g_socketTask->connectionAttempts = 0;
            break;
            
        case SOCKET_TASK_STATUS_CONNECTING:
            if (g_socketTask->connectionAttempts > 0 && 
                (currentTime - g_socketTask->lastAttemptTime < SOCKET_RETRY_INTERVAL))
            {
                return; 
            }
            
            if (g_socketTask->connectionAttempts < g_socketTask->maxAttempts)
            {
                logConnectionProgress(g_socketTask);
                int result = connectSocketBlocking(g_socketTask);
                g_socketTask->connectionAttempts++;
                g_socketTask->lastAttemptTime = currentTime;
                
                if (result == SDK_OK && g_socketTask->socketId >= 0)
                {
                    if (isConnectionHealthy(g_socketTask->socketId))
                    {
                        TraceTxt("Socket connected after %d attempts: %d", 
                                 g_socketTask->connectionAttempts, g_socketTask->socketId);
                        g_socketTask->taskStatus = SOCKET_TASK_STATUS_CONNECTED;
                        g_socketTask->connectionInProgress = false;
                        g_socketTask->result = SDK_OK;
                    }
                    else
                    {
                        if (g_socketTask->useSsl)
                            commCloseSsl();
                        commCloseSocket(&g_socketTask->socketId);
                        g_socketTask->socketId = -1;
                    }
                }
                else
                {
                    result = handleConnectionError(result, g_socketTask);
                    if (result != SDK_ERR)
                    {
                        g_socketTask->taskStatus = SOCKET_TASK_STATUS_FAILED;
                        g_socketTask->connectionInProgress = false;
                        g_socketTask->result = result;
                    }
                }
            }
            else
            {
                TraceTxt("Socket failed after %d attempts", g_socketTask->connectionAttempts);
                g_socketTask->taskStatus = SOCKET_TASK_STATUS_FAILED;
                g_socketTask->connectionInProgress = false;
                g_socketTask->result = SDK_ERR;
            }
            break;
            
        case SOCKET_TASK_STATUS_CONNECTED:
        case SOCKET_TASK_STATUS_FAILED:
        case SOCKET_TASK_STATUS_DESTROY:
        default:
            break;
    }
}


int getReadySocket(void)
{
    if (g_socketTask != NULL && g_socketTask->taskActive)
    {
        if (g_socketTask->taskStatus == SOCKET_TASK_STATUS_CONNECTED && g_socketTask->socketId >= 0)
        {
            TraceTxt("====> Socket ready from cache: %d", g_socketTask->socketId);
            return g_socketTask->socketId; 
        }
        
        if (g_socketTask->taskStatus == SOCKET_TASK_STATUS_IDLE)
        {
            char _ip[32] = {0};
            u16 _port = (u16)my_atoi(g_socketTask->port);
            pubRemoveIpAddressLeadingZero(g_socketTask->ip, strlen(g_socketTask->ip), _ip);
            
            int result = commOpenSocket(_ip, _port, g_socketTask->useSsl, 0, &g_socketTask->socketId);
            if (result == SDK_OK && g_socketTask->socketId >= 0)
            {
                if (g_socketTask->useSsl)
                {
                    result = commOpenSsl(g_socketTask->socketId, _ip);
                    if (result < 0)
                    {
                        commCloseSocket(&g_socketTask->socketId);
                        g_socketTask->socketId = -1;
                        goto fallback_direct;
                    }
                }
                g_socketTask->taskStatus = SOCKET_TASK_STATUS_CONNECTED;
                TraceTxt("====> Socket connected from idle: %d", g_socketTask->socketId);
                return g_socketTask->socketId;
            }
        }
        
        if (g_socketTask->taskStatus == SOCKET_TASK_STATUS_CONNECTING)
        {
            if (g_socketTask->socketId >= 0)
            {
                TraceTxt("====> Socket ready from connecting: %d", g_socketTask->socketId);
                g_socketTask->taskStatus = SOCKET_TASK_STATUS_CONNECTED;
                return g_socketTask->socketId;
            }
        }
    }
    
    fallback_direct:
    TraceTxt("====> Creating direct socket connection");
    char _ip[32] = {0};
    u16 _port = (u16)my_atoi(setting.SWPort);
    pubRemoveIpAddressLeadingZero(setting.SWIP, strlen(setting.SWIP), _ip);
    
    int socketId = -1;
    int result = commOpenSocket(_ip, _port, setting.useSsl, 0, &socketId);
    if (result == SDK_OK && socketId >= 0)
    {
        if (setting.useSsl)
        {
            result = commOpenSsl(socketId, _ip);
            if (result < 0)
            {
                commCloseSocket(&socketId);
                TraceTxt("====> SSL connection failed");
                return -1;
            }
        }
        
        sockFd = socketId;
        TraceTxt("====> Direct socket created: %d", socketId);
        
        if (g_socketTask != NULL && g_socketTask->taskActive)
        {
            if (g_socketTask->socketId >= 0 && g_socketTask->socketId != socketId)
            {
                if (g_socketTask->useSsl)
                    commCloseSsl();
                commCloseSocket(&g_socketTask->socketId);
            }
            
            g_socketTask->socketId = socketId;
            g_socketTask->taskStatus = SOCKET_TASK_STATUS_CONNECTED;
        }
        
        return socketId;
    }
    
    TraceTxt("====> Socket creation failed: %d", result);
    return -1;
}


void processSocketManager(void)
{
    if (g_socketTask != NULL && g_socketTask->taskActive)
    {
        if (g_socketTask->taskStatus == SOCKET_TASK_STATUS_CONNECTING)
        {
            updateSocketTaskStatus();
        }
        
        if (g_socketTask->taskStatus == SOCKET_TASK_STATUS_FAILED)
        {
            static u32 lastCleanup = 0;
            u32 now = sysGetTicks();
            if (now - lastCleanup > 10000)
            {
                closePreInitializedSocket();
                lastCleanup = now;
            }
        }
    }
}


void initSocketManager(void)
{
    if (g_socketManagerInitialized)
        return;
        
    g_socketTask = NULL;
    g_socketManagerInitialized = true;
}


s32 preInitializeSocketAsync(int titleId, char *ip, char *port, int useSsl)
{
    if (!g_socketManagerInitialized)
    {
        initSocketManager();
    }
    
    if (g_socketTask != NULL)
    {
        closePreInitializedSocket();
    }
    
    if (ip == NULL || port == NULL || strlen(ip) == 0 || strlen(port) == 0)
    {
        return !SDK_OK;
    }
    
    g_socketTask = sdkSysGetMem(sizeof(SocketTaskInstance));
    if (g_socketTask == NULL)
    {
        return !SDK_OK;
    }
    
    memset(g_socketTask, 0, sizeof(SocketTaskInstance));
    g_socketTask->titleId = titleId;
    strncpy(g_socketTask->ip, ip, sizeof(g_socketTask->ip) - 1);
    strncpy(g_socketTask->port, port, sizeof(g_socketTask->port) - 1);
    g_socketTask->useSsl = useSsl;
    g_socketTask->socketId = -1;
    g_socketTask->taskStatus = SOCKET_TASK_STATUS_IDLE;
    g_socketTask->result = SDK_ERR;
    g_socketTask->taskActive = true;
    g_socketTask->connectionInProgress = false;
    g_socketTask->connectionAttempts = 0;
    g_socketTask->maxAttempts = SOCKET_MAX_ATTEMPTS;
    g_socketTask->startConnectTime = sysGetTicks();
    g_socketTask->lastAttemptTime = sysGetTicks();
    g_socketTask->taskTimerId = SOCKET_TIMER_ID;
    g_socketTask->forceImmediate = false;
    
    return SDK_OK;
}

/**
 * Close and cleanup pre-initialized socket
 */
void closePreInitializedSocket(void)
{
    if (g_socketTask == NULL)
        return;
    
    TraceTxt("Closing pre-initialized socket (status: %d, socket: %d)", 
             g_socketTask->taskStatus, g_socketTask->socketId);
    
    if (g_socketTask->socketId >= 0)
    {
        if (g_socketTask->useSsl)
        {
            commCloseSsl();
        }
        commCloseSocket(&g_socketTask->socketId);
        g_socketTask->socketId = -1;
    }
    
    g_socketTask->taskActive = false;
    g_socketTask->connectionInProgress = false;
    
    sdkSysFreeMem(g_socketTask);
    g_socketTask = NULL;
    
    TraceTxt("Socket cleanup completed");
}

/**
 * Check if pre-initialized socket is ready
 */
bool isPreSocketReady(void)
{
    if (g_socketTask == NULL || !g_socketTask->taskActive)
        return false;
    
    return (g_socketTask->taskStatus == SOCKET_TASK_STATUS_CONNECTED && g_socketTask->socketId >= 0);
}

/**
 * Check connection status
 */
int getConnectionStatus(void)
{
    if (g_socketTask == NULL || !g_socketTask->taskActive)
        return -1;
    
    switch (g_socketTask->taskStatus)
    {
        case SOCKET_TASK_STATUS_CONNECTED:
            return 0; // Ready
        case SOCKET_TASK_STATUS_CONNECTING:
            return 1; // Connecting
        case SOCKET_TASK_STATUS_FAILED:
        case SOCKET_TASK_STATUS_IDLE:
        case SOCKET_TASK_STATUS_DESTROY:
        default:
            return -1; // Failed or idle
    }
}

/**
 * Get connection progress info
 */
int getConnectionProgress(int *attempts, int *elapsedMs)
{
    if (g_socketTask == NULL || !g_socketTask->taskActive)
        return -1;
    
    if (attempts != NULL)
        *attempts = g_socketTask->connectionAttempts;
    
    if (elapsedMs != NULL)
        *elapsedMs = sysGetTicks() - g_socketTask->startConnectTime;
    
    return g_socketTask->taskStatus;
}

/**
 * Force immediate connection attempt
 */
s32 forceSocketConnection(void)
{
    if (g_socketTask == NULL || !g_socketTask->taskActive)
        return !SDK_OK;
    
    TraceTxt("Forcing immediate socket connection");
    g_socketTask->forceImmediate = true;
    updateSocketTaskStatus();
    
    return (g_socketTask->taskStatus == SOCKET_TASK_STATUS_CONNECTED) ? SDK_OK : SDK_ERR;
}

/**
 * Get socket manager diagnostics
 */
void socketManagerDiagnostics(void)
{
    if (g_socketTask == NULL) {
        TraceTxt("Socket Manager: No active task");
        return;
    }
    
    u32 elapsed = sysGetTicks() - g_socketTask->startConnectTime;
    TraceTxt("Socket: Status=%d, ID=%d, Attempts=%d/%d, Elapsed=%dms", 
             g_socketTask->taskStatus, g_socketTask->socketId, 
             g_socketTask->connectionAttempts, g_socketTask->maxAttempts, elapsed);
}


void gracefulSocketManagerShutdown(void)
{
    if (g_socketTask == NULL) {
        return;
    }
    
    if (g_socketTask->socketId >= 0 && g_socketTask->useSsl) {
        commCloseSsl();
    }
    
    if (g_socketTask->socketId >= 0) {
        commCloseSocket(&g_socketTask->socketId);
    }
    
    g_socketTask->taskActive = false;
    g_socketTask->connectionInProgress = false;
    
    sdkSysFreeMem(g_socketTask);
    g_socketTask = NULL;
    
    g_socketManagerInitialized = false;
    
    TraceTxt("Socket manager shutdown completed");
}


bool isSocketManagerInitialized(void)
{
    return g_socketManagerInitialized;
}


int getCurrentSocketId(void)
{
    if (g_socketTask == NULL)
        return -1;
    
    return g_socketTask->socketId;
}