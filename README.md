# C++ TCP Server Library

A tutorial-guided Windows C++ prototype that explores accepting TCP connections, tracking clients and framing messages from a byte stream. I wrote the code in this excerpt while following the Udemy course **Advanced TCP/IP Socket Programming in C/C++ ( Posix )**, as titled in the local course notes. The course teaches POSIX sockets. This implementation uses Windows Winsock.

## What the excerpt shows

- `TcpServerController` configures the listener and callback interfaces. `TcpNewConnectionAcceptor` accepts IPv4 connections on a worker thread.
- `TcpClientDbManager` tracks client records in memory. `TcpClientServiceManager` is designed to monitor sockets with Winsock `select` and hand received bytes to the framing layer.
- `TcpMsgDemarcar` and `TcpMsgFixedSizeDemarcar` show the intended buffering and fixed-size framing path. The acceptor configures 27-byte frames. Variable-size and pattern framing appear as enum values only.
- `testapp.cpp` configures a loopback server with logging callbacks. `Client/tcp_client.cpp` is a separate loopback client example.

## Requirements and limitations

The original server targets a Windows C++ toolchain with the Windows SDK, Winsock 2 headers and `ws2_32.lib`, standard C++ threads and containers, and the project root on the include path. The server and client examples have separate `main` functions. This source excerpt cannot be built as a standalone server. It omits `ByteCircularBuffer.h` and `ByteCircularBuffer.cpp`, which I believe were supplied by the course instructor and which the framing code references.

Static review found mismatched method signatures in the framing classes and inconsistent client selection in the receive loop. The controller's shutdown method is a stub, and the blocking worker loops lack a complete shutdown and disconnect path. The client sends a five-byte greeting, which falls short of a 27-byte frame. Build and runtime behavior are unverified.
