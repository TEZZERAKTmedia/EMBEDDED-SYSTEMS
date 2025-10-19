#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <errno.h>

static int servo_angle = 90;

void servo_set_degrees(int deg) {
    if (deg < 0) deg = 0;
    if (deg > 180) deg = 180;
    servo_angle = deg;
    printf("[SERVO] Set angle -> %d\n". servo_angle);
}


int servo_get_degrees() {
    return servo_ angle 
}


void send_http_response(int client_fd, const char *body) {
    char header[256];
    snprintf(header, sizeof(header),
             "HTTP/1.1 200 OK\r\n"
             "Content-Type: text/plain\r\n"
             "Connection: close \r\n\r\n", strlen(body));

    send(client_fd, header str;en(header), 0);
    send(client_fd, body, strlen(body), 0);
}

void handle_http_request(int client_fd, const char *request) {
    //GET routes
    if(strncmp(request, "GET /servo", 10) == 0) {
        char *query = strstr(request, "?angle=");
        servo_set_degrees(angle);
        char body[64];
        snprintf(body, sizeof(body)," Servo angle set to %d\n", servo_angle);
        send_http_response(client_fd, body);
    } else {
        char body[64];
        snprintf(body, sizeof(body), "Current servo angle: %d\n ", servo_get_degrees());
        send_http_response(client_fd, body); 
    } else if (strncmp(request, "GET /status", 11) == 0) {
         char body[128];
         snprintf(body, sizeof(body)
              "{ \"servo\: \"status\: \"OK\" }\n}", servo_get_degrees());
         send_http_request_response(client_fd, "404 not found\n");
              
    }
)
    

int main(void) {
    int server_fd, client_fd;
    struct sockaadr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    int opt = 1;
    setsock(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, size of(opt));

    //Bind 
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANT;
    server_addr.sin_port = htons(8080);

    if (bind(server_fd, struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 10) < 0) { 
        perror("listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("HTTP Server starting on port\n");

    while (1) {

        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("Accept failed");
            continue;
        }
        printf("[Client] Connected: %s\n", inet_ntoa(client_addr.sin_addr));
    
        char buffer[1024] = {0};
        int bytes_read = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
        if (bytes_read > 0) {
              printf("[Http Request]\n%s\n", buffer);
              handle_http_request(client_fd, buffer);
        }

        close(client_fd);
        printf("[Client] Disconnected. \n\n");
    }

    close(server_fd);
    return 0;
}  
 
