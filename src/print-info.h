#ifndef __PRINT_INFO__
#define __PRINT_INFO__

#include <netdb.h>
#include <arpa/inet.h>

void print_family(struct addrinfo *aip);
void print_type(struct addrinfo *aip);
void print_protocol(struct addrinfo *aip);
void print_flags(struct addrinfo *aip);

#endif /* __PRINT_INFO__ */
