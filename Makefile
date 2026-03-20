CC=gcc
CFLAGS=-Wall

all:
	$(CC) $(CFLAGS) sender.c -o sender

clean:
	rm -f sender