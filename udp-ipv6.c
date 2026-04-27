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

  int socket_file = socket(AF_INET6, SOCK_DGRAM, 0);
  if (socket_file < 0) {
    perror("socket failed");
    return 1;
  }

  struct sockaddr_in6 server_addr;
  struct sockaddr_in6 client_addr;

  server_addr.sin6_family = AF_INET6;
  server_addr.sin6_addr = in6addr_any;
  server_addr.sin6_port = htons(port);

  if (bind(socket_file, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    return 1;
  }

  printf("UDP Server started on port %d...\n", port);

  while (1) {
    char buffer[MAX_MESSAGE_SIZE] = {0};
    socklen_t len = sizeof(client_addr);

    ssize_t bytes = recvfrom(
      socket_file,
      buffer,
      sizeof(buffer),
      0,
      (struct sockaddr*)&client_addr,
      &len
    );

    if (bytes < 0) {
      perror("recvfrom failed");
      continue;
    }

    printf("Received: %s\n", buffer);

    message_count++;

    char response[64];
    snprintf(response, sizeof(response), "RESPONSE %d\n", message_count);

    ssize_t sent = sendto(
      socket_file,
      response,
      strlen(response),
      0,
      (struct sockaddr*)&client_addr,
      len
    );

    if (sent < 0) {
      perror("sendto failed");
      continue;
    }

    printf("Sent response: %s\n", response);
  }

  close(socket_file);
  return 0;
}
