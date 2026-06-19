"""
MyMusicDNA - Configuration de la compilation Windows
Pour compiler sur Windows avec MinGW ou MSVC
"""

# Configuration pour Windows

## MinGW Setup

```
# 1. Télécharger et installer
- MinGW: https://www.mingw-w64.org/
- SQLite3: https://www.sqlite.org/download.html
- libcurl: https://curl.se/download.html

# 2. Ajouter les chemins d'accès à PATH
```

## Compilation Windows

```batch
# Avec MinGW
cd backend
gcc -o server.exe server.c db.c auth.c music.c ai.c -lsqlite3 -lcurl -lpthread -lws2_32 -lwsock32

# Lancer
server.exe
```

## Port sur Windows

Le code C a été écrit pour être portable:
- Utilise des APIs POSIX standard
- Les includes pour sockets sont adaptables
- SQLite3 fonctionne nativement sur Windows

## Alternative: Visual Studio

```
# Créer un projet Visual C++
# Ajouter les fichiers source
# Lier sqlite3.lib et libcurl.lib
# Compiler et exécuter
```

## Notes

- Assurez-vous que les ports (8080) ne sont pas bloqués
- Utilisez les chemins avec backslash \\ en C ou utilisez raw strings
- Le frontend fonctionne sur tous les navigateurs modernes

## Structure des Fichiers

Pour la portabilité, tous les fichiers utilisent:
- Chemins relatifs
- Extensions compatibles (.c, .h, .exe)
- Fonctions POSIX compatibles Windows
