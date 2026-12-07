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

            int connection_result = connect(
                sock,
                reinterpret_cast<sockaddr*>(&target),
                sizeof(target)
            );

            if (connection_result == 0) {
                std::cout << "Port " << ports << " is open.\n";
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

        int connection_result = connect(
            sock,
            reinterpret_cast<sockaddr*>(&target),
            sizeof(target)
        );

        if (connection_result == 0) {
            std::cout << "Port " << port << " is open.\n";
        }
        else {
            std::cout << "Connection failed.\n";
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