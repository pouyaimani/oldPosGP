#ifndef _SOCKET_MANAGER_H_
#define _SOCKET_MANAGER_H_

#include "typedefine.h"

/**
 * Initialize socket manager with enhanced GPRS reliability features
 */
void initSocketManager(void);

/**
 * Pre-initialize socket connection asynchronously with enhanced error handling
 * @param titleId UI title for user feedback
 * @param ip Target IP address
 * @param port Target port
 * @param useSsl Whether to use SSL
 * @return SDK_OK on success, error code on failure
 */
s32 preInitializeSocketAsync(int titleId, char *ip, char *port, int useSsl);

/**
 * Get ready socket with enhanced reliability
 * Includes automatic retry, GPRS module reset, and WiFi fallback
 * @return socket ID if ready, -1 if not ready or failed
 */
int getReadySocket(void);

/**
 * Process socket manager state machine
 * Call this periodically from main loop
 */
void processSocketManager(void);

/**
 * Close and cleanup socket connection
 */
void closePreInitializedSocket(void);

/**
 * Check if socket connection is healthy
 * @return 1 if socket is connected and stable, 0 otherwise
 */
int isSocketHealthy(void);

/**
 * Get current signal quality (cached value)
 * @return signal quality in dBm, -999 if unavailable
 */
int getSocketSignalQuality(void);

/**
 * Enable or disable WiFi fallback when GPRS fails
 * @param enabled 1 to enable WiFi fallback, 0 to disable
 */
void setWifiFallbackEnabled(int enabled);

/**
 * Get human-readable socket status string for debugging
 * @return status string
 */
const char* getSocketStatusString(void);

#endif