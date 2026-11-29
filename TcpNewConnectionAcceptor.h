#pragma once
#include <thread>
#include "network_utils.h"
class TcpServerController;


class TcpNewConnectionAcceptor {
private:
	SOCKET accept_fd;
	std::thread accept_new_conn_thread;

public:
	TcpServerController* tcp_ctrlr;

	TcpNewConnectionAcceptor(TcpServerController*);
	~TcpNewConnectionAcceptor();


	void StartTcpNewConnectionAcceptorThread();
	void StartTcpNewConnectionAcceptorThreadInternal();
};