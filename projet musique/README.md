# 🎵 MyMusicDNA - AI Music Explorer

Une application musicale universitaire moderne avec intelligence artificielle, analysant votre personnalité musicale unique.

## 🎯 Concept

MyMusicDNA permet aux utilisateurs de :
- 🔍 Rechercher des chansons et artistes
- ❤️ Créer des favoris et playlists
- 🧬 Analyser leur "Music DNA" avec l'IA
- 🎨 Personnaliser l'interface avec 6 thèmes
- 📊 Consulter leurs statistiques musicales
- 🤖 Recevoir des recommandations IA

## 🛠️ Technologies

| Composant | Technologie |
|-----------|-------------|
| Backend | C (SQLite3, libcurl, cJSON) |
| Frontend | HTML5, CSS3, JavaScript (Vanilla) |
| Base de données | SQLite |
| API Musique | Spotify API (mock données) |
| API IA | Gemini (simulation mode apprenti) |
| Authentification | JWT simple |
| Port | 8080 |

## 📁 Structure

```
project-mymusicdna/
├── backend/
│   ├── server.c              # Serveur HTTP principal
│   ├── db.c & db.h           # Gestion SQLite
│   ├── auth.c & auth.h       # Authentification JWT
│   ├── api.c & api.h         # Endpoints API
│   ├── music.c & music.h     # Recherche musique
│   ├── ai.c & ai.h           # Intégration Gemini
│   ├── playlist.c & playlist.h
│   ├── favorites.c & favorites.h
│   ├── stats.c & stats.h
│   ├── Makefile              # Build C
│   └── config.h              # Configuration
├── frontend/
│   ├── index.html            # Page d'accueil
│   ├── pages/
│   │   ├── login.html
│   │   ├── register.html
│   │   ├── search.html
│   │   ├── song-details.html
│   │   ├── favorites.html
│   │   ├── playlists.html
│   │   ├── profile.html
│   │   ├── music-dna.html
│   │   ├── stats.html
│   │   ├── themes.html
│   │   └── history.html
│   ├── css/
│   │   ├── main.css          # Style principal
│   │   ├── themes.css        # Thèmes
│   │   └── responsive.css
│   ├── js/
│   │   ├── app.js            # Logique principale
│   │   ├── api.js            # Client API
│   │   ├── auth.js           # Gestion auth
│   │   ├── music.js          # Recherche musique
│   │   ├── ui.js             # Interactions UI
│   │   └── utils.js
│   └── assets/               # Icônes, images
├── docs/
│   ├── API.md                # Documentation API
│   ├── DATABASE.md           # Schéma DB
│   ├── GUIDE.md              # Guide développeur
│   └── FEATURES.md           # Fonctionnalités
├── tests/
│   ├── test_auth.c
│   ├── test_api.c
│   └── test_db.c
├── Makefile                  # Build global
├── .github/
│   └── copilot-instructions.md
└── config.json               # Configuration API

```

## 🚀 Démarrage Rapide

### Prérequis
- GCC ou Clang
- Make
- SQLite3
- libcurl
- cJSON

### Installation

```bash
# 1. Clone et navigue
cd musique.projet

# 2. Compile le backend
cd backend
make clean
make

# 3. Lance le serveur
./server

# 4. Ouvre frontend dans le navigateur
# http://localhost:8080
```

## 📚 Fonctionnalités

### 1️⃣ Authentification
- ✅ Inscription sécurisée
- ✅ Connexion avec JWT
- ✅ Session utilisateur
- ✅ Déconnexion

### 2️⃣ Recherche Musicale
- ✅ Recherche par titre/artiste
- ✅ Affichage détails chanson
- ✅ Historique recherches
- ✅ Cache local SQLite

### 3️⃣ Système de Favoris
- ✅ Ajouter/supprimer favoris
- ✅ Affichage liste complète
- ✅ Nombre de favoris

### 4️⃣ Playlists
- ✅ Créer playlists
- ✅ Renommer/supprimer
- ✅ Ajouter/retirer chansons
- ✅ Partager (simulation)

### 5️⃣ MUSIC DNA (IA Principal)
Analyse l'utilisateur et génère :
- 🧬 Personnalité musicale unique
- 🎵 Genres préférés
- 😊 Humeur musicale
- 📝 Description personnalisée

Exemple résultat :
> "Tu es un mélomane chill qui aime le pop indie et lo-fi. Ton humeur musicale : zen & introspectif. Tu découvres régulièrement des artistes alternatifs. 🎧"

### 6️⃣ Recommandations IA
- 🎵 Chansons similaires
- 👤 Artistes du même style
- 📊 Playlists personnalisées

### 7️⃣ Profil Utilisateur
- 👤 Informations compte
- 📈 Statistiques personnelles
- 🎨 Préférences thème
- 🧬 Affichage Music DNA

### 8️⃣ Statistiques
- 📊 Top 10 chansons globales
- 🎤 Artistes populaires
- 🎸 Genres tendance
- 👥 Nombre utilisateurs

### 9️⃣ Thèmes (6 Variantes)
| Thème | Description |
|-------|-------------|
| 🌙 Dark Mode | Classique sombre |
| ✨ Étoiles | Futuriste avec étoiles |
| ❤️ Amour | Rose et rouge |
| 🎵 Musique | Bleu vibrant |
| 🎸 Rock | Noir intense |
| 😺 Fun | Coloré avec chats |

Chaque thème personnalise :
- Couleurs principales
- Dégradés
- Animations
- Fond

## 🗄️ Base de Données

### Tables

**users**
```sql
CREATE TABLE users (
    id INTEGER PRIMARY KEY,
    username TEXT UNIQUE NOT NULL,
    email TEXT UNIQUE NOT NULL,
    password_hash TEXT NOT NULL,
    theme TEXT DEFAULT 'dark',
    created_at TIMESTAMP,
    last_login TIMESTAMP
);
```

**search_history**
```sql
CREATE TABLE search_history (
    id INTEGER PRIMARY KEY,
    user_id INTEGER,
    song_title TEXT,
    artist TEXT,
    searched_at TIMESTAMP,
    FOREIGN KEY(user_id) REFERENCES users(id)
);
```

**favorites**
```sql
CREATE TABLE favorites (
    id INTEGER PRIMARY KEY,
    user_id INTEGER,
    song_id TEXT,
    title TEXT,
    artist TEXT,
    added_at TIMESTAMP,
    FOREIGN KEY(user_id) REFERENCES users(id)
);
```

**playlists**
```sql
CREATE TABLE playlists (
    id INTEGER PRIMARY KEY,
    user_id INTEGER,
    name TEXT,
    description TEXT,
    created_at TIMESTAMP,
    FOREIGN KEY(user_id) REFERENCES users(id)
);
```

**playlist_songs**
```sql
CREATE TABLE playlist_songs (
    id INTEGER PRIMARY KEY,
    playlist_id INTEGER,
    song_id TEXT,
    title TEXT,
    artist TEXT,
    added_at TIMESTAMP,
    FOREIGN KEY(playlist_id) REFERENCES playlists(id)
);
```

**music_dna**
```sql
CREATE TABLE music_dna (
    id INTEGER PRIMARY KEY,
    user_id INTEGER UNIQUE,
    personality TEXT,
    favorite_genres TEXT,
    mood TEXT,
    description TEXT,
    generated_at TIMESTAMP,
    FOREIGN KEY(user_id) REFERENCES users(id)
);
```

## 🔌 API Endpoints

### Auth
```
POST   /api/auth/register      # Inscription
POST   /api/auth/login         # Connexion
POST   /api/auth/logout        # Déconnexion
GET    /api/auth/verify        # Vérifier token
```

### Musique
```
GET    /api/music/search       # Chercher chansons
GET    /api/music/song/:id     # Détails chanson
GET    /api/music/artist/:id   # Infos artiste
```

### Favoris
```
GET    /api/favorites          # Liste favoris
POST   /api/favorites          # Ajouter favori
DELETE /api/favorites/:id      # Retirer favori
```

### Playlists
```
GET    /api/playlists          # Liste playlists
POST   /api/playlists          # Créer playlist
PUT    /api/playlists/:id      # Modifier playlist
DELETE /api/playlists/:id      # Supprimer playlist
POST   /api/playlists/:id/songs # Ajouter chanson
```

### Music DNA
```
GET    /api/music-dna          # Obtenir Music DNA
POST   /api/music-dna/generate # Générer nouveau
```

### Stats
```
GET    /api/stats/top-songs
GET    /api/stats/top-artists
GET    /api/stats/top-genres
GET    /api/stats/user-count
```

## 📖 Documentation

- [API Documentation](docs/API.md)
- [Database Schema](docs/DATABASE.md)
- [Developer Guide](docs/GUIDE.md)
- [Features Details](docs/FEATURES.md)

## 🎓 Pour Étudiants

Ce projet est **parfait pour apprendre** :
- ✅ Communication HTTP en C
- ✅ Gestion de bases de données
- ✅ Architecture client-serveur
- ✅ Intégration API externes
- ✅ Sécurité (hachage, JWT)
- ✅ Frontend moderne avec Vanilla JS
- ✅ Design responsive
- ✅ Bonnes pratiques de code

## 🐛 Tests

```bash
cd tests
make
./run_tests
```

## 📝 Licences & Crédits

- **Spotify API** : Pour données musicales (simulation)
- **Gemini API** : Pour IA (simulation)
- **SQLite** : Base de données
- **cJSON** : Parsing JSON

## 👨‍💻 Contribution

Contributions bienvenues ! Pour les étudiants désireux d'améliorer le projet.

## 📧 Support

Besoin d'aide ? Consultez les docs ou ouvrez une issue !

---

**Version** : 1.0.0 | **Date** : 2026-06-18 | **Status** : 🚀 Production-Ready
