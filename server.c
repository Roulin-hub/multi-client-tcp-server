#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#define PORT 8080

int main() {

    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    char buffer[1024];
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(server_fd < 0) {
        perror("Socket creation failed");
        exit(1);
    }
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    if(bind(server_fd,
        (struct sockaddr*)&server_addr,
        sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(1);
    }
    listen(server_fd, 5);
    printf("Multi-Client Server Waiting...\n");
    int client_number = 1;
    while(1) {
        addr_size = sizeof(client_addr);
        client_fd = accept(server_fd,
                        (struct sockaddr*)&client_addr,
                        &addr_size);
        if(client_fd < 0) {
            perror("Accept failed");
            continue;
        }
        pid_t pid = fork();
        if(pid == 0) {
            close(server_fd);
            memset(buffer, 0, sizeof(buffer));
            recv(client_fd, buffer, sizeof(buffer), 0);
            printf("Client %d: %s\n",
                    client_number,
                    buffer);
            close(client_fd);
            exit(0);
        }

        else {
            close(client_fd);
            client_number++;
        }
    }
    close(server_fd);
    return 0;
}
