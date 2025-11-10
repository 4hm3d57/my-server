#include "include/server.h"


void start_http_server() {
    // create a socket connection
    int sock_conn = socket(AF_INET, SOCK_STREAM, 0);
    if(sock_conn == -1) {
        perror("[LOG]: Error creating socket connection");
        return;
    }
    
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = INADDR_ANY;
    int bind_conn = bind(sock_conn, (struct sockaddr *)&addr, sizeof(addr));
    if(bind_conn == -1) {
        perror("[LOG]: socket did not get the ip addr and port");
        return;
    }

    
    if(listen(sock_conn, 5) == -1) {
        perror("[LOG]: listening failed");
        close(sock_conn);
        return;
    }

    
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sock_conn, (struct sockaddr *)&client_addr, &client_len);
    if(client_sock == -1) {
        perror("[LOG]: Client socket was not established");
        close(client_sock);
        return;
    }

    char *client_ip = inet_ntoa(client_addr.sin_addr);
    int client_port = htons(client_addr.sin_port);
    
    printf("Client ip: %s\n", client_ip);
    printf("Client port: %d\n", client_port);


    char buffer[1024];
    ssize_t byte_read = read(client_sock, buffer, sizeof(buffer) - 1);
    if(byte_read > 0) {
        buffer[byte_read] = '\0';
        printf("Received buffer: %s", buffer);
    }

    const char* response = 
        "HTTP/1.1 200 0K\n"
        "Content-Type: text/plain\r\n"
        "Content-Length: 13\r\n"
        "\r\n"
        "Hello, World!";
    write(client_sock, response, strlen(response));
    

    close(client_sock);
    close(sock_conn);
}
