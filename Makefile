CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -O2 -Iinclude

SRCDIR = src
OBJDIR = build

OBJS = $(OBJDIR)/main.o $(OBJDIR)/events.o $(OBJDIR)/slist.o $(OBJDIR)/queue.o \
       $(OBJDIR)/stack.o $(OBJDIR)/station_index.o $(OBJDIR)/nary.o \
       $(OBJDIR)/rules.o $(OBJDIR)/csv_loader.o $(OBJDIR)/json_loader.o

all: $(OBJDIR) ev_demo

$(OBJDIR):
	@mkdir -p $(OBJDIR)

ev_demo: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJDIR) ev_demo
