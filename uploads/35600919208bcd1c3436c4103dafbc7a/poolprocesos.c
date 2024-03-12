#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>

#define NUM_WORKERS 4

void handle_connection(int socket) {
    char buffer[1024] = "Hello World\n";
    send(socket, buffer, strlen(buffer), 0);
    close(socket);
}

void worker_process(int welcomeSocket) {
    struct sockaddr_storage serverStorage;
    socklen_t addr_size;

    while(1) {
        addr_size = sizeof serverStorage;
        int newSocket = accept(welcomeSocket, (struct sockaddr *) &serverStorage, &addr_size);
        if (newSocket < 0) {
            perror("accept failed");
            continue;
        }
        handle_connection(newSocket);
    }
}

int main() {
    int welcomeSocket;
    struct sockaddr_in serverAddr;
    int option = 1;

    welcomeSocket = socket(PF_INET, SOCK_STREAM, 0);
    setsockopt(welcomeSocket, SOL_SOCKET, SO_REUSEADDR, &option, sizeof(option));

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(7891);
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    memset(serverAddr.sin_zero, '\0', sizeof serverAddr.sin_zero);

    if (bind(welcomeSocket, (struct sockaddr *) &serverAddr, sizeof(serverAddr)) < 0) {
        perror("bind failed");
        return 1;
    }

    if (listen(welcomeSocket, 50) < 0) {
        perror("listen failed");
        return 1;
    }

    for(int i = 0; i < NUM_WORKERS; i++) {
        if(fork() == 0) {
            worker_process(welcomeSocket);
            exit(0);
        }
    }

    // Esperar indefinidamente. En un caso real, implementaría la señalización para manejar la terminación.
    while(1) {
        pause(); // Pausa el proceso padre hasta que reciba una señal
    }

    close(welcomeSocket);
    return 0;
}
