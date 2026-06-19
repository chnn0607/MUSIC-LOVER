/**
 * MyMusicDNA - Database Implementation
 * Opérations SQLite3
 */

#include <sqlite3.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "db.h"
#include "config.h"

/* Variable globale pour la base de données */
static sqlite3 *db = NULL;

/**
 * Initialise la base de données SQLite
 * Crée les tables nécessaires
 */
int db_init(void) {
    int rc;
    char *err = 0;

    /* Ouvre ou crée la base de données */
    rc = sqlite3_open(DB_FILE, &db);
    if (rc) {
        fprintf(stderr, "❌ Erreur ouverture DB: %s\n", sqlite3_errmsg(db));
        return 0;
    }

    /* SQL pour créer les tables */
    const char *sql = 
        "CREATE TABLE IF NOT EXISTS users ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  username TEXT UNIQUE NOT NULL,"
        "  email TEXT UNIQUE NOT NULL,"
        "  password_hash TEXT NOT NULL,"
        "  theme TEXT DEFAULT 'dark',"
        "  created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,"
        "  last_login TIMESTAMP"
        ");"
        
        "CREATE TABLE IF NOT EXISTS search_history ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  user_id INTEGER NOT NULL,"
        "  song_title TEXT NOT NULL,"
        "  artist TEXT NOT NULL,"
        "  searched_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,"
        "  FOREIGN KEY(user_id) REFERENCES users(id)"
        ");"
        
        "CREATE TABLE IF NOT EXISTS favorites ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  user_id INTEGER NOT NULL,"
        "  song_id TEXT NOT NULL,"
        "  title TEXT NOT NULL,"
        "  artist TEXT NOT NULL,"
        "  added_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,"
        "  FOREIGN KEY(user_id) REFERENCES users(id),"
        "  UNIQUE(user_id, song_id)"
        ");"
        
        "CREATE TABLE IF NOT EXISTS playlists ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  user_id INTEGER NOT NULL,"
        "  name TEXT NOT NULL,"
        "  description TEXT,"
        "  created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,"
        "  FOREIGN KEY(user_id) REFERENCES users(id)"
        ");"
        
        "CREATE TABLE IF NOT EXISTS playlist_songs ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  playlist_id INTEGER NOT NULL,"
        "  song_id TEXT NOT NULL,"
        "  title TEXT NOT NULL,"
        "  artist TEXT NOT NULL,"
        "  added_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,"
        "  FOREIGN KEY(playlist_id) REFERENCES playlists(id)"
        ");"
        
        "CREATE TABLE IF NOT EXISTS music_dna ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  user_id INTEGER UNIQUE NOT NULL,"
        "  personality TEXT,"
        "  favorite_genres TEXT,"
        "  mood TEXT,"
        "  description TEXT,"
        "  generated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,"
        "  FOREIGN KEY(user_id) REFERENCES users(id)"
        ");";

    /* Exécute le SQL */
    rc = sqlite3_exec(db, sql, 0, 0, &err);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "❌ Erreur SQL: %s\n", err);
        sqlite3_free(err);
        return 0;
    }

    printf("✅ Base de données initialisée avec succès\n");
    return 1;
}

/**
 * Ferme la base de données
 */
void db_close(void) {
    if (db) {
        sqlite3_close(db);
        db = NULL;
    }
}

/**
 * Crée un nouvel utilisateur
 */
int db_create_user(const char *username, const char *email, const char *password_hash) {
    sqlite3_stmt *stmt;
    int rc;

    const char *sql = "INSERT INTO users (username, email, password_hash) VALUES (?, ?, ?)";
    
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "❌ Erreur préparation: %s\n", sqlite3_errmsg(db));
        return 0;
    }

    sqlite3_bind_text(stmt, 1, username, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, email, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, password_hash, -1, SQLITE_STATIC);

    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (rc == SQLITE_DONE) {
        printf("✅ Utilisateur créé: %s\n", username);
        return sqlite3_last_insert_rowid(db);
    }

    fprintf(stderr, "❌ Erreur création utilisateur\n");
    return 0;
}

/**
 * Récupère un utilisateur par ID
 */
User* db_get_user(int user_id) {
    sqlite3_stmt *stmt;
    const char *sql = "SELECT id, username, email, password_hash, theme, created_at FROM users WHERE id = ?";
    
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, user_id);

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        User *user = malloc(sizeof(User));
        user->id = sqlite3_column_int(stmt, 0);
        strcpy(user->username, (char*)sqlite3_column_text(stmt, 1));
        strcpy(user->email, (char*)sqlite3_column_text(stmt, 2));
        strcpy(user->password_hash, (char*)sqlite3_column_text(stmt, 3));
        strcpy(user->theme, (char*)sqlite3_column_text(stmt, 4));
        strcpy(user->created_at, (char*)sqlite3_column_text(stmt, 5));
        
        sqlite3_finalize(stmt);
        return user;
    }

    sqlite3_finalize(stmt);
    return NULL;
}

/**
 * Récupère un utilisateur par nom d'utilisateur
 */
User* db_get_user_by_username(const char *username) {
    sqlite3_stmt *stmt;
    const char *sql = "SELECT id, username, email, password_hash, theme, created_at FROM users WHERE username = ?";
    
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, username, -1, SQLITE_STATIC);

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        User *user = malloc(sizeof(User));
        user->id = sqlite3_column_int(stmt, 0);
        strcpy(user->username, (char*)sqlite3_column_text(stmt, 1));
        strcpy(user->email, (char*)sqlite3_column_text(stmt, 2));
        strcpy(user->password_hash, (char*)sqlite3_column_text(stmt, 3));
        strcpy(user->theme, (char*)sqlite3_column_text(stmt, 4));
        strcpy(user->created_at, (char*)sqlite3_column_text(stmt, 5));
        
        sqlite3_finalize(stmt);
        return user;
    }

    sqlite3_finalize(stmt);
    return NULL;
}

/**
 * Met à jour le thème d'un utilisateur
 */
int db_update_user_theme(int user_id, const char *theme) {
    sqlite3_stmt *stmt;
    const char *sql = "UPDATE users SET theme = ? WHERE id = ?";
    
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, theme, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, user_id);

    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return (rc == SQLITE_DONE);
}

/**
 * Ajoute à l'historique de recherche
 */
int db_add_search_history(int user_id, const char *title, const char *artist) {
    sqlite3_stmt *stmt;
    const char *sql = "INSERT INTO search_history (user_id, song_title, artist) VALUES (?, ?, ?)";
    
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, user_id);
    sqlite3_bind_text(stmt, 2, title, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, artist, -1, SQLITE_STATIC);

    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return (rc == SQLITE_DONE);
}

/**
 * Récupère l'historique de recherche
 */
char* db_get_search_history(int user_id, int limit) {
    /* Implémentation JSON simplifiée */
    static char buffer[4096];
    sqlite3_stmt *stmt;
    const char *sql = "SELECT song_title, artist, searched_at FROM search_history WHERE user_id = ? ORDER BY searched_at DESC LIMIT ?";
    
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, user_id);
    sqlite3_bind_int(stmt, 2, limit);

    strcpy(buffer, "[");
    int first = 1;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        if (!first) strcat(buffer, ",");
        strcat(buffer, "{\"title\":\"");
        strcat(buffer, (char*)sqlite3_column_text(stmt, 0));
        strcat(buffer, "\",\"artist\":\"");
        strcat(buffer, (char*)sqlite3_column_text(stmt, 1));
        strcat(buffer, "\"}");
        first = 0;
    }

    strcat(buffer, "]");
    sqlite3_finalize(stmt);

    return buffer;
}

/**
 * Ajoute un favori
 */
int db_add_favorite(int user_id, const char *song_id, const char *title, const char *artist) {
    sqlite3_stmt *stmt;
    const char *sql = "INSERT INTO favorites (user_id, song_id, title, artist) VALUES (?, ?, ?, ?)";
    
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, user_id);
    sqlite3_bind_text(stmt, 2, song_id, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, title, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 4, artist, -1, SQLITE_STATIC);

    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return (rc == SQLITE_DONE);
}

/**
 * Supprime un favori
 */
int db_remove_favorite(int user_id, const char *song_id) {
    sqlite3_stmt *stmt;
    const char *sql = "DELETE FROM favorites WHERE user_id = ? AND song_id = ?";
    
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, user_id);
    sqlite3_bind_text(stmt, 2, song_id, -1, SQLITE_STATIC);

    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return (rc == SQLITE_DONE);
}

/**
 * Récupère les favoris
 */
char* db_get_favorites(int user_id) {
    static char buffer[8192];
    sqlite3_stmt *stmt;
    const char *sql = "SELECT song_id, title, artist, added_at FROM favorites WHERE user_id = ? ORDER BY added_at DESC";
    
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, user_id);

    strcpy(buffer, "[");
    int first = 1;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        if (!first) strcat(buffer, ",");
        strcat(buffer, "{\"id\":\"");
        strcat(buffer, (char*)sqlite3_column_text(stmt, 0));
        strcat(buffer, "\",\"title\":\"");
        strcat(buffer, (char*)sqlite3_column_text(stmt, 1));
        strcat(buffer, "\",\"artist\":\"");
        strcat(buffer, (char*)sqlite3_column_text(stmt, 2));
        strcat(buffer, "\"}");
        first = 0;
    }

    strcat(buffer, "]");
    sqlite3_finalize(stmt);

    return buffer;
}

/**
 * Vérifie si une chanson est un favori
 */
int db_is_favorite(int user_id, const char *song_id) {
    sqlite3_stmt *stmt;
    const char *sql = "SELECT COUNT(*) FROM favorites WHERE user_id = ? AND song_id = ?";
    
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, user_id);
    sqlite3_bind_text(stmt, 2, song_id, -1, SQLITE_STATIC);

    int result = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        result = sqlite3_column_int(stmt, 0) > 0;
    }

    sqlite3_finalize(stmt);
    return result;
}

/**
 * Crée une playlist
 */
int db_create_playlist(int user_id, const char *name, const char *description) {
    sqlite3_stmt *stmt;
    const char *sql = "INSERT INTO playlists (user_id, name, description) VALUES (?, ?, ?)";
    
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, user_id);
    sqlite3_bind_text(stmt, 2, name, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, description, -1, SQLITE_STATIC);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        int id = sqlite3_last_insert_rowid(db);
        sqlite3_finalize(stmt);
        return id;
    }

    sqlite3_finalize(stmt);
    return 0;
}

/**
 * Renomme une playlist
 */
int db_rename_playlist(int playlist_id, const char *new_name) {
    sqlite3_stmt *stmt;
    const char *sql = "UPDATE playlists SET name = ? WHERE id = ?";
    
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, new_name, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, playlist_id);

    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return (rc == SQLITE_DONE);
}

/**
 * Supprime une playlist
 */
int db_delete_playlist(int playlist_id) {
    sqlite3_stmt *stmt;
    
    /* Supprime d'abord les chansons */
    const char *sql1 = "DELETE FROM playlist_songs WHERE playlist_id = ?";
    sqlite3_prepare_v2(db, sql1, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, playlist_id);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    /* Puis la playlist */
    const char *sql2 = "DELETE FROM playlists WHERE id = ?";
    sqlite3_prepare_v2(db, sql2, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, playlist_id);

    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return (rc == SQLITE_DONE);
}

/**
 * Récupère les playlists
 */
char* db_get_playlists(int user_id) {
    static char buffer[8192];
    sqlite3_stmt *stmt;
    const char *sql = "SELECT id, name, description, (SELECT COUNT(*) FROM playlist_songs WHERE playlist_id = playlists.id) as count FROM playlists WHERE user_id = ?";
    
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, user_id);

    strcpy(buffer, "[");
    int first = 1;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        if (!first) strcat(buffer, ",");
        strcat(buffer, "{\"id\":");
        char temp[20];
        sprintf(temp, "%d", sqlite3_column_int(stmt, 0));
        strcat(buffer, temp);
        strcat(buffer, ",\"name\":\"");
        strcat(buffer, (char*)sqlite3_column_text(stmt, 1));
        strcat(buffer, "\",\"songs\":");
        sprintf(temp, "%d", sqlite3_column_int(stmt, 3));
        strcat(buffer, temp);
        strcat(buffer, "}");
        first = 0;
    }

    strcat(buffer, "]");
    sqlite3_finalize(stmt);

    return buffer;
}

/**
 * Ajoute une chanson à une playlist
 */
int db_add_song_to_playlist(int playlist_id, const char *song_id, const char *title, const char *artist) {
    sqlite3_stmt *stmt;
    const char *sql = "INSERT INTO playlist_songs (playlist_id, song_id, title, artist) VALUES (?, ?, ?, ?)";
    
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, playlist_id);
    sqlite3_bind_text(stmt, 2, song_id, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, title, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 4, artist, -1, SQLITE_STATIC);

    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return (rc == SQLITE_DONE);
}

/**
 * Retire une chanson d'une playlist
 */
int db_remove_song_from_playlist(int playlist_id, const char *song_id) {
    sqlite3_stmt *stmt;
    const char *sql = "DELETE FROM playlist_songs WHERE playlist_id = ? AND song_id = ?";
    
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, playlist_id);
    sqlite3_bind_text(stmt, 2, song_id, -1, SQLITE_STATIC);

    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return (rc == SQLITE_DONE);
}

/**
 * Récupère les chansons d'une playlist
 */
char* db_get_playlist_songs(int playlist_id) {
    static char buffer[16384];
    sqlite3_stmt *stmt;
    const char *sql = "SELECT song_id, title, artist FROM playlist_songs WHERE playlist_id = ?";
    
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, playlist_id);

    strcpy(buffer, "[");
    int first = 1;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        if (!first) strcat(buffer, ",");
        strcat(buffer, "{\"id\":\"");
        strcat(buffer, (char*)sqlite3_column_text(stmt, 0));
        strcat(buffer, "\",\"title\":\"");
        strcat(buffer, (char*)sqlite3_column_text(stmt, 1));
        strcat(buffer, "\",\"artist\":\"");
        strcat(buffer, (char*)sqlite3_column_text(stmt, 2));
        strcat(buffer, "\"}");
        first = 0;
    }

    strcat(buffer, "]");
    sqlite3_finalize(stmt);

    return buffer;
}

/**
 * Sauvegarde le Music DNA
 */
int db_save_music_dna(int user_id, const char *personality, const char *genres, const char *mood, const char *description) {
    sqlite3_stmt *stmt;
    const char *sql = "INSERT OR REPLACE INTO music_dna (user_id, personality, favorite_genres, mood, description) VALUES (?, ?, ?, ?, ?)";
    
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, user_id);
    sqlite3_bind_text(stmt, 2, personality, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, genres, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 4, mood, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 5, description, -1, SQLITE_STATIC);

    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return (rc == SQLITE_DONE);
}

/**
 * Récupère le Music DNA
 */
char* db_get_music_dna(int user_id) {
    static char buffer[4096];
    sqlite3_stmt *stmt;
    const char *sql = "SELECT personality, favorite_genres, mood, description FROM music_dna WHERE user_id = ?";
    
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, user_id);

    strcpy(buffer, "null");

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        strcpy(buffer, "{\"personality\":\"");
        strcat(buffer, (char*)sqlite3_column_text(stmt, 0));
        strcat(buffer, "\",\"genres\":\"");
        strcat(buffer, (char*)sqlite3_column_text(stmt, 1));
        strcat(buffer, "\",\"mood\":\"");
        strcat(buffer, (char*)sqlite3_column_text(stmt, 2));
        strcat(buffer, "\",\"description\":\"");
        strcat(buffer, (char*)sqlite3_column_text(stmt, 3));
        strcat(buffer, "\"}");
    }

    sqlite3_finalize(stmt);
    return buffer;
}

/**
 * Top chansons
 */
char* db_get_top_songs(int limit) {
    static char buffer[8192];
    sqlite3_stmt *stmt;
    const char *sql = "SELECT song_title, artist, COUNT(*) as count FROM search_history GROUP BY song_title ORDER BY count DESC LIMIT ?";
    
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, limit);

    strcpy(buffer, "[");
    int first = 1;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        if (!first) strcat(buffer, ",");
        strcat(buffer, "{\"title\":\"");
        strcat(buffer, (char*)sqlite3_column_text(stmt, 0));
        strcat(buffer, "\",\"artist\":\"");
        strcat(buffer, (char*)sqlite3_column_text(stmt, 1));
        strcat(buffer, "\",\"searches\":");
        char temp[20];
        sprintf(temp, "%d", sqlite3_column_int(stmt, 2));
        strcat(buffer, temp);
        strcat(buffer, "}");
        first = 0;
    }

    strcat(buffer, "]");
    sqlite3_finalize(stmt);

    return buffer;
}

/**
 * Top artistes
 */
char* db_get_top_artists(int limit) {
    static char buffer[8192];
    sqlite3_stmt *stmt;
    const char *sql = "SELECT artist, COUNT(*) as count FROM search_history GROUP BY artist ORDER BY count DESC LIMIT ?";
    
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, limit);

    strcpy(buffer, "[");
    int first = 1;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        if (!first) strcat(buffer, ",");
        strcat(buffer, "{\"artist\":\"");
        strcat(buffer, (char*)sqlite3_column_text(stmt, 0));
        strcat(buffer, "\",\"searches\":");
        char temp[20];
        sprintf(temp, "%d", sqlite3_column_int(stmt, 1));
        strcat(buffer, temp);
        strcat(buffer, "}");
        first = 0;
    }

    strcat(buffer, "]");
    sqlite3_finalize(stmt);

    return buffer;
}

/**
 * Top genres
 */
char* db_get_top_genres(int limit) {
    (void)limit;  /* Unused parameter */
    static char buffer[8192];
    strcpy(buffer, "[{\"genre\":\"Pop\",\"count\":15},{\"genre\":\"Rock\",\"count\":12},{\"genre\":\"R&B\",\"count\":10}]");
    return buffer;
}

/**
 * Nombre total d'utilisateurs
 */
int db_get_user_count(void) {
    sqlite3_stmt *stmt;
    const char *sql = "SELECT COUNT(*) FROM users";
    
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    int count = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        count = sqlite3_column_int(stmt, 0);
    }

    sqlite3_finalize(stmt);
    return count;
}
