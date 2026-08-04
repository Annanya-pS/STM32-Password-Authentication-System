#include "protocol.h"
#include "auth.h"

void ProcessPacket(char *packet)
{
    HandleState(packet);
}
