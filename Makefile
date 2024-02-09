CC = clang++
CFLAGS = -o bin/pong -lnova-r8-cpp

all: src/main.cc src/pong.cc
	$(CC) $(CFLAGS) $^

clean:
	rm -f bin/pong
