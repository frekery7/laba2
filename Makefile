CC = gcc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Werror -pedantic

TARGET = avlset
SRCS = main.c avl.c
OBJS = $(SRCS:.c=.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c avl.h
	$(CC) $(CFLAGS) -c main.c -o main.o

avl.o: avl.c avl.h
	$(CC) $(CFLAGS) -c avl.c -o avl.o

clean:
	rm -f $(OBJS) $(TARGET)
