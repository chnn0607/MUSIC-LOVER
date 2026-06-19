# MyMusicDNA - Root Makefile
# Gère la compilation et l'exécution du projet complet

.PHONY: help build run clean test docs install

# Variables
BACKEND_DIR = backend
FRONTEND_DIR = frontend
DOCS_DIR = docs

help:
	@echo "🎵 MyMusicDNA - Make Commands"
	@echo "================================"
	@echo "  make build      - Compile le backend"
	@echo "  make run        - Lance le serveur"
	@echo "  make clean      - Nettoie les fichiers compilés"
	@echo "  make test       - Lance les tests"
	@echo "  make docs       - Génère la documentation"
	@echo "  make install    - Installe les dépendances"
	@echo "  make help       - Affiche cette aide"

build:
	@echo "🔨 Compilation du backend..."
	cd $(BACKEND_DIR) && make clean && make
	@echo "✅ Build terminé"

run: build
	@echo "🚀 Lancement du serveur..."
	@echo "📍 Accédez à http://localhost:8080"
	cd $(BACKEND_DIR) && ./server

clean:
	@echo "🧹 Nettoyage..."
	cd $(BACKEND_DIR) && make clean
	rm -rf $(BACKEND_DIR)/*.o $(BACKEND_DIR)/server musicdna.db
	@echo "✅ Nettoyage terminé"

test:
	@echo "🧪 Tests..."
	@if [ -d "tests" ]; then \
		cd tests && make clean && make; \
	else \
		echo "❌ Dossier tests/ non trouvé"; \
	fi

docs:
	@echo "📚 Documentation disponible:"
	@echo "  - README.md"
	@echo "  - docs/API.md"
	@echo "  - docs/DATABASE.md"
	@echo "  - docs/GUIDE.md"

install:
	@echo "📦 Installation des dépendances..."
	@echo "Linux/Debian:"
	@echo "  sudo apt-get install build-essential gcc sqlite3 libsqlite3-dev libcurl4-openssl-dev"
	@echo ""
	@echo "macOS:"
	@echo "  brew install sqlite curl"

rebuild: clean build
	@echo "✅ Rebuild terminé"

.DEFAULT_GOAL := help
