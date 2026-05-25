#include "LibGlobal.h"

SocketInfo gSocketInfo = {0};

void libCommDestroyLinkById(SocketInfo *sockInfo)
{
    sdkNetCloseSocket(sockInfo->socketId);
    memset(sockInfo, 0, sizeof(SocketInfo));
}

void libCommDestroyLink(void)
{
    libCommDestroyLinkById(&gSocketInfo);
}
