#define NOMINMAX

#include "ajar.h"
#include <stdexcept>
#include <string>
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Error: Missing arguments. Use --help.\n";
        return 1;
    }

    std::string command = argv[1];

    if (argc == 2 && command == "--version") {
        std::cout << "Version: 1.0.0\n";
        return 0;
    }

    if (argc == 2 && command == "--help") {
        std::cout << "Usage:\n";
        std::cout << "  ajar -bs <server ip/domain>\n";
        std::cout << "  ajar -sps <server ip/domain> <port>\n";
        std::cout << "  ajar --version\n";
        std::cout << "  ajar --help\n";
        return 0;
    }

    if (!(command == "-bs" && argc == 3) &&
        !(command == "-sps" && argc == 4)) {
        std::cerr << "Error: Invalid arguments. Use --help.\n";
        return 1;
    }

    int port = 0;

    if (command == "-sps") {
        try {
            std::string port_input = argv[3];
            std::size_t processed = 0;

            port = std::stoi(port_input, &processed);

            if (processed != port_input.size() ||
                port < 1 || port > 65535) {
                std::cerr << "Error: Invalid port number.\n";
                return 1;
            }
        }
        catch (const std::invalid_argument&) {
            std::cerr << "Error: Port must be a number.\n";
            return 1;
        }
        catch (const std::out_of_range&) {
            std::cerr << "Error: Port number is too large.\n";
            return 1;
        }
    }

    WSADATA wsa_data{};

    if (WSAStartup(MAKEWORD(2, 2), &wsa_data) != 0) {
        std::cerr << "Failed to initialize Winsock.\n";
        return 1;
    }

    // Automatically clean up Winsock when main exits.
    struct WinsockCleanup {
        ~WinsockCleanup() {
            WSACleanup();
        }
    } cleanup;

    try {
        std::string server_input = argv[2];
        std::string ip_result;

        in_addr address{};

        if (inet_pton(AF_INET, server_input.c_str(), &address) == 1) {
            ip_result = server_input;
        }
        else {
            ip_result = domaintoip(server_input);
        }

        if (inet_pton(AF_INET, ip_result.c_str(), &address) != 1) {
            std::cerr << "Error: Failed to resolve server address.\n";
            return 1;
        }

        if (command == "-bs") {
            check_port(ip_result, 1);
        }
        else {
            check_port(ip_result, 2, port);
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}

void wait(int seconds) {
    std::this_thread::sleep_for(std::chrono::seconds(seconds));
}