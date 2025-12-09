#include <sys/socket.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "flight.h"
#include "slist.h"

#define MAXLEN   2048
#define FOREVER  1

// Global flight list
struct slist *flight_list;

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "usage: %s port\n", argv[0]);
    exit(1);
  }

  int port = atoi(argv[1]);
  int sd; // socket file descriptor
  unsigned int len; // length of received datagram
  struct sockaddr_in server; // address of server
  struct sockaddr_in client; // address of client
  int  bytes_received; // number of bytes received in datagram
  int request; // buffer for incoming requests


  flight_list = slist_create();
  struct flight f1 = {"AA", 000, "JFK", "EWR", flight_time(12, 10, 25, 4, 2024), 150};
  struct flight f2 = {"BB", 111, "ISB", "LHR", flight_time(12, 10, 25, 4, 2024), 180};
  struct flight f3 = {"CC", 222, "DXB", "ABD", flight_time(12, 10, 25, 4, 2024), 200};
  slist_add_back(flight_list, &f1);
  slist_add_back(flight_list, &f2);
  slist_add_back(flight_list, &f3);

  // Create a UDP socket
  if ((sd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
    perror("UDP socket creation error.");
    exit(1);
  }

  // Set up socket address data for the server
  memset((char *) &server, 0, sizeof(server));
  server.sin_family      = AF_INET;
  server.sin_addr.s_addr = htonl(INADDR_ANY);
  server.sin_port        = htons(port);

  // Bind socket address to define port number for service
  if (bind(sd, (struct sockaddr *)(&server), sizeof(server)) < 0) {
    perror("UDP bind error.");
    exit(1);
  }

  printf("Flight server listening on port %d...\n", port);

  while (FOREVER) {
    len = sizeof(struct sockaddr_in);
    bytes_received = recvfrom(sd, &request, sizeof(int), 0, (struct sockaddr *)&client, &len);
    printf("Flight server: request received with %d bytes\n", bytes_received);

    
    struct snode *current = flight_list->front;
    while (current != NULL) {
      struct flight *f = (struct flight *)current->data;
      sendto(sd, f, sizeof(struct flight), 0, (struct sockaddr *)&client, len);
      current = current->next;
    }
  }

  return 0;
}

