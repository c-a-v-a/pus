#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_MESSAGE_SIZE 256

int main(int argc, char *argv[]) {
  if (argc < 3) {
    printf("Usage: %s <server_ip> <port>\n", argv[0]);
    return 1;
  }

  char *server_ip = argv[1];
  int port = atoi(argv[2]);

  int sock = socket(AF_INET6, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    return 1;
  }

  struct sockaddr_in6 server_addr;

  server_addr.sin6_family = AF_INET6;
  server_addr.sin6_port = htons(port);

  if (inet_pton(AF_INET6, server_ip, &server_addr.sin6_addr) <= 0) {
    perror("invalid address");
    return 1;
  }

  if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect failed");
    return 1;
  }

  printf("Connected to %s:%d\n", server_ip, port);

  char buffer[MAX_MESSAGE_SIZE];
  char response[MAX_MESSAGE_SIZE];

  while (1) {
    printf("> ");

    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
      break;
    }

    write(sock, buffer, strlen(buffer));

    memset(response, 0, sizeof(response));
    read(sock, response, sizeof(response));

    printf("Server: %s", response);
  }

  close(sock);

  return 0;
}
