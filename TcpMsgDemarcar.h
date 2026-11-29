#pragma once

#include <string>
#include <iostream>
#include <stdint.h>
#define DEFAULT_CBC_SIZE 10240

typedef enum
{
    TCP_DEMARCAR_NONE,
    TCP_DEMARCAR_FIXES_SIZE,
    TCP_DEMARCAR_VARIABLE_SIZE,
    TCP_DEMARCAR_PATTERN
} TcpMsgDemarcarType;

typedef struct ByteCircularBuffer_ ByteCircularBuffer_t;
class TcpClient;

class TcpMsgDemarcar
{
private:
protected:
    ByteCircularBuffer_t *bcb;
    unsigned char *buffer;

public:
     bool IsBufferReadyToFlush() = 0;
     bool ProcessClientMsg(TcpClient *) = 0;

    TcpMsgDemarcar(uint16_t circular_buffer_len);
    TcpMsgDemarcar();

    ~TcpMsgDemarcar();

    void Destroy();
    void ProccessMsg(TcpClient *, unsigned char *msg_recevd, uint16_t msg_size);
};