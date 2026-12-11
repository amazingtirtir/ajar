#define NOMINMAX

#include "ajar.h"
#include <stdexcept>
#include <string>
#include <iostream>

int main(int argc, char* argv[]) {
    // Check for missing arguments
    if (argc < 2) {
        std::cerr << "Error: Missing arguments. Use --help.\n";
        return 1;
    }

    std::string command = argv[1];

    // Version
    if (command == "--version" && argc == 2) {
        std::cout << "Version: 1.0.0\n";
        return 0;
    }

    // Help
    if (command == "--help" && argc == 2) {
        std::cout << "Usage:\n"
                  << "  ajar -bs <server ip/domain>\n"
                  << "  ajar -sps <server ip/domain> <port>\n"
                  << "  ajar --version\n"
                  << "  ajar --help\n";
        return 0;
    }

    // Validate command and argument count
    bool basic_scan = command == "-bs" && argc == 3;
    bool single_scan = command == "-sps" && argc == 4;

    if (!basic_scan && !single_scan) {
        std::cerr << "Error: Invalid arguments. Use --help.\n";
        return 1;
    }

    // Validate port for single-port scans
    int port = 0;

    if (single_scan) {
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

    // Initialize Winsock
    WSADATA wsa_data{};

    if (WSAStartup(MAKEWORD(2, 2), &wsa_data) != 0) {
        std::cerr << "Failed to initialize Winsock.\n";
        return 1;
    }

    // Automatically clean up Winsock
    struct WinsockCleanup {
        ~WinsockCleanup() {
            WSACleanup();
        }
    } cleanup;

    try {
        // Resolve server address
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

        // Basic port scan
        if (basic_scan) {
            std::cout << "Are you sure you want to scan the basic ports of "
                      << ip_result << "? (y/n): ";

            std::string confirmation;
            std::cin >> confirmation;

            if (confirmation != "y" && confirmation != "Y") {
                std::cout << "Operation cancelled.\n";
                return 0;
            }

            check_port(ip_result, 1);
        }

        // Single-port scan
        else if (single_scan) {
            std::cout << "Are you sure you want to scan port " << port
                      << " of " << ip_result << "? (y/n): ";
            std::string confirmation;
            std::cin >> confirmation;

            if (confirmation != "y" && confirmation != "Y") {
                std::cout << "Operation cancelled.\n";
                return 0;
            }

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