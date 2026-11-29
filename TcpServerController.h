#pragma once
#include <stdint.h>
#include <string>

#include "TcpClient.h"

class TcpNewConnectionAcceptor;
class TcpClientDbManager;
class TcpClientServiceManager;

class TcpServerController {
private:
	TcpNewConnectionAcceptor* tcp_new_conn_acc;
	TcpClientDbManager* tcp_client_db_mgr;
	TcpClientServiceManager* tcp_client_svc_mgr;



public:
	uint32_t ip_addr;
	uint16_t port_no;
	std::string name;


	void (*client_connected)(const TcpServerController*, const TcpClient*);
	void (*client_disconnected)(const TcpServerController*, const TcpClient*);
	void (*client_msg_recvd)(const TcpServerController*, const TcpClient*,  char*, uint16_t*);


	void SetServerNotifCallbacks(
		void (*client_connected)(const TcpServerController*, const TcpClient*),
		void (*client_disconnected)(const TcpServerController*, const TcpClient*),
		void (*client_msg_recvd)(const TcpServerController*, const TcpClient*,  char*, uint16_t*));


	TcpServerController(std::string ip_addr, uint16_t port_no, std::string name);
	~TcpServerController();
	void Start();
	void Stop();
	void ProcessNewClient(TcpClient* tcp_client);
	void Display();






};