/**
 * MyMusicDNA - Music Implementation
 * Recherche musicale avec données mock
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "music.h"

/**
 * Données mock pour la démo
 */
char* music_get_mock_data(const char *query) {
    (void)query;  /* Unused parameter */
    static char result[4096];

    /* Données de test simplifiées */
    const char *mock_songs[] = {
        "{\"id\":\"1\",\"title\":\"Blinding Lights\",\"artist\":\"The Weeknd\",\"album\":\"After Hours\",\"genre\":\"Synthwave Pop\",\"year\":2019}",
        "{\"id\":\"2\",\"title\":\"Shape of You\",\"artist\":\"Ed Sheeran\",\"album\":\"÷\",\"genre\":\"Pop\",\"year\":2017}",
        "{\"id\":\"3\",\"title\":\"Uptown Funk\",\"artist\":\"Mark Ronson ft. Bruno Mars\",\"album\":\"Uptown Special\",\"genre\":\"Funk Pop\",\"year\":2014}",
        "{\"id\":\"4\",\"title\":\"Levitating\",\"artist\":\"Dua Lipa\",\"album\":\"Future Nostalgia\",\"genre\":\"Disco Pop\",\"year\":2020}",
        "{\"id\":\"5\",\"title\":\"Rolling in the Deep\",\"artist\":\"Adele\",\"album\":\"21\",\"genre\":\"Soul\",\"year\":2010}",
    };

    strcpy(result, "[");
    strcat(result, mock_songs[rand() % 5]);
    strcat(result, "]");

    return result;
}

/**
 * Recherche une chanson
 */
char* music_search(const char *query) {
    if (!query || strlen(query) == 0) {
        return "[]";
    }

    /* En production: appeler Spotify API
     * Pour démo: données mock */
    return music_get_mock_data(query);
}

/**
 * Obtient les détails d'une chanson
 */
char* music_get_details(const char *song_id) {
    static char result[2048];

    sprintf(result, "{\"id\":\"%s\",\"title\":\"Blinding Lights\",\"artist\":\"The Weeknd\",\"album\":\"After Hours\",\"genre\":\"Synthwave Pop\",\"year\":2019,\"duration\":200,\"image\":\"https://via.placeholder.com/300\"}",
            song_id);

    return result;
}

/**
 * Obtient des recommandations similaires
 */
char* music_get_recommendations(const char *song_id) {
    (void)song_id;  /* Unused parameter */
    static char result[4096];

    strcpy(result, "[");
    strcat(result, "{\"id\":\"10\",\"title\":\"Save Your Tears\",\"artist\":\"The Weeknd\",\"genre\":\"Synthwave Pop\"}");
    strcat(result, ",{\"id\":\"11\",\"title\":\"Starboy\",\"artist\":\"The Weeknd ft. Daft Punk\",\"genre\":\"Synth Pop\"}");
    strcat(result, ",{\"id\":\"12\",\"title\":\"Call Out My Name\",\"artist\":\"The Weeknd\",\"genre\":\"R&B\"}");
    strcat(result, "]");

    return result;
}
