#include "TcpClientDbManager.h"
#include "network_utils.h"

TcpClientDbManager::TcpClientDbManager(TcpServerController* tcp_ctrlr)
{
	this->tcp_ctrlr = tcp_ctrlr;
}

TcpClientDbManager::~TcpClientDbManager()
{
}

void TcpClientDbManager::StartTcpClientDbMgrInit() {

}

void TcpClientDbManager::AddClienttoDB(TcpClient* tcp_client)
{
	this->tcp_client_db.push_back(tcp_client);
}

void TcpClientDbManager::DisplayClientDb()
{
	for (auto& t : tcp_client_db)
	{
		printf("IP Address is: [%s]\n", network_convert_ip_n_to_p(t->ip_addr).c_str());
		printf("Port is: [%d]\n", htons(t->port_no));
		printf("-------------------------------------\n");
	}

}
