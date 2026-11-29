#pragma once
#include <vector>
#include "TcpClient.h"
class TcpServerController;


class TcpClientDbManager {
private:
	std::vector<TcpClient*> tcp_client_db;

public:
	TcpServerController* tcp_ctrlr;

	TcpClientDbManager(TcpServerController*);
	~TcpClientDbManager();

	void StartTcpClientDbMgrInit();

	void AddClienttoDB(TcpClient* tcp_client);

	void DisplayClientDb();
};