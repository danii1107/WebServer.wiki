/****************** SERVER CODE ****************/

#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h> // Para fork()
#include <stdlib.h> // Para exit()

int main() {
  int welcomeSocket, newSocket;
  char buffer[1024];
  struct sockaddr_in serverAddr;
  struct sockaddr_storage serverStorage;
  socklen_t addr_size;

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

    if (fork() == 0) {
      // Este es el proceso hijo

      /*---- Send message to the socket of the incoming connection ----*/
      strcpy(buffer, "Hello World\n");
      send(newSocket, buffer, strlen(buffer) + 1, 0);

      close(newSocket); // Cierra la conexión en el proceso hijo
      exit(0); // Termina el proceso hijo
    }
    // El proceso padre continúa para escuchar más conexiones
    close(newSocket); // El padre cierra la referencia al socket de la nueva conexión, ya que el hijo se hará cargo
  }
}