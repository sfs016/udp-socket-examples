/*
 * Copyright (c) 2024 Bucknell University
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation;
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 *
 * Author: L. Felipe Perrone (perrone@bucknell.edu); based on a program by
 *  Xiannong Meng for CSCI 363.
 */

/*
 * This client asks its corresponding server for the current time and
 * prints the response both as an integer and as a human-readable string.
 *
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>

#define TIMEPORT 5000

int main(int argc, char *argv[])  {

  int sd;             // socket file descriptor
  int bytes_received; // bytes received in socket
  char *server_host;  // symbolic name of host running the server
  char *server_port;  // port number as string
  int port_num;       // port number as integer
  long time;          // time received from host
  int request;        // buffer for request message sent to server


  struct addrinfo *ptrh;
  struct sockaddr_in server;
  struct sockaddr_in client;

  if (argc != 3)  {
    fprintf(stderr, "usage : %s host port\n", argv[0]);
    exit(1);
  }

  server_host = argv[1];
  server_port = argv[2];
  port_num = atoi(server_port); // Convert string to integer

  // Creates a socket
  if ((sd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
    perror("UDP socket error.");
    exit(1);
  }

  // Gets information about the host of the server
  getaddrinfo(server_host, NULL, NULL, &ptrh);

  // Sets up socket address to server
  memset((char *)&server, 0, sizeof(server)); // zeros out address data structure
  memcpy(&server, (struct sockaddr_in *)(ptrh->ai_addr), ptrh->ai_addrlen);
  server.sin_family = AF_INET; // specifies adddress family
  server.sin_port   = htons(port_num); // use command line port instead of TIMEPORT

  // Set up socket address for this client
  memset((char *)&client, 0, sizeof(client)); // zeros out address data structure
  client.sin_family      = AF_INET;
  client.sin_addr.s_addr = htonl(INADDR_ANY);
  client.sin_port        = htons(0); // 0 tells system to assign any available port

  // Bind the socket to the client
  if (bind(sd, (struct sockaddr *)(&client), sizeof client) < 0) {
    perror("UDP client bind error.");
    exit(1);
  }

  // Send request to server (content doesn't matter; just nudges for response)
  request = 1;
  sendto(sd, &request, sizeof(int), 0, (struct sockaddr *)&server, sizeof(server));

  // Wait for response; expected result is an long int representing Unix time
  bytes_received = recvfrom(sd, &time, sizeof(long), 0, NULL, NULL);
  if (bytes_received < 0) {
    perror("remotetime: recvfrom");
    exit(1);
  }

  printf("time : %ld\n", time);

  // Server responds with number of seconds in Unix time
  time = ntohl(time); // convert from network byte order to host byte order
  printf("%s", ctime((time_t *) &time)); // generates human-readable string from time

  close(sd); // close socket
}

