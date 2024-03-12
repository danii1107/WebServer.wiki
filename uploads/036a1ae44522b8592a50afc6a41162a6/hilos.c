/****************** SERVER CODE ****************/

#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h> // Para close()
#include <stdlib.h> // Para exit()
#include <pthread.h> // Para trabajar con hilos

void *connection_handler(void *socket_desc) {
    int sock = *(int*)socket_desc;
    char buffer[1024];

    /*---- Send message to the socket of the incoming connection ----*/
    strcpy(buffer, "Hello World\n");
    send(sock, buffer, strlen(buffer) + 1, 0);

    close(sock); // Cierra la conexión en el hilo
    free(socket_desc); // Libera el descriptor de socket

    return 0;
}

int main() {
  int welcomeSocket, newSocket;
  struct sockaddr_in serverAddr;
  struct sockaddr_storage serverStorage;
  socklen_t addr_size;
  pthread_t thread_id;

  /*---- Create the socket ----*/
  welcomeSocket = socket(PF_INET, SOCK_STREAM, 0);
  
  /*---- Configure settings of the server address struct ----*/
  serverAddr.sin_family = AF_INET;
  serverAddr.sin_port = htons(7891);
  serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
  memset(serverAddr.sin_zero, '\0', sizeof serverAddr.sin_zero);  

  /*---- Bind the address struct to the socket ----*/
  bind(welcomeSocket, (struct sockaddr *) &serverAddr, sizeof(serverAddr));

  /*---- Listen on the socket ----*/
  if (listen(welcomeSocket, 1000) == 0)
    printf("Listening\n");
  else
    printf("Error\n");

  while(1) {
    addr_size = sizeof serverStorage;
    newSocket = accept(welcomeSocket, (struct sockaddr *) &serverStorage, &addr_size);

    int *new_sock = malloc(sizeof(int));
    *new_sock = newSocket;

    if (pthread_create(&thread_id, NULL, connection_handler, (void*) new_sock) < 0) {
      perror("could not create thread");
      return 1;
    }
    
    // No es necesario unirse al hilo con pthread_join() ya que no necesitamos esperar a que termine
  }
  return 0;
}
