#pragma once
#include <stdint.h>
#include "network_utils.h"

class TcpServerController;
class TcpMsgDemarcar;

#define MAX_CLIENT_BUFFER_SIZE 1024

class TcpClient
{
private:
public:
	uint32_t ip_addr;
	uint16_t port_no;
	SOCKET comm_fd;
	TcpServerController *tcp_ctrl;
	TcpMsgDemarcar *msgd;
	TcpClient(uint32_t ip_addr, uint16_t port_no);
};