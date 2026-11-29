#include "TcpMsgFixedSizeDemarcar.h"

#include <assert.h>
#include "TcpMsgDemarcar.h"
#include "TcpClient.h"
#include "TcpServerController.h"
#include "ByteCircularBuffer.h"

TcpMsgFixedSizeDemarcar::TcpMsgFixedSizeDemarcar(uint16_t msg_fixed_size)
{
    TcpMsgDemarcar(DEFAULT_CBC_SIZE);
    this->msg_fixed_size = msg_fixed_size;
}

bool TcpMsgFixedSizeDemarcar::IsBufferReadyToFlush()
{

    if ((this->TcpMsgDemarcar::bcb->current_size / this->msg_fixed_size) > 0)
        return true;

    return false;
}

void TcpMsgFixedSizeDemarcar::Destroy()
{
    this->TcpMsgDemarcar::Destroy();
}

void TcpMsgFixedSizeDemarcar::ProccessClientMsg(TcpClient *tcp_client)
{

    uint16_t bytes_read;

    if (!this->IsBufferReadyToFlush())
        return;

    while (bytes_read = BCBRead(this->TcpMsgDemarcar::bcb, this->TcpMsgDemarcar::buffer,
                                this->msg_fixed_size, true))
    {
        tcp_client->tcp_ctrl->client_msg_recvd(
            tcp_client->tcp_ctrl, tcp_client, (char *)this->TcpMsgDemarcar::buffer, &bytes_read);
    }
}
