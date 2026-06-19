/**
 * MyMusicDNA - Database Header
 * Gestion des opérations SQLite
 */

#ifndef DB_H
#define DB_H

#include <sqlite3.h>

/* Structure pour un utilisateur */
typedef struct {
    int id;
    char username[100];
    char email[100];
    char password_hash[255];
    char theme[20];
    char created_at[20];
} User;

/* Structure pour une chanson */
typedef struct {
    char id[50];
    char title[200];
    char artist[200];
    char album[200];
    char genre[50];
    char image_url[500];
    char release_date[20];
} Song;

/* Structure pour une playlist */
typedef struct {
    int id;
    int user_id;
    char name[200];
    char description[500];
    int song_count;
    char created_at[20];
} Playlist;

/* ==================== FONCTIONS ==================== */

/* Initialisation */
int db_init(void);
void db_close(void);

/* Users */
int db_create_user(const char *username, const char *email, const char *password_hash);
User* db_get_user(int user_id);
User* db_get_user_by_username(const char *username);
int db_update_user_theme(int user_id, const char *theme);

/* Search History */
int db_add_search_history(int user_id, const char *title, const char *artist);
char* db_get_search_history(int user_id, int limit);

/* Favorites */
int db_add_favorite(int user_id, const char *song_id, const char *title, const char *artist);
int db_remove_favorite(int user_id, const char *song_id);
char* db_get_favorites(int user_id);
int db_is_favorite(int user_id, const char *song_id);

/* Playlists */
int db_create_playlist(int user_id, const char *name, const char *description);
int db_rename_playlist(int playlist_id, const char *new_name);
int db_delete_playlist(int playlist_id);
char* db_get_playlists(int user_id);

/* Playlist Songs */
int db_add_song_to_playlist(int playlist_id, const char *song_id, const char *title, const char *artist);
int db_remove_song_from_playlist(int playlist_id, const char *song_id);
char* db_get_playlist_songs(int playlist_id);

/* Music DNA */
int db_save_music_dna(int user_id, const char *personality, const char *genres, const char *mood, const char *description);
char* db_get_music_dna(int user_id);

/* Statistics */
char* db_get_top_songs(int limit);
char* db_get_top_artists(int limit);
char* db_get_top_genres(int limit);
int db_get_user_count(void);

#endif /* DB_H */
