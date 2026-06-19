/**
 * MyMusicDNA - Music API Header
 * Recherche et infos musicales
 */

#ifndef MUSIC_H
#define MUSIC_H

typedef struct {
    char id[50];
    char title[200];
    char artist[200];
    char album[200];
    char genre[50];
    char image_url[500];
} Music;

/* ==================== FONCTIONS ==================== */

/* Recherche */
char* music_search(const char *query);
char* music_get_details(const char *song_id);
char* music_get_recommendations(const char *song_id);

/* Données mock (pour démo) */
char* music_get_mock_data(const char *query);

#endif /* MUSIC_H */
