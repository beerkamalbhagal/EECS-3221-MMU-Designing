# makefile for Virtual Memeory Unit (MMU)
#
# usage: make mmu 

CC=gcc
CFLAGS=-Wall

# Add any extra .c files you write here (e.g. tlb.c page_table.c)
SRCS    = mmu.c
OBJS    = $(SRCS:.c=.o)
TARGET  = mmu

# 'all' is first so a plain `make` builds the program
all: $(TARGET)

# link step: object files -> executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# compile step: any .c -> .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf *.o
	rm -rf $(TARGET)
	rm -f output128.csv output256.csv

.PHONY: all clean