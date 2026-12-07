#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <string>
#include <chrono>
#include <thread>

#include "ports-bs.h"

std::string domaintoip(std::string domain);
void wait(int seconds);
void check_port(const std::string& ip, int type, int port = 0);