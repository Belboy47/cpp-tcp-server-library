#include "TcpNewConnectionAcceptor.h"
#include "TcpServerController.h"
#include "network_utils.h"
#include "TcpClient.h"
#include "TcpMsgDemarcar.h"
#include "TcpMsgFixedSizeDemarcar.h"

TcpNewConnectionAcceptor::TcpNewConnectionAcceptor(TcpServerController *tcp_ctrlr)
{

    this->accept_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (this->accept_fd < 0)
    {
        printf("Could not create Accept FD \n");
        exit(1);
    }

    this->tcp_ctrlr = tcp_ctrlr;
}

TcpNewConnectionAcceptor::~TcpNewConnectionAcceptor()
{
}

static void tcp_listen_for_new_connections(void *arg)
{
    TcpNewConnectionAcceptor *tcp_new_conn_acc = (TcpNewConnectionAcceptor *)arg;
    tcp_new_conn_acc->StartTcpNewConnectionAcceptorThreadInternal();
}

void TcpNewConnectionAcceptor::StartTcpNewConnectionAcceptorThread()
{
    this->accept_new_conn_thread = std::thread(tcp_listen_for_new_connections, (void *)this);
    printf("Service Started: StartTcpNewConnectionAcceptorThread\n");
}

void TcpNewConnectionAcceptor::StartTcpNewConnectionAcceptorThreadInternal()
{
    int opt = 1;
    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(this->tcp_ctrlr->port_no);
    server_addr.sin_addr.S_un.S_addr = this->tcp_ctrlr->ip_addr;

    if (setsockopt(this->accept_fd, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt)) < 0)
    {
        printf("setsockopt Failed.\n");
        closesocket(this->accept_fd);
        WSACleanup();
        exit(1);
    }

    // Bind with error checking
    if (bind(this->accept_fd, (sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        printf("Bind failed with error: %d\n", WSAGetLastError());
        closesocket(this->accept_fd);
        WSACleanup();
        exit(1);
    }

    // Listen with error checking and correct parameter
    if (listen(this->accept_fd, 5) < 0)
    {
        printf("Listen failed with error: %d\n", WSAGetLastError());
        closesocket(this->accept_fd);
        WSACleanup();
        exit(1);
    }

    sockaddr_in client_addr;
    SOCKET comm_sock_fd;
    socklen_t addr_len = sizeof(client_addr); // Initialize this properly

    while (true)
    {
        comm_sock_fd = accept(this->accept_fd, (sockaddr *)&client_addr, &addr_len);
        if (comm_sock_fd < 0)
        {
            printf("Error in Accepting New Connections: %d\n", WSAGetLastError());
            continue;
        }
        TcpClient *tcp_client = new TcpClient(client_addr.sin_addr.S_un.S_addr, client_addr.sin_port);

        tcp_client->tcp_ctrl = this->tcp_ctrlr;
        tcp_client->comm_fd = comm_sock_fd;

        if (this->tcp_ctrlr->client_connected)
            this->tcp_ctrlr->client_connected(this->tcp_ctrlr, tcp_client);

        tcp_client->msgd = new TcpMsgFixedSizeDemarcar(27);

        this->tcp_ctrlr->ProcessNewClient(tcp_client);

        printf("Connection Accepted from Client [%s,%d]\n",
               network_convert_ip_n_to_p(client_addr.sin_addr.S_un.S_addr).c_str(),
               ntohs(client_addr.sin_port)); // Use ntohs() for port
    }
}
