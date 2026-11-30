#define NOMINMAX

#include <ajar.h>

int main(int argc, char* argv[]) {
    WSADATA wsa_data{};

    if (WSAStartup(MAKEWORD(2, 2), &wsa_data) != 0) {
        std::cout << "Failed to initialize Winsock.\n";
        return 1;
    }

    std::string server_input;
    std::string ip_result;
    if (argc >= 3 &&
    std::string(argv[1]) != "--version" &&
    std::string(argv[1]) != "--help") {

        server_input = std::string(argv[2]);

        in_addr address{};

        if (inet_pton(AF_INET, server_input.c_str(), &address) == 1) {
            ip_result = server_input;
        }
        else {
            ip_result = domaintoip(server_input);
        }
    }
    if (argc == 3 && std::string(argv[1]) == "-bs") {
        check_port(ip_result, 1);   
    }else if (argc == 4 && std::string(argv[1]) == "-sps") {
        int port = std::stoi(argv[3]);
        check_port(ip_result, 2, port);
    }
    else{
        std::cout << "Usage: " << argv[0] << " -bs\n";
    } 
    WSACleanup();
    return 0;
}

void wait(int seconds) {
    std::this_thread::sleep_for(std::chrono::seconds(seconds));
}