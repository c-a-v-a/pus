#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define DEFAULT_PORT 8080
#define MAX_MESSAGE_SIZE 256

int main(int argc, char *argv[]) {
  int message_count = 0;
  int port = DEFAULT_PORT;

  if (argc > 1) {
    port = atoi(argv[1]);
  }

  int socket_file = socket(AF_INET, SOCK_STREAM, 0);

  if (socket_file < 0) {
    perror("socket failed");
    return 1;
  }

  struct sockaddr_in server_addr;
  struct sockaddr_in client_addr;

  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  server_addr.sin_port = htons(port);

  if (bind(socket_file, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    return 1;
  }

  if (listen(socket_file, 5) < 0) {
    perror("listen failed");
    return 1;
  }

  printf("Server started on port %d...\n", port);

  while (1) {
    socklen_t len = sizeof(client_addr);
    int connection_file = accept(
      socket_file,
      (struct sockaddr*)&client_addr,
      &len
    );

    if (connection_file < 0) {
      perror("accept failed");
      continue;
    }
    printf("Client connected\n");

    char buffer[MAX_MESSAGE_SIZE] = {0};

    while (1) {
      memset(buffer, 0, sizeof(buffer));

      ssize_t bytes = read(connection_file, buffer, sizeof(buffer));

      if (bytes <= 0) {
        printf("Client disconnected\n");
        break;
      }
      printf("Received: %s\n", buffer);

      message_count++;

      char response[64];

      snprintf(response, sizeof(response), "RESPONSE %d\n", message_count);
      write(connection_file, response, strlen(response));
      printf("Sent response: %s\n", response);
    }

    close(connection_file);
  }

  close(socket_file);

  return 0;
}
