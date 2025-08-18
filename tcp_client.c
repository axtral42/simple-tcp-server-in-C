#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define SERVER "142.250.182.78"
#define PORT 80

int main() {
  struct sockaddr_in sock;
  int s;
  char buf[512];
  char *data;
  int ret;
  data = "HEAD / HTTP/1.0\n\n";

  s = socket(AF_INET, SOCK_STREAM, 0);
  if (s < 0) {
    printf("error creating socket");
    return -1;
  }

  sock.sin_addr.s_addr = inet_addr(SERVER);
  sock.sin_port = htons(PORT);
  sock.sin_family = AF_INET;

  ret = connect(s, (struct sockaddr *)&sock, sizeof(struct sockaddr_in));
  if (ret < 0) {
    printf("Error Connecting");
    return -1;
  }
  write(s, data, strlen(data));
  read(s, buf, 511);
  close(s);
  printf("%s", buf);
  return 0;
}
