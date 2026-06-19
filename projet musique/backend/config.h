/**
 * MyMusicDNA - Configuration Header
 * Configuration globale de l'application
 */

#ifndef CONFIG_H
#define CONFIG_H

/* ==================== SERVEUR ==================== */
#define SERVER_PORT 8080
#define SERVER_HOST "localhost"
#define MAX_CONNECTIONS 100
#define BUFFER_SIZE 4096

/* ==================== DATABASE ==================== */
#define DB_FILE "musicdna.db"
#define DB_TIMEOUT 5000

/* ==================== JWT ==================== */
#define JWT_SECRET "mysupersecretsecret2026!"
#define JWT_EXPIRY 86400  /* 24 heures */

/* ==================== API EXTERNE ==================== */
#define SPOTIFY_API_BASE "https://api.spotify.com/v1"
#define GEMINI_API_BASE "https://generativelanguage.googleapis.com/v1beta/models"
#define GEMINI_MODEL "gemini-pro"

/* ==================== GEMINI API KEY ==================== */
/* À remplacer avec votre clé API Gemini */
#define GEMINI_API_KEY "YOUR_GEMINI_API_KEY_HERE"

/* ==================== CACHE ==================== */
#define CACHE_SIZE 100
#define CACHE_TTL 3600  /* 1 heure */

/* ==================== PATHS ==================== */
#define FRONTEND_DIR "./frontend"
#define LOGS_DIR "./logs"

/* ==================== SÉCURITÉ ==================== */
#define PASSWORD_MIN_LENGTH 6
#define USERNAME_MIN_LENGTH 3
#define MAX_LOGIN_ATTEMPTS 5
#define LOGIN_ATTEMPT_TIMEOUT 300  /* 5 minutes */

/* ==================== THÈMES ==================== */
#define THEMES_COUNT 6
#define THEMES_LIST {"dark", "stars", "love", "music", "rock", "fun"}

/* ==================== DEBUG ==================== */
#define DEBUG_MODE 1
#define LOG_LEVEL 3  /* 1=ERROR, 2=WARNING, 3=INFO, 4=DEBUG */

#endif /* CONFIG_H */
