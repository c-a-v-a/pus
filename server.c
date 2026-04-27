#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <openssl/ssl.h>
#include <openssl/err.h>

#define DEFAULT_PORT 8080
#define MAX_MESSAGE_SIZE 256

int main(int argc, char *argv[]) {
  int port = (argc > 1) ? atoi(argv[1]) : DEFAULT_PORT;

  SSL_library_init();
  SSL_load_error_strings();

  SSL_CTX *ctx = SSL_CTX_new(TLS_server_method());
  if (!ctx) {
    perror("SSL failed");
    return 1;
  }

  if (SSL_CTX_use_certificate_file(ctx, "cert.pem", SSL_FILETYPE_PEM) <= 0 ||
      SSL_CTX_use_PrivateKey_file(ctx, "key.pem", SSL_FILETYPE_PEM) <= 0) {
    ERR_print_errors_fp(stderr);
    return 1;
  }

  int sock = socket(AF_INET, SOCK_STREAM, 0);

  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = htons(port);

  bind(sock, (struct sockaddr*)&addr, sizeof(addr));
  listen(sock, 5);

  printf("TLS server running on port %d...\n", port);

  while (1) {
    struct sockaddr_in client;
    socklen_t len = sizeof(client);

    int client_fd = accept(sock, (struct sockaddr*)&client, &len);
    printf("Client connected\n");

    SSL *ssl = SSL_new(ctx);
    SSL_set_fd(ssl, client_fd);

    if (SSL_accept(ssl) <= 0) {
      ERR_print_errors_fp(stderr);
      close(client_fd);
      SSL_free(ssl);
      continue;
    }

    char buffer[MAX_MESSAGE_SIZE];
    int message_count = 0;

    while (1) {
      memset(buffer, 0, sizeof(buffer));

      int bytes = SSL_read(ssl, buffer, sizeof(buffer));
      if (bytes <= 0) {
        printf("Client disconnected\n");
        break;
      }

      printf("Received: %s\n", buffer);

      message_count++;

      char response[64];
      snprintf(response, sizeof(response), "RESPONSE %d\n", message_count);

      SSL_write(ssl, response, strlen(response));
    }

    SSL_shutdown(ssl);
    SSL_free(ssl);
    close(client_fd);
  }

  close(sock);
  SSL_CTX_free(ctx);
  return 0;
}
