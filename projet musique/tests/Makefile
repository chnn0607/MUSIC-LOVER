# MyMusicDNA - Tests Makefile

CC = gcc
CFLAGS = -Wall -Wextra -g
LIBS = -lsqlite3 -lpthread -lm

# Fichiers de test
TESTS = test_auth test_api test_db

all: $(TESTS)

test_auth: test_auth.c
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)
	@echo "✅ test_auth compilé"

test_api: test_api.c
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)
	@echo "✅ test_api compilé"

test_db: test_db.c
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)
	@echo "✅ test_db compilé"

run: $(TESTS)
	@echo "🧪 Exécution des tests..."
	@./test_auth
	@./test_api
	@./test_db

clean:
	rm -f $(TESTS) *.o
	@echo "🧹 Tests nettoyés"

.PHONY: all run clean
