# 🎵 MyMusicDNA - API Documentation

## Base URL
```
http://localhost:8080/api
```

## Authentification

Les endpoints protégés nécessitent un token JWT dans le header:
```
Authorization: Bearer <token>
```

---

## 🔐 Authentification

### Inscription
```
POST /auth/register

Body:
{
    "username": "john_doe",
    "email": "john@example.com",
    "password": "secure123"
}

Response:
{
    "status": "success",
    "message": "Registered",
    "user_id": 1
}
```

### Connexion
```
POST /auth/login

Body:
{
    "username": "john_doe",
    "password": "secure123"
}

Response:
{
    "status": "success",
    "token": "eyJhbGc..."
}
```

---

## 🎵 Musique

### Recherche
```
GET /music/search?q=Blinding%20Lights

Response:
[
    {
        "id": "1",
        "title": "Blinding Lights",
        "artist": "The Weeknd",
        "album": "After Hours",
        "genre": "Synthwave Pop",
        "year": 2019
    }
]
```

### Détails Chanson
```
GET /music/song/1

Response:
{
    "id": "1",
    "title": "Blinding Lights",
    "artist": "The Weeknd",
    "album": "After Hours",
    "genre": "Synthwave Pop",
    "year": 2019,
    "duration": 200,
    "image": "https://..."
}
```

### Recommandations
```
GET /music/recommendations/1

Response:
[
    {
        "id": "10",
        "title": "Save Your Tears",
        "artist": "The Weeknd",
        "genre": "Synthwave Pop"
    }
]
```

---

## ❤️ Favoris

### Lister les Favoris
```
GET /favorites
Authorization: Bearer <token>

Response:
[
    {
        "id": "1",
        "title": "Blinding Lights",
        "artist": "The Weeknd",
        "added_at": "2024-01-15T10:30:00Z"
    }
]
```

### Ajouter un Favori
```
POST /favorites
Authorization: Bearer <token>

Body:
{
    "song_id": "1",
    "title": "Blinding Lights",
    "artist": "The Weeknd"
}

Response:
{
    "status": "added"
}
```

### Supprimer un Favori
```
DELETE /favorites/1
Authorization: Bearer <token>

Response:
{
    "status": "removed"
}
```

---

## 🎶 Playlists

### Lister les Playlists
```
GET /playlists
Authorization: Bearer <token>

Response:
[
    {
        "id": 1,
        "name": "Mes Favoris Pop",
        "songs": 15
    }
]
```

### Créer une Playlist
```
POST /playlists
Authorization: Bearer <token>

Body:
{
    "name": "Mes Favoris Pop",
    "description": "Mes meilleures chansons pop"
}

Response:
{
    "id": 1,
    "status": "created"
}
```

### Ajouter une Chanson à la Playlist
```
POST /playlists/1/songs
Authorization: Bearer <token>

Body:
{
    "song_id": "1",
    "title": "Blinding Lights",
    "artist": "The Weeknd"
}
```

### Obtenir les Chansons d'une Playlist
```
GET /playlists/1/songs

Response:
[
    {
        "id": "1",
        "title": "Blinding Lights",
        "artist": "The Weeknd"
    }
]
```

---

## 🧬 Music DNA

### Obtenir Music DNA
```
GET /music-dna
Authorization: Bearer <token>

Response:
{
    "personality": "Tu es un mélomane chill...",
    "genres": "Pop, Indie, R&B",
    "mood": "Énergique",
    "description": "Utilisateur passionné..."
}
```

### Générer Music DNA
```
POST /music-dna/generate
Authorization: Bearer <token>

Response:
{
    "personality": "...",
    "genres": "...",
    "mood": "...",
    "description": "..."
}
```

---

## 📊 Statistiques

### Top Chansons
```
GET /stats/top-songs

Response:
[
    {
        "title": "Blinding Lights",
        "artist": "The Weeknd",
        "searches": 150
    }
]
```

### Top Artistes
```
GET /stats/top-artists

Response:
[
    {
        "artist": "The Weeknd",
        "searches": 250
    }
]
```

### Nombre d'Utilisateurs
```
GET /stats/user-count

Response:
{
    "count": 150
}
```

---

## 🔧 Codes de Statut

| Code | Signification |
|------|--------------|
| 200 | OK |
| 201 | Created |
| 400 | Bad Request |
| 401 | Unauthorized |
| 404 | Not Found |
| 500 | Server Error |

---

## ⚠️ Erreurs Courantes

### Token expiré
```json
{
    "status": "error",
    "message": "Token expired"
}
```

### Email existant
```json
{
    "status": "error",
    "message": "Email already registered"
}
```

---

## 📚 Exemples avec cURL

### Inscription
```bash
curl -X POST http://localhost:8080/api/auth/register \
  -H "Content-Type: application/json" \
  -d '{"username":"john","email":"john@example.com","password":"secure123"}'
```

### Connexion
```bash
curl -X POST http://localhost:8080/api/auth/login \
  -H "Content-Type: application/json" \
  -d '{"username":"john","password":"secure123"}'
```

### Recherche
```bash
curl "http://localhost:8080/api/music/search?q=Blinding%20Lights"
```

### Favoris (avec token)
```bash
curl http://localhost:8080/api/favorites \
  -H "Authorization: Bearer YOUR_TOKEN"
```
