#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

int main() {
  struct sockaddr_in sock;
  int s;
  char buf[512];
  char *data = NULL;
  int ret;
  size_t lsize = 0;
  char SERVER[12];
  int PORT;

  printf("Enter the server ip you want to connect to:\n");
  scanf("%s", SERVER);
  printf("Enter the port:\n");
  scanf("%d", &PORT);
  lsize = getline(&data, &lsize, stdin);
  data[lsize - 1] = '\0';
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
  while (strcmp(data, "q")) {
    write(s, data, strlen(data));
    read(s, buf, 511);
    printf("%s\n", buf);
    printf("%zu\n", lsize);
    lsize = getline(&data, &lsize, stdin);
    data[lsize - 1] = '\0';
  }
  close(s);
  return 0;
}
