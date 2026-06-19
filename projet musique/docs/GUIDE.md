# 🎵 MyMusicDNA - Guide Développeur

## 🚀 Démarrage Rapide

### Installation des Dépendances

**Linux/Mac:**
```bash
# Ubuntu/Debian
sudo apt-get install build-essential gcc sqlite3 libsqlite3-dev libcurl4-openssl-dev

# macOS
brew install sqlite curl
```

**Windows:**
- Installer [MinGW](https://www.mingw-w64.org/)
- Installer [SQLite3](https://www.sqlite.org/download.html)
- Installer [libcurl](https://curl.se/download.html)

### Compilation du Backend

```bash
cd backend
make clean
make

# Lancer le serveur
./server
```

### Lancer le Frontend

```bash
# Le serveur sert les fichiers statiques
# Ouvrez: http://localhost:8080
```

---

## 📁 Structure du Code

### Backend (C)

```
backend/
├── server.c         # Serveur HTTP principal
├── db.c/h          # Gestion SQLite
├── auth.c/h        # Authentification JWT
├── music.c/h       # Recherche musicale
├── ai.c/h          # Intégration IA
├── config.h        # Configuration
└── Makefile        # Build
```

### Frontend (JavaScript)

```
frontend/
├── index.html      # Structure principale
├── css/
│   ├── main.css    # Styles généraux
│   ├── themes.css  # 6 thèmes
│   └── responsive.css
└── js/
    ├── app.js      # Application principale
    ├── api.js      # Client API
    ├── auth.js     # Authentification
    ├── music.js    # Fonctions musicales
    ├── ui.js       # Composants UI
    └── utils.js    # Utilitaires
```

---

## 🔧 Configuration

### Backend (backend/config.h)

```c
#define SERVER_PORT 8080
#define DB_FILE "musicdna.db"
#define JWT_SECRET "your-secret-key"
#define GEMINI_API_KEY "your-api-key"
```

### Frontend (frontend/js/api.js)

```javascript
const API_BASE_URL = 'http://localhost:8080/api';
```

---

## 🎯 Workflow de Développement

### 1. Ajouter une Nouvelle Fonctionnalité

#### Backend
```c
// 1. Déclarer dans db.h
int db_new_function(int param);

// 2. Implémenter dans db.c
int db_new_function(int param) {
    // ...
}

// 3. Ajouter l'endpoint dans server.c
void handle_new_endpoint(Request *req, int client) {
    // ...
    api.post('/new-endpoint', ...);
}

// 4. Compiler et tester
make clean && make
```

#### Frontend
```javascript
// 1. Ajouter la fonction d'API (js/api.js)
api.newEndpoint = () => api.post('/new-endpoint', {});

// 2. Ajouter la logique (js/music.js ou autre)
async function handleNewFeature() {
    const result = await api.newEndpoint();
    // ...
}

// 3. Ajouter le bouton (js/ui.js ou pages)
// <button onclick="handleNewFeature()">Cliquez</button>
```

---

## 📝 Convention de Code

### C Backend

```c
/**
 * Description courte
 * Description longue si nécessaire
 */
int function_name(param_type param_name) {
    // Implémentation
    return result;
}
```

### JavaScript Frontend

```javascript
/**
 * Description courte
 */
async function functionName(paramName) {
    try {
        const result = await api.endpoint();
        return result;
    } catch (error) {
        log.error('Error: ' + error.message);
    }
}
```

---

## 🧪 Tests

### Backend

```bash
cd tests
gcc test_auth.c -o test_auth -lsqlite3
./test_auth
```

### Frontend

Ouvrir la console:
- Chrome: F12 → Console
- Vérifier les logs: `log.info()`, `log.error()`

---

## 🐛 Debugging

### Backend
```c
// Activer le debug
#define DEBUG_MODE 1

// Dans le code
if (DEBUG_MODE) {
    printf("DEBUG: variable = %d\n", variable);
}
```

### Frontend
```javascript
// Ouvrir la console
console.log('Debug info:', variable);

// Utiliser les helpers
log.debug('Message');
log.info('Info');
log.error('Erreur');
```

---

## 🚀 Optimisations

### Performance Backend
- Utiliser les índex SQLite
- Cache des résultats API
- Compression des réponses

### Performance Frontend
- Debounce pour les recherches
- Throttle pour les événements souris
- Lazy loading des images

---

## 📚 Ressources Utiles

- [SQLite Documentation](https://www.sqlite.org/docs.html)
- [libcurl Documentation](https://curl.se/libcurl/)
- [JWT Introduction](https://jwt.io/introduction)
- [Gemini API](https://ai.google.dev/)

---

## 🤝 Contribution

1. Fork le projet
2. Créer une branche (`git checkout -b feature/NewFeature`)
3. Commit vos changements (`git commit -m 'Add NewFeature'`)
4. Push (`git push origin feature/NewFeature`)
5. Ouvrir une Pull Request

---

## 📋 Checklist pour Nouvelles Fonctionnalités

- [ ] Code écrit et compilé sans erreurs
- [ ] Tests effectués
- [ ] Documentation mise à jour
- [ ] Pas de compilation warnings
- [ ] Code commenté
- [ ] Responsive design (si frontend)
- [ ] Compatible avec tous les thèmes

---

## ❓ FAQ

**Q: Comment ajouter une API externe?**
A: Utilisez libcurl dans `ai.c` pour les appels HTTPS

**Q: Comment ajouter un nouveau thème?**
A: Ajoutez les variables CSS dans `frontend/css/themes.css`

**Q: Comment déboguer les requêtes HTTP?**
A: Utilisez curl ou les DevTools du navigateur

---

## 📞 Support

Pour toute question, consultez les fichiers docs/ ou ouvrez une issue!
