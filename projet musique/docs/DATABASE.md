# 🎵 MyMusicDNA - Database Schema

## Vue d'ensemble

La base de données SQLite contient 6 tables principales pour gérer les utilisateurs, leur historique de recherche, leurs favoris, leurs playlists et leur profil musical unique.

## Tables

### 1. users
Stocke les informations des utilisateurs.

```sql
CREATE TABLE users (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    username TEXT UNIQUE NOT NULL,
    email TEXT UNIQUE NOT NULL,
    password_hash TEXT NOT NULL,
    theme TEXT DEFAULT 'dark',
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    last_login TIMESTAMP
);
```

**Colonnes:**
- `id`: ID unique de l'utilisateur
- `username`: Nom d'utilisateur unique
- `email`: Email unique
- `password_hash`: Hash sécurisé du mot de passe
- `theme`: Thème préféré (dark, stars, love, music, rock, fun)
- `created_at`: Date d'inscription
- `last_login`: Dernière connexion

### 2. search_history
Enregistre toutes les recherches effectuées.

```sql
CREATE TABLE search_history (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER NOT NULL,
    song_title TEXT NOT NULL,
    artist TEXT NOT NULL,
    searched_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY(user_id) REFERENCES users(id)
);
```

**Utilité:**
- Historique personnel
- Génération de Music DNA
- Recommandations

### 3. favorites
Chansons marquées comme favoris.

```sql
CREATE TABLE favorites (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER NOT NULL,
    song_id TEXT NOT NULL,
    title TEXT NOT NULL,
    artist TEXT NOT NULL,
    added_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY(user_id) REFERENCES users(id),
    UNIQUE(user_id, song_id)
);
```

**Contrainte:** Un favori par chanson par utilisateur

### 4. playlists
Playlists créées par les utilisateurs.

```sql
CREATE TABLE playlists (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER NOT NULL,
    name TEXT NOT NULL,
    description TEXT,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY(user_id) REFERENCES users(id)
);
```

### 5. playlist_songs
Chansons dans les playlists.

```sql
CREATE TABLE playlist_songs (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    playlist_id INTEGER NOT NULL,
    song_id TEXT NOT NULL,
    title TEXT NOT NULL,
    artist TEXT NOT NULL,
    added_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY(playlist_id) REFERENCES playlists(id)
);
```

### 6. music_dna
Profils musicaux générés par l'IA.

```sql
CREATE TABLE music_dna (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER UNIQUE NOT NULL,
    personality TEXT,
    favorite_genres TEXT,
    mood TEXT,
    description TEXT,
    generated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY(user_id) REFERENCES users(id)
);
```

**Contenus:**
- Personnalité musicale
- Genres préférés (JSON)
- Humeur musicale
- Description personnalisée

## Exemples de Requêtes

### Récupérer les top 10 chansons
```sql
SELECT song_title, artist, COUNT(*) as count
FROM search_history
GROUP BY song_title
ORDER BY count DESC
LIMIT 10;
```

### Récupérer les favoris d'un utilisateur
```sql
SELECT * FROM favorites
WHERE user_id = 1
ORDER BY added_at DESC;
```

### Générer Music DNA
```sql
SELECT 
    u.username,
    COUNT(DISTINCT sh.song_title) as unique_songs,
    COUNT(DISTINCT sh.artist) as unique_artists,
    GROUP_CONCAT(DISTINCT sh.artist) as artists_list
FROM users u
LEFT JOIN search_history sh ON u.id = sh.user_id
WHERE u.id = 1
GROUP BY u.id;
```

## Relationshipss

```
users (1) ─── (*) search_history
users (1) ─── (*) favorites
users (1) ─── (*) playlists ─── (*) playlist_songs
users (1) ─── (1) music_dna
```

## Performance

- Index sur `user_id` pour requêtes fréquentes
- Index sur `song_id` pour recherches
- UNIQUE constraint pour éviter les doublons

## Backup

Effectuez des backups réguliers:
```bash
cp musicdna.db musicdna.db.backup
```
