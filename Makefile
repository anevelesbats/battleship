TARGET = battleship
OBJS = battleship.o game.o rand.o
CFLAGS += -std=c99 -Wall -Wextra -g -Wno-error=unused-variable -Wno-unused-parameter

$(TARGET): $(OBJS)

test-fiona: test-fiona.o print.o battleship.o
	$(CC) $(CFLAGS) -o $@ $^

test-antoine: game.o test-antoine.o 
	$(CC) $(CFLAGS) -o $@ $^

test-raphael: battleship.o game.o print.o
	$(CC) $(CFLAGS) -o $@ $^

test-all: battleship.o game.o print.o
	$(CC) $(CFLAGS) -o $@ $^

clean:
	$(RM) $(TARGET) $(OBJS) test-fiona test-antoine test-raphael test-all

.PHONY: clean
