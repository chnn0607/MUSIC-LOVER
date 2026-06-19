# MyMusicDNA Backend Makefile
# Compile le serveur C avec SQLite3

CC = gcc
CFLAGS = -Wall -Wextra -pthread -g

# Linker flags
ifneq ($(OS),Windows_NT)
LIBS = -lsqlite3 -lpthread -lm
else
LIBS = -lsqlite3 -lpthread -lws2_32 -lm
endif

# Fichiers source
SOURCES = server.c db.c auth.c music.c ai.c
OBJECTS = $(SOURCES:.c=.o)
EXECUTABLE = server

# Cibles
all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)
	@echo "✅ Build complet: ./server"

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(EXECUTABLE)
	@echo "🧹 Nettoyage terminé"

run: $(EXECUTABLE)
	./$(EXECUTABLE)

help:
	@echo "Commandes disponibles:"
	@echo "  make       - Compile le projet"
	@echo "  make run   - Lance le serveur"
	@echo "  make clean - Nettoie les fichiers compilés"

.PHONY: all clean run help
