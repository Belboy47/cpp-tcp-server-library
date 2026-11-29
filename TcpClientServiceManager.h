#pragma once
#include "network_utils.h"
#include "TcpServerController.h"
#include <vector>
#include <thread>
#include <atomic>
class TcpServerController;
class TcpClientDbMananger;
class TcpClient;

class TcpClientServiceManager {
private:
	int max_fd;
	fd_set active_fd_set;
	fd_set backup_fd_set;
	std::thread client_svc_mgr_thread;
	std::vector<TcpClient*> tcp_client_db;
	std::atomic_bool  should_stop;

public:
	TcpClient* tcp_client;
	TcpServerController* tcp_ctrlr;
	TcpClientServiceManager(TcpServerController*);
	~TcpClientServiceManager();

	void StartTcpClientServiceManagerThreadInternal();
	void StartTcpClientServiceManagerThread();
	void ClientFDStartListen(TcpClient* tcp_client);

	int GetMaxFD();

	void CopyClientDBtoFDSet(fd_set*);

	void StopTcpClientServiceManagerThread();


	void AddClientToDB(TcpClient*);
};