/**
* @file  SdkNet.h
* @brief Network access related control functions
* @author   zzx
* @date     2021-07-06
* @copyright Shenzhen Trendit Technology Co., LTD.
* @attention Recommended interface for linux systems
*/

#include "ddiglobal.h"

#ifndef _SDK_NET_H_
#define _SDK_NET_H_

#define SDK_NET_OK                      0                           ///<NET function returns success
#define SDK_NET_ERR_BASE                -1000                       ///<NET function returns a failure start error
#define SDK_NET_ERR_INPUT               SDK_NET_ERR_BASE - 1        ///<Input parameter error
#define SDK_NET_ERR_TIMEOUT             SDK_NET_ERR_BASE - 2        ///<Timeout

/**
 *  Socket NIC Type
 */
typedef enum
{
    SOCKET_ROUTE_CELLULAR,              ///<Cellular Networks
    SOCKET_ROUTE_WIFI,                  ///<WIFI
    SOCKET_ROUTE_ETH,                   ///<Ethernet
} SOCKET_ROUTE;

/**
 * socket protocol family
 */
typedef enum
{
    SOCKET_AF_INET = 0,                 ///<Arpa（TCP/IP） Network Communication Protocol (IPV4)
    SOCKET_AF_INET6,                    ///<IPV6
    SOCKET_AF_UNIX,                     ///<UNIX domain protocol (file system sockets) (or AF_LOCAL, Unix domain sockets)
    SOCKET_AF_ISO,                      ///<ISO Standard protocols
    SOCKET_AF_NS,                       ///<Xerox Network System Protocol
    SOCKET_AF_IPX,                      ///<Novell IPX Protocol
    SOCKET_AF_APPLETALK,                ///<Appletalk DDS
    SOCKET_AF_ROUTE,                    ///<Routed sockets
    SOCKET_AF_KEY,                      ///<Key sockets
} SOCKET_FAMILY;

/**
 * socket type
 */
typedef enum
{
    SOCKET_STREAM,                      ///<Byte Streaming Sockets (TCP)
    SOCKET_DGRAM,                       ///<Datagram sockets (UDP)
    SOCKET_SEQPACKET,                   ///<Ordered Grouped Sockets
    SOCKET_RAW,                         ///<Raw sockets
} SDK_SOCKET_TYPE;

/**
 * socket status
 */
typedef enum
{
    SOCKET_STATUS_CONNECTING,            ///<Connecting 
    SOCKET_STATUS_CONNECTED,             ///<Connected and can communicate normally
    SOCKET_STATUS_DISCONNECT,            ///<Disconnected
    SOCKET_STATUS_ERR,                   ///<socket error
} SOCKET_STATUS;

/**
 * Device network configuration information
 */
typedef struct
{
    SOCKET_ROUTE mSocketRoute;          ///<NIC type for creating sockets
    char mHostIp[20 + 1];             ///<Local IP information
    char mMask[20 + 1];               ///<Mask information
    char mGateWay[20 + 1];            ///<Gateway Info
    char mDns[20 + 1];                ///<DNS server address
} DeviceNetInfo;

/**
 *socket address infor
 */
typedef struct
{
    SOCKET_FAMILY mFamily;             ///<Protocol Family
    char mIp[64];                    ///<IP
    uint16_t mPort;                    ///<port
}SockAddr;

/**
 * Set the network communication NIC type
 * @param[in] socketRoute NIC Type
 * @return SDK_NET_OK success
 * @return SDK_NET_ERR_INPUT Parameter error
 */
int32_t sdkNetSetRoute(SOCKET_ROUTE socketRoute);

/**
 * Get network communication NIC type
 * @return NIC Type @ref SOCKET_ROUTE
 */
SOCKET_ROUTE sdkNetGetRoute(void);

/**
 * Set socket address information
 * @param[out] addr socket address information
 * @param[in] ip ip address
 * @param[in] port port
 * @return @ref SDK_NET_OK success
 * @return @ref SDK_NET_ERR_INPUT parameter error
 */
int32_t sdkNetAddrSet(SockAddr *addr, const char *ip, uint16_t port);

/**
 * Get socket address information
 * @param[in] addr socket address information
 * @param[out] ip ip address
 * @param[in] ipLen ip buffer size
 * @param[out] port port
 * @return @ref SDK_NET_OK success
 * @return @ref SDK_NET_ERR_INPUT parameter error
 */
int32_t sdkNetAddrGet(const SockAddr *addr, char *ip, uint32_t ipLen, uint16_t *port);

/**
 * create socket
 * @param[in] addr socket address information
 * @param[in] socketType socket type
 * @return >0 socket id
 * @return @ref SDK_NET_ERR_INPUT parameter error
 */
int32_t sdkNetCreateSocket(const SockAddr *addr, SDK_SOCKET_TYPE socketType);

/**
 * close socket
 * @param[in] socketID socket id
 * @return @ref SDK_NET_OK success
 * @return @ref SDK_NET_ERR_INPUT parameter error
 */
int32_t sdkNetCloseSocket(int32_t socketID);

/**
 * Get socket status
 * @param[in] socketID socket handle
 * @return @ref SOCKET_STATUS_CONNECTING connecting
 * @return @ref SOCKET_STATUS_CONNECTED  connected
 * @return @ref SOCKET_STATUS_DISCONNECT disconnected
 * @return @ref SOCKET_STATUS_ERR socket error
 */
SOCKET_STATUS sdkNetGetSocketStatus(int32_t socketID);

/**
 * Send data
 * @param[in] socketID socket id
 * @param[in] data send data buffer
 * @param[in] dataLen \a data length
 * @param[in] timeOut Timeout time, milliseconds
 * @return >= 0 Actual send length
 * @return @ref SDK_NET_ERR_INPUT parameter error
 */
int32_t sdkNetSocketSend(int32_t socketID, const uint8_t *data, uint32_t dataLen, uint32_t timeOut);

/**
 * receive data
 * @param[in] socketID socket id
 * @param[out] data receive data buffer
 * @param[in] dataLen \a data length
 * @return >= 0 Actual receiving length
 * @return @ref SDK_NET_ERR_INPUT parameter error
 */
int32_t sdkNetSocketRecv(int32_t socketID, uint8_t *data, uint32_t dataLen);

/**
 * Get device network infor
 * @param[out] deviceNetInfo network infor
 * @return @ref SDK_NET_OK success
 * @return @ref SDK_NET_ERR_INPUT parameter error
 */
int32_t sdkNetGetDeviceNetInfo(DeviceNetInfo *deviceNetInfo);

/**
 * ping destination host
 * @param[in] ip destination host ip address
 * @param[in] timeOut Timeout time, unit (s)
 * @param[in] size send data size
 * @return >=0 Time spent on ping (ms)
 * @return @ref SDK_NET_ERR_INPUT parameter error
 * @attention This function will block\a timeOut seconds before returning
 */
int32_t sdkNetPing(const char *ip, int32_t size, uint32_t timeOut);

/**
 * Extended function, refer to the corresponding cmd to use
 * @param[in] cmd command
 * @param[in] paramIn Input parameter, you can pass in the address of the structure pointer
 * @param[out] paramOut Output parameter, you can pass in the address of the structure pointer
 * @return SDK_NET_OK success，Others are error codes
 * @attention Subsequent expansion, not used yet
 */
int32_t sdkNetIoctl(uint8_t cmd, uintptr_t paramIn, uintptr_t paramOut);

#endif
