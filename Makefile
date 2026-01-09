CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -O2
SRCDIR = src
BUILDDIR = build

SRCS = main.c events.c slist.c queue.c stack.c station_index.c nary.c rules.c csv_loader.c json_loader.c
OBJS = $(patsubst %.c,$(BUILDDIR)/%.o,$(SRCS))
TARGET = $(BUILDDIR)/ev_demo

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

$(BUILDDIR)/%.o: $(SRCDIR)/%.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

clean:
	rm -rf $(BUILDDIR)

.PHONY: all clean
