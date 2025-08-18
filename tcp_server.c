#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER "0.0.0.0"
#define PORT 8181
#define cqueue 5

int main() {
  int s, c = 0, ret;
  struct sockaddr_in srv, cli;
  char buf[512];
  char *data;
  socklen_t addrlen = 0;
  s = socket(AF_INET, SOCK_STREAM, 0);
  if (s < 1) {
    printf("Socket creation failed");
    return -1;
  }
  srv.sin_addr.s_addr = inet_addr(SERVER);
  srv.sin_port = htons(PORT);
  srv.sin_family = AF_INET;

  ret = bind(s, (struct sockaddr *)&srv, sizeof(srv));

  if (ret < 0) {
    printf("Bind failed\n");
    return -1;
  }
  printf("Listening on %s:%d\n", SERVER, PORT);
  listen(s, 5);
  c = accept(s, (struct sockaddr *)&cli, &addrlen);
  printf("Conenction established with new client\n");
  while (strcmp(buf, "q")) {
    memset(buf, 0, 511);
    read(c, buf, 511);
    printf("\n%s\n", buf);
    data = "Connection succesful message transmitted";
    write(c, data, strlen(data));
  }
  close(s);
  return 0;
}
