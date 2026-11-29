#include "network_utils.h"



uint32_t network_convert_ip_p_to_n(const char* ip_in_str)
{
	sockaddr_in ip_in_network;
	inet_pton(AF_INET, ip_in_str, &ip_in_network.sin_addr);

	return ip_in_network.sin_addr.S_un.S_addr;
}

std::string network_convert_ip_n_to_p(uint32_t ip_in_network)
{
	char ip_str_len[INET_ADDRSTRLEN];

	inet_ntop(AF_INET, &ip_in_network, ip_str_len, INET_ADDRSTRLEN);

	return std::string(ip_str_len);
}




void wsa_initilize()
{
	WSADATA wsaData;
	int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (result != 0) {
		printf("WSAStartup failed: %d\n", result);
		exit(1);
	}
}

void wsa_cleanup() {
	WSACleanup();
}