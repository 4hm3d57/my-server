#include <iostream>
#include "include/server.h"


int main() {
    std::cout << "Server is running on http://localhost:8080" << std::endl;
    start_http_server();
    return 0;
}
