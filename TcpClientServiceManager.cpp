#include "TcpClientServiceManager.h"
#include <chrono>
#include <iostream>
#include <TcpMsgDemarcar.h>

char client_recv_buffer[MAX_CLIENT_BUFFER_SIZE];

TcpClientServiceManager::TcpClientServiceManager(TcpServerController *tcp_ctrlr)
{
	this->tcp_ctrlr = tcp_ctrlr;
	this->max_fd = 0;
	FD_ZERO(&this->backup_fd_set);

	this->should_stop = false;
}

TcpClientServiceManager::~TcpClientServiceManager()
{
}

void TcpClientServiceManager::StartTcpClientServiceManagerThreadInternal()
{
	int rcv_bytes;
	TcpClient *tcp_client, *next_tcp_client;
	sockaddr_in client_addr;

	socklen_t addr_len = sizeof(client_addr);

	while (!should_stop)
	{
		FD_ZERO(&this->active_fd_set);
		memcpy(&this->active_fd_set, &this->backup_fd_set, sizeof(fd_set));
		if (!max_fd)
			continue;
		// problem with select function returning -1 was at first active_fd_set is empty
		int result = select(this->max_fd + 1, &this->active_fd_set, 0, 0, 0);

		for (auto &t : this->tcp_client_db)
		{
			if (FD_ISSET(t->comm_fd, &this->active_fd_set))
			{
				if ((rcv_bytes = recvfrom(t->comm_fd, client_recv_buffer,
										  MAX_CLIENT_BUFFER_SIZE, 0, (sockaddr *)&client_addr, &addr_len)) > 0)

					if (tcp_client->msgd)
					{
						tcp_client->msgd->ProccessMsg(this->tcp_client, (unsigned char *)client_recv_buffer, rcv_bytes);
					}

					else if (this->tcp_ctrlr->client_msg_recvd)
					{
						this->tcp_ctrlr->client_msg_recvd(this->tcp_ctrlr, t, client_recv_buffer, (uint16_t *)&rcv_bytes);
					}
			}
		}
	}
}

void TcpClientServiceManager::StartTcpClientServiceManagerThread()
{
	should_stop = false;
	this->client_svc_mgr_thread = std::thread([this]()
											  { this->StartTcpClientServiceManagerThreadInternal(); });
}

int TcpClientServiceManager::GetMaxFD()
{
	int biggest_fd{0};
	for (auto &t : tcp_client_db)
	{
		if (biggest_fd < t->comm_fd)
			biggest_fd = t->comm_fd;
	}
	return biggest_fd;
}

void TcpClientServiceManager::CopyClientDBtoFDSet(fd_set *set_of_fd)
{
	for (auto &t : tcp_client_db)
	{
		FD_SET(t->comm_fd, set_of_fd);
	}
}

void TcpClientServiceManager::StopTcpClientServiceManagerThread()
{
	if (this->client_svc_mgr_thread.joinable())
	{
		should_stop = true;
		this->client_svc_mgr_thread.join();
	}
}

void TcpClientServiceManager::AddClientToDB(TcpClient *tcp_client)
{

	this->tcp_client_db.push_back(tcp_client);

	this->max_fd = this->GetMaxFD();

	FD_ZERO(&this->backup_fd_set);
	this->CopyClientDBtoFDSet(&this->backup_fd_set);

	printf("New TCP Client Added to Database.\n");
}

void TcpClientServiceManager::ClientFDStartListen(TcpClient *tcp_client)
{
	this->tcp_client = tcp_client;

	this->StopTcpClientServiceManagerThread();

	this->AddClientToDB(tcp_client);

	this->StartTcpClientServiceManagerThread();
}