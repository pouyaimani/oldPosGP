#ifndef LIB_COMMU_H
#define LIB_COMMU_H

#define MAX_NET_BUF 2048

typedef struct _SocketInfo
{
    u32 socketId;
    u8 commMode;
    bool isSslRequest;
    s8 address[64];
    u32 addressPort;
    u8 socketType;
} SocketInfo;

extern SocketInfo gSocketInfo;

void libCommDestroyLinkById(SocketInfo *sockInfo);

void libCommDestroyLink(void);



#endif
