#pragma once
#include <string>
#include <cstdint>
#include <WinSock2.h>
#include <WS2tcpip.h>

#pragma comment(lib, "ws2_32.lib") // links ws2_32.lib automatically

void wsa_initilize();
void wsa_cleanup();

uint32_t network_convert_ip_p_to_n(const char* ip_in_str);

std::string network_convert_ip_n_to_p(uint32_t ip_in_network);