#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_MESSAGE_SIZE 256

int main(int argc, char *argv[]) {
  if (argc < 4) {
    printf("Usage: %s <server_ip> <port> <message>\n", argv[0]);
    return 1;
  }

  char *server_ip = argv[1];
  int port = atoi(argv[2]);
  char *message = argv[3];

  int sock = socket(AF_INET6, SOCK_DGRAM, 0);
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

  printf("Sending to %s:%d\n", server_ip, port);

  ssize_t sent = sendto(
    sock,
    message,
    strlen(message),
    0,
    (struct sockaddr*)&server_addr,
    sizeof(server_addr)
  );

  if (sent < 0) {
    perror("sendto failed");
    close(sock);
    return 1;
  }

  char response[MAX_MESSAGE_SIZE] = {0};
  socklen_t len = sizeof(server_addr);

  ssize_t bytes = recvfrom(
    sock,
    response,
    sizeof(response) - 1,
    0,
    (struct sockaddr*)&server_addr,
    &len
  );

  if (bytes < 0) {
    perror("recvfrom failed");
    close(sock);
    return 1;
  }

  printf("Server: %s\n", response);

  close(sock);
  return 0;
}
