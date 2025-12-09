# UDP Socket Programming Examples

A collection of UDP (User Datagram Protocol) socket programming examples in C, demonstrating basic client-server communication patterns.

## Overview

This repository contains educational examples of UDP socket programming, including:

- **Time Server/Client**: Simple time synchronization example
- **Flight Information Server/Client**: Multi-message UDP communication
- **Address Resolution Utility**: Demonstrates `getaddrinfo()` usage

These examples illustrate fundamental UDP networking concepts including datagram sockets, `sendto()`/`recvfrom()`, and network byte order conversion.

## Requirements

- GCC compiler
- Linux/Unix system with POSIX sockets support
- Make build system

## Building

Compile all examples:

```bash
make
```

This will create executables in the `src/` directory:
- `src/timeServer-udp` - UDP time server
- `src/timeClient-udp` - UDP time client
- `src/flightServer-udp` - UDP flight information server
- `src/flightClient-udp` - UDP flight information client
- `src/getaddrs` - Address resolution utility

To clean build artifacts:

```bash
make clean
```

## Examples

### 1. Time Server/Client

A simple UDP example where the client requests the current time and the server responds with a Unix timestamp.

#### Starting the Time Server

```bash
./src/timeServer-udp <port>
```

Example:
```bash
./src/timeServer-udp 5000
```

The server will:
- Listen on the specified port
- Wait for integer requests from clients
- Respond with the current Unix time (long integer in network byte order)

#### Running the Time Client

In a separate terminal:

```bash
./src/timeClient-udp <hostname> <port>
```

Example:
```bash
./src/timeClient-udp localhost 5000
```

The client will:
- Send an integer request to the server
- Receive the Unix timestamp
- Display it as both an integer and human-readable string

**Example Output:**
```
time : 1704067200
Mon Jan  1 12:00:00 2024
```

### 2. Flight Information Server/Client

A more complex UDP example demonstrating multi-message communication where the server sends multiple flight records.

#### Starting the Flight Server

```bash
./src/flightServer-udp <port>
```

Example:
```bash
./src/flightServer-udp 5001
```

The server will:
- Initialize with 3 sample flights
- Listen for requests on the specified port
- Send all flight records sequentially when requested

#### Running the Flight Client

```bash
./src/flightClient-udp <hostname> <port>
```

Example:
```bash
./src/flightClient-udp localhost 5001
```

The client will:
- Send a request to the server
- Receive and display 3 flight records

**Example Output:**
```
Requesting flight information...

Flight 1:
Airline: AA0
Route: JFK -> EWR
Available Seats: 150
Departure: Mon Apr 25 12:10:00 2024

Flight 2:
Airline: BB111
Route: ISB -> LHR
Available Seats: 180
Departure: Mon Apr 25 12:10:00 2024

Flight 3:
Airline: CC222
Route: DXB -> ABD
Available Seats: 200
Departure: Mon Apr 25 12:10:00 2024
```

### 3. Address Resolution Utility

A utility program demonstrating `getaddrinfo()` for hostname-to-IP address resolution.

#### Usage

```bash
./src/getaddrs <hostname> <service>
```

Examples:
```bash
./src/getaddrs localhost 5000
./src/getaddrs google.com http
```

The utility displays:
- Address family (AF_INET)
- Socket type
- Protocol
- Canonical name
- IP address
- Port number

## Key Concepts Demonstrated

### UDP Socket Creation
```c
int sd = socket(AF_INET, SOCK_DGRAM, 0);
```

### Binding a Socket
```c
struct sockaddr_in server;
server.sin_family = AF_INET;
server.sin_addr.s_addr = htonl(INADDR_ANY);
server.sin_port = htons(port);
bind(sd, (struct sockaddr *)&server, sizeof(server));
```

### Sending Datagrams
```c
sendto(sd, &data, sizeof(data), 0, 
       (struct sockaddr *)&client, len);
```

### Receiving Datagrams
```c
recvfrom(sd, &buffer, sizeof(buffer), 0,
         (struct sockaddr *)&client, &len);
```

### Hostname Resolution
```c
getaddrinfo(hostname, NULL, NULL, &addrlist);
```

### Network Byte Order
- `htonl()` / `ntohl()` - Convert long integers
- `htons()` / `ntohs()` - Convert short integers

## Project Structure

```
udp-socket-examples/
├── README.md
├── Makefile
├── src/
│   ├── timeServer-udp.c    # Time server implementation
│   ├── timeClient-udp.c    # Time client implementation
│   ├── flightServer-udp.c  # Flight server implementation
│   ├── flightClient-udp.c  # Flight client implementation
│   ├── getaddrs.c          # Address resolution utility
│   ├── print-info.h        # Address info printing utilities
│   └── print-info.c
└── common/
    ├── flight.h            # Flight data structures
    ├── flight.c
    ├── slist.h             # Linked list implementation
    ├── slist.c
    ├── snode.h
    └── snode.c
```

## Differences from TCP

- **Connectionless**: No `connect()`, `listen()`, or `accept()` calls
- **Message-oriented**: Data sent/received as complete datagrams
- **Unreliable**: No guarantee of delivery or ordering
- **Faster**: Lower overhead, suitable for simple request-response patterns

## Testing

1. Start a server in one terminal
2. Run the corresponding client in another terminal
3. Observe the communication

For testing across machines:
- Replace `localhost` with the server's IP address or hostname
- Ensure firewall allows UDP traffic on the chosen port

## Troubleshooting

**"Address already in use"**: Another process is using the port. Choose a different port or stop the conflicting process.

**"Connection refused"**: Ensure the server is running before starting the client.

**No response**: Check firewall settings and ensure both programs are using the same port number.

## License

This project is part of CSCI 307 Networks and Security coursework at Bucknell University.

## Author

Developed as part of CSCI 307 coursework.

---

*README generated with AI assistance*

