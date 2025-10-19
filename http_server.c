#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 4096

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_address, client_addr
    char buffer[BUFFER_SIZE];
    socklen_t addr_len = sizeof(client_addr);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perrror("socket");
        exit(EXIT_FAILURE);
    }


    int opt = 1;
    setsocketopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    //Configure address

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; //Listen on all interfaces
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd), (struct sockaddr*) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        close(server_fd);
        exit(EXIT_FAILURE);
    }


    // Listen for connnections 
    if (listen(server_fd, 5) < 0) {
        perror("listen");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("HTTP server running on port %d...\n", PORT);

    while (1) {
        client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &addr_len);
        if (client_fd < 0) {
            perror("accept");
            continue;
        }


        memset(buffer, 0, BUFFER_SIZE);
        read(client_fd, buffer, BUFFER_SIZE -1);
        printf("Received request: \n%s\n", buffer);


        const char* response_body = "";
        char response[BUFFER_SIZE];
        snprintf(response, sizeof(response),

        strlen(response_body), response_body);

    write(client_fd, response, strlen(response));

    close(client_fd);
    }

    close(server_fd);
    return 0;
} 
