#include <stdio.h>
#include "include/server.h"

#define PORT 5000    

int main() {
    printf("Server is running in http://localhost:%d\n", PORT);
    start_http_server();
    return 0;
}
