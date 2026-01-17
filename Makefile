# Makefile pour ChargeCraft - Partie B
# Compilation C11 avec warnings

CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Iinclude
LDFLAGS =
TARGET = chargecraft

# Dossiers
SRCDIR = src
OBJDIR = build
INCDIR = include

# Fichiers sources (sans json_loader et csv_loader)
SOURCES = $(SRCDIR)/main.c \
          $(SRCDIR)/queue.c \
          $(SRCDIR)/slist.c \
          $(SRCDIR)/stack.c \
          $(SRCDIR)/rules.c \
          $(SRCDIR)/nary.c \
          $(SRCDIR)/events.c \
          $(SRCDIR)/station_index.c \
          $(SRCDIR)/dlist.c

# Fichiers objets
OBJECTS = $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SOURCES))

# Cible par défaut
all: $(TARGET)

# Lien de l'exécutable
$(TARGET): $(OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $^
	@echo "✓ Compilation réussie : $(TARGET)"

# Règle générique pour les .o
$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Créer le dossier build s'il n'existe pas
$(OBJDIR):
	mkdir -p $(OBJDIR)

# Nettoyage
clean:
	rm -rf $(OBJDIR) $(TARGET)
	@echo "✓ Nettoyage effectué"

# Recompilation complète
rebuild: clean all

# Cibles phony
.PHONY: all clean rebuild

# Dépendances des headers (simplifié)
$(OBJDIR)/main.o: $(INCDIR)/queue.h $(INCDIR)/slist.h $(INCDIR)/stack.h $(INCDIR)/nary.h $(INCDIR)/events.h $(INCDIR)/station_index.h $(INCDIR)/rules.h
$(OBJDIR)/queue.o: $(INCDIR)/queue.h
$(OBJDIR)/slist.o: $(INCDIR)/slist.h
$(OBJDIR)/stack.o: $(INCDIR)/stack.h
$(OBJDIR)/rules.o: $(INCDIR)/rules.h $(INCDIR)/stack.h $(INCDIR)/station_index.h
$(OBJDIR)/nary.o: $(INCDIR)/nary.h $(INCDIR)/queue.h $(INCDIR)/station_index.h
$(OBJDIR)/events.o: $(INCDIR)/events.h $(INCDIR)/queue.h
$(OBJDIR)/station_index.o: $(INCDIR)/station_index.h
$(OBJDIR)/dlist.o: $(INCDIR)/dlist.h