#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <openssl/ssl.h>
#include <openssl/err.h>

#define MAX_MESSAGE_SIZE 256

int main(int argc, char *argv[]) {
  if (argc < 3) {
    printf("Usage: %s <server_ip> <port>\n", argv[0]);
    return 1;
  }

  char *server_ip = argv[1];
  int port = atoi(argv[2]);

  SSL_library_init();
  SSL_load_error_strings();

  SSL_CTX *ctx = SSL_CTX_new(TLS_client_method());
  if (!ctx) {
    perror("SSL_CTX_new failed");
    return 1;
  }

  SSL_CTX_load_verify_locations(ctx, "cert.pem", NULL);

  int sock = socket(AF_INET, SOCK_STREAM, 0);

  struct sockaddr_in server;
  server.sin_family = AF_INET;
  server.sin_port = htons(port);
  inet_pton(AF_INET, server_ip, &server.sin_addr);

  connect(sock, (struct sockaddr*)&server, sizeof(server));

  SSL *ssl = SSL_new(ctx);
  SSL_set_fd(ssl, sock);

  if (SSL_connect(ssl) <= 0) {
    ERR_print_errors_fp(stderr);
    return 1;
  }

  printf("Connected to TLS server %s:%d\n", server_ip, port);

  char buffer[MAX_MESSAGE_SIZE];
  char response[MAX_MESSAGE_SIZE];

  while (1) {
    printf("> ");

    if (fgets(buffer, sizeof(buffer), stdin) == NULL)
      break;

    SSL_write(ssl, buffer, strlen(buffer));

    memset(response, 0, sizeof(response));
    SSL_read(ssl, response, sizeof(response));

    printf("Server: %s", response);
  }

  SSL_shutdown(ssl);
  SSL_free(ssl);
  close(sock);
  SSL_CTX_free(ctx);

  return 0;
}
