#include <sys/socket.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define TIMEPORT 5000
#define MAXLEN   2048
#define FOREVER  1

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "usage: %s port\n", argv[0]);
    exit(1);
  }

  int port_num = atoi(argv[1]);
  int sd;                    // socket file descriptor
  unsigned int len;          // length of received datagram
  struct sockaddr_in server; // address of server
  struct sockaddr_in client; // address of client
  int  bytes_received;       // number of bytes received in datagram
  int request;               // buffer for incoming requests
  struct timeval time;       // structure required by gettimeofday
  long n;                    // time in number of seconds

  // Create a UDP socket
  if ((sd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
    perror("UDP socket creation error.");
    exit(1);
  }

  // Set up socket address data for the server
  memset((char *) &server, 0, sizeof(server)); // zero out all bites in address structure
  server.sin_family      = AF_INET;            // define address family
  server.sin_addr.s_addr = htonl(INADDR_ANY);  // use wildcard address to receive from any address
  server.sin_port        = htons(port_num);    // use command line port

  // Bind socket address to define port number for service
  if (bind(sd, (struct sockaddr *)(&server), sizeof(server)) < 0) {
    perror("UDP bind error.");
    exit(1);
  }

  // Server loop
  while (FOREVER) {

    // receive request
    len = sizeof(struct sockaddr_in);
    bytes_received = recvfrom(sd, &request, sizeof(int), 0, (struct sockaddr *)&client, &len);
    printf("timeServer-dup: request received with %d bytes\n", bytes_received); fflush(stdout);

    // generate response
    gettimeofday(&time, NULL);

    // send response back
    n = time.tv_sec;
    n = htonl(n); // convert from long to network byte order
    sendto(sd, &n, sizeof(long), 0, (struct sockaddr *)&client, len);
  }

  return 0;
}

