#include "ajar.h"

void check_port(const std::string& ip, int type, int port) {
    auto start_time = std::chrono::steady_clock::now();

    sockaddr_in target{};
    target.sin_family = AF_INET;

    if (inet_pton(AF_INET, ip.c_str(), &target.sin_addr) != 1) {
        std::cerr << "Invalid IPv4 address.\n";
        return;
    }

    if (type == 1) {
        for (int ports : basic_ports) {
            SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

            if (sock == INVALID_SOCKET) {
                std::cerr << "Socket creation failed.\n";
                return;
            }

            target.sin_port = htons(static_cast<u_short>(ports));

            u_long mode = 1;

            if (ioctlsocket(sock, FIONBIO, &mode) == SOCKET_ERROR) {
                std::cerr << "Failed to enable non-blocking mode.\n";
                closesocket(sock);
                return;
            }

            int connection_result = connect(
                sock,
                reinterpret_cast<sockaddr*>(&target),
                sizeof(target)
            );

            if (connection_result == 0) {
                std::cout << "Port " << ports << " is open.\n";
            }
            else if (WSAGetLastError() == WSAEWOULDBLOCK) {
                fd_set write_set;
                fd_set error_set;

                FD_ZERO(&write_set);
                FD_ZERO(&error_set);

                FD_SET(sock, &write_set);
                FD_SET(sock, &error_set);

                timeval timeout{};
                timeout.tv_sec = 3;
                timeout.tv_usec = 0;

                int result = select(
                    0,
                    nullptr,
                    &write_set,
                    &error_set,
                    &timeout
                );

                if (result > 0) {
                    int error = 0;
                    int length = sizeof(error);

                    if (getsockopt(
                        sock,
                        SOL_SOCKET,
                        SO_ERROR,
                        reinterpret_cast<char*>(&error),
                        &length
                    ) == 0) {
                        if (error == 0 && FD_ISSET(sock, &write_set)) {
                            std::cout << "Port " << ports << " is open.\n";
                        }
                        else if (error == WSAECONNREFUSED) {
                            std::cout << "Port " << ports << " is closed.\n";
                        }
                        else {
                            std::cout << "Port " << ports << " connection failed.\n";
                        }
                    }
                    else {
                        std::cerr << "getsockopt() failed.\n";
                    }
                }
                else if (result == 0) {
                    std::cout << "Port " << ports << " timed out.\n";
                }
                else if (result == SOCKET_ERROR) {
                    std::cerr << "select() failed.\n";
                }
            }
            else {
                std::cout << "Port " << ports << " connection failed.\n";
            }

            closesocket(sock);
        }
    }
    else if (type == 2) {
        if (port < 1 || port > 65535) {
            std::cerr << "Invalid port number.\n";
            return;
        }

        SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

            if (sock == INVALID_SOCKET) {
                std::cerr << "Socket creation failed.\n";
                return;
            }

            target.sin_port = htons(static_cast<u_short>(port));

            // Enable non-blocking mode
            u_long mode = 1;

            if (ioctlsocket(sock, FIONBIO, &mode) == SOCKET_ERROR) {
                std::cerr << "Failed to enable non-blocking mode.\n";
                closesocket(sock);
                return;
            }

            int connection_result = connect(
                sock,
                reinterpret_cast<sockaddr*>(&target),
                sizeof(target)
            );

            // Connection succeeded immediately
            if (connection_result == 0) {
                std::cout << "Port " << port << " is open.\n";
            }
            // Connection is still pending
            else if (WSAGetLastError() == WSAEWOULDBLOCK) {
                fd_set write_set;
                fd_set error_set;

                FD_ZERO(&write_set);
                FD_ZERO(&error_set);

                FD_SET(sock, &write_set);
                FD_SET(sock, &error_set);

                // Three-second timeout
                timeval timeout{};
                timeout.tv_sec = 3;
                timeout.tv_usec = 0;

                int result = select(
                    0,
                    nullptr,
                    &write_set,
                    &error_set,
                    &timeout
                );

                // Check whether the connection succeeded
                if (result > 0) {
                    int error = 0;
                    int length = sizeof(error);

                    if (getsockopt(
                        sock,
                        SOL_SOCKET,
                        SO_ERROR,
                        reinterpret_cast<char*>(&error),
                        &length
                    ) == 0 && error == 0 &&
                        FD_ISSET(sock, &write_set)) {

                        std::cout << "Port " << port << " is open.\n";
                    }
                }
                else if (result == SOCKET_ERROR) {
                    std::cerr << "select() failed.\n";
                }
            }

        closesocket(sock);
    }
    else {
        std::cerr << "Invalid scan type.\n";
        return;
    }

    auto end_time = std::chrono::steady_clock::now();

    auto duration = std::chrono::duration_cast<
        std::chrono::milliseconds
    >(end_time - start_time);

    std::cout << "Time elapsed for TCP check: "
              << duration.count() << " ms\n";
}