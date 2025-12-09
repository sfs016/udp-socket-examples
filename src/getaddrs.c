#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "print-info.h"

int main(int argc, char **argv) {

  struct addrinfo *addrlist, *aptr, hints;
  struct sockaddr_in *saddrptr;

  const char *p;
  char addrbuffer[INET_ADDRSTRLEN];
  int ecode;

  if (argc != 3) {
    fprintf(stderr, "usage: getaddrs node service\n");
    exit(1);
  }
  
  memset(&hints, 0, sizeof(hints));
  hints.ai_family = AF_INET;
  hints.ai_socktype = 0;
  hints.ai_flags = AI_CANONNAME;
  hints.ai_protocol = 0;
  hints.ai_canonname = NULL;
  hints.ai_addr = NULL;
  hints.ai_next = NULL;

  ecode = getaddrinfo(argv[1], argv[2], &hints, &addrlist);
  if (ecode != 0) {
    fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(ecode));
    exit(1);
  }

  for (aptr = addrlist; aptr != NULL; aptr = aptr->ai_next) {

    print_flags(aptr);
    print_family(aptr);
    print_type(aptr);
    print_protocol(aptr);
    printf("\n");

    if (aptr->ai_family == AF_INET) {
      printf("Name: %s\n", aptr->ai_canonname?aptr->ai_canonname:"none");
      saddrptr = (struct sockaddr_in *) aptr->ai_addr;
      p = inet_ntop(AF_INET, &saddrptr->sin_addr.s_addr, addrbuffer, INET_ADDRSTRLEN);
      printf("IP Address: %s\n", p?p:"unknown");
      printf("Port: %d\n", ntohs(saddrptr->sin_port));
    }
  }
  
  freeaddrinfo(addrlist);
  exit(0);
}
