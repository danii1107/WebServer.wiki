#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MAX_THREADS 5
#define QUEUE_SIZE 10

// Estructura para la cola de conexiones
typedef struct {
    int sockets[QUEUE_SIZE];
    int front;
    int rear;
    int count;
    pthread_mutex_t lock;
    pthread_cond_t notEmpty;
    pthread_cond_t notFull;
} ConnectionQueue;

// Declaración de la cola
ConnectionQueue queue;

void initQueue(ConnectionQueue *q) {
    q->front = 0;
    q->rear = -1;
    q->count = 0;
    pthread_mutex_init(&q->lock, NULL);
    pthread_cond_init(&q->notEmpty, NULL);
    pthread_cond_init(&q->notFull, NULL);
}

void enqueue(ConnectionQueue *q, int socket) {
    pthread_mutex_lock(&q->lock);
    while (q->count == QUEUE_SIZE) {
        pthread_cond_wait(&q->notFull, &q->lock);
    }
    q->rear = (q->rear + 1) % QUEUE_SIZE;
    q->sockets[q->rear] = socket;
    q->count++;
    pthread_cond_signal(&q->notEmpty);
    pthread_mutex_unlock(&q->lock);
}

int dequeue(ConnectionQueue *q) {
    pthread_mutex_lock(&q->lock);
    while (q->count == 0) {
        pthread_cond_wait(&q->notEmpty, &q->lock);
    }
    int socket = q->sockets[q->front];
    q->front = (q->front + 1) % QUEUE_SIZE;
    q->count--;
    pthread_cond_signal(&q->notFull);
    pthread_mutex_unlock(&q->lock);
    return socket;
}

void *connection_handler(void *arg) {
    while (1) {
        int sock = dequeue(&queue);
        char buffer[1024] = "Hello World\n";
        send(sock, buffer, strlen(buffer), 0);
        close(sock);
    }
    return NULL;
}

int main() {
    int welcomeSocket, newSocket;
    struct sockaddr_in serverAddr;
    struct sockaddr_storage serverStorage;
    socklen_t addr_size;
    pthread_t threads[MAX_THREADS];

    initQueue(&queue);

    welcomeSocket = socket(PF_INET, SOCK_STREAM, 0);
  
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(7891);
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    memset(serverAddr.sin_zero, '\0', sizeof serverAddr.sin_zero);  

    bind(welcomeSocket, (struct sockaddr *) &serverAddr, sizeof(serverAddr));

    if (listen(welcomeSocket, 50) != 0) {
        perror("Listen failed...");
        return 1;
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, connection_handler, NULL) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    while (1) {
        addr_size = sizeof serverStorage;
        newSocket = accept(welcomeSocket, (struct sockaddr *) &serverStorage, &addr_size);
        if (newSocket < 0) {
            perror("Accept failed");
            continue;
        }
        enqueue(&queue, newSocket);
    }

    // En un escenario real, agregar aquí código para unir los hilos (pthread_join) y liberar recursos.
    return 0;
}
