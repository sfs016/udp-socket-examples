CC = gcc
CFLAGS = -std=gnu99 -Wall -g #-DDEBUG
SRC_DIR = src
COMMON_DIR = common

EXECS = $(SRC_DIR)/getaddrs $(SRC_DIR)/timeClient-udp $(SRC_DIR)/timeServer-udp $(SRC_DIR)/flightClient-udp $(SRC_DIR)/flightServer-udp
OBJS = $(SRC_DIR)/print-info.o $(COMMON_DIR)/slist.o $(COMMON_DIR)/snode.o $(COMMON_DIR)/flight.o

all: $(EXECS)

$(SRC_DIR)/print-info.o: $(SRC_DIR)/print-info.c $(SRC_DIR)/print-info.h
	$(CC) -c $(CFLAGS) $(SRC_DIR)/print-info.c -o $(SRC_DIR)/print-info.o

$(SRC_DIR)/getaddrs: $(SRC_DIR)/getaddrs.c $(SRC_DIR)/print-info.o
	$(CC) $(CFLAGS) $(SRC_DIR)/getaddrs.c $(SRC_DIR)/print-info.o -o $(SRC_DIR)/getaddrs

$(SRC_DIR)/timeClient-udp: $(SRC_DIR)/timeClient-udp.c
	$(CC) $(CFLAGS) $(SRC_DIR)/timeClient-udp.c -o $(SRC_DIR)/timeClient-udp

$(SRC_DIR)/timeServer-udp: $(SRC_DIR)/timeServer-udp.c
	$(CC) $(CFLAGS) $(SRC_DIR)/timeServer-udp.c -o $(SRC_DIR)/timeServer-udp

$(COMMON_DIR)/snode.o: $(COMMON_DIR)/snode.h $(COMMON_DIR)/snode.c
	$(CC) $(CFLAGS) -c $(COMMON_DIR)/snode.c -o $(COMMON_DIR)/snode.o

$(COMMON_DIR)/slist.o: $(COMMON_DIR)/slist.h $(COMMON_DIR)/slist.c $(COMMON_DIR)/snode.o
	$(CC) $(CFLAGS) -c $(COMMON_DIR)/slist.c -o $(COMMON_DIR)/slist.o

$(COMMON_DIR)/flight.o: $(COMMON_DIR)/flight.h $(COMMON_DIR)/flight.c $(COMMON_DIR)/slist.o
	$(CC) $(CFLAGS) -c $(COMMON_DIR)/flight.c -o $(COMMON_DIR)/flight.o

$(SRC_DIR)/flightClient-udp: $(SRC_DIR)/flightClient-udp.c $(COMMON_DIR)/flight.o $(COMMON_DIR)/slist.o
	$(CC) $(CFLAGS) $(SRC_DIR)/flightClient-udp.c $(COMMON_DIR)/flight.o $(COMMON_DIR)/slist.o -o $(SRC_DIR)/flightClient-udp

$(SRC_DIR)/flightServer-udp: $(SRC_DIR)/flightServer-udp.c $(COMMON_DIR)/flight.o $(COMMON_DIR)/slist.o $(COMMON_DIR)/snode.o
	$(CC) $(CFLAGS) $(SRC_DIR)/flightServer-udp.c $(COMMON_DIR)/flight.o $(COMMON_DIR)/slist.o $(COMMON_DIR)/snode.o -o $(SRC_DIR)/flightServer-udp

.PHONY: clean
clean:
	/bin/rm -rf $(EXECS) $(SRC_DIR)/print-info.o $(COMMON_DIR)/*.o $(SRC_DIR)/*~ $(COMMON_DIR)/*~
