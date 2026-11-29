#pragma once

#include <stdint.h>
#include "TcpMsgDemarcar.h"
class TcpClient;

class TcpMsgFixedSizeDemarcar : public TcpMsgDemarcar
{

private:
    uint16_t msg_fixed_size;

public:
bool IsBufferReadyToFlush();
void ProccessClientMsg(TcpClient* tcp_client);

TcpMsgFixedSizeDemarcar(uint16_t fixed_size);

void Destroy();
};