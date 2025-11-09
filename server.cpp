#include "include/server.h"



void start_http_server() {
    int ssock_conn = socket(AF_INET, SOCK_STREAM, 0);
    if(ssock_conn == -1){
        perror("[LOG]: Failed to create socket connection");
        return;
    }
    
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    int bind_conn = bind(ssock_conn, (struct sockaddr *)&addr, sizeof(addr));
    if(bind_conn == -1) {
        perror("[LOG]: Binding port to socket failed");
        return;
    }


    int list_sock = listen(ssock_conn, 5);
    if(list_sock == -1){
        perror("[LOG]: Listening to socket failed");
        close(ssock_conn);
        return;
    }

    
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);

    int client_acc = accept(ssock_conn, (struct sockaddr *)&client_addr, &client_len);
    if(client_acc == -1){
        perror("[LOG]: accept failed");
        close(ssock_conn);
        return;
    }
    
    
    char buffer[1024];
    ssize_t byte_read = read(client_acc, buffer, sizeof(buffer) - 1);
    if(byte_read > 0){
        buffer[byte_read] = '\0';
        printf("Received: %s", buffer);
    }

    const char *response = "HTTP/1.1 200 OK\r\nContent-Length: 13\r\n\r\nHello, World!";
    write(client_acc, response, strlen(response));

    close(client_acc);
    close(ssock_conn);
}



