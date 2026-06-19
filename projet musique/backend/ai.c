/**
 * MyMusicDNA - AI Implementation
 * Simulation Gemini pour débutants
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ai.h"
#include "db.h"

/**
 * Analyse le Music DNA d'un utilisateur
 * Simulation pour débutants (en production: utiliser Gemini API)
 */
char* ai_analyze_music_dna(int user_id) {
    static char result[2048];

    /* Récupère les données utilisateur */
    /* char *favorites = db_get_favorites(user_id); */  /* Not used yet */

    /* Génération simulée de Music DNA */
    const char *personalities[] = {
        "Tu es un amoureux du pop moderne qui aime découvrir les artistes tendance.",
        "Tu es un mélomane chill qui préfère la musique lo-fi et relaxante.",
        "Tu es un passionné de rock classique avec une touche d'indépendant.",
        "Tu es un fan de R&B et soul, appréciant les émotions authentiques.",
        "Tu as un goût musical éclectique qui mélange tous les genres.",
    };

    const char *moods[] = {
        "Énergique",
        "Chill",
        "Mélancolique",
        "Joyeux",
        "Introspectif",
    };

    int idx = user_id % 5;

    sprintf(result, "{\"personality\":\"%s\",\"mood\":\"%s\",\"genres\":\"Pop, Indie, R&B\",\"description\":\"Utilisateur %d - Amoureux de musique moderne et découverte artistique\"}",
            personalities[idx], moods[idx], user_id);

    /* Sauvegarde dans BD */
    db_save_music_dna(user_id, personalities[idx], "Pop, Indie, R&B", moods[idx],
                      "Utilisateur passionné par la découverte musicale");

    return result;
}

/**
 * Obtient des recommandations IA
 */
char* ai_get_recommendations(int user_id) {
    (void)user_id;  /* Unused parameter */
    static char result[2048];

    strcpy(result, "{");
    strcat(result, "\"songs\":[");
    strcat(result, "{\"id\":\"r1\",\"title\":\"Song Discovery 1\",\"artist\":\"Artist A\"}");
    strcat(result, ",{\"id\":\"r2\",\"title\":\"Song Discovery 2\",\"artist\":\"Artist B\"}");
    strcat(result, "],");
    strcat(result, "\"artists\":[");
    strcat(result, "{\"id\":\"a1\",\"name\":\"Artist Similar\",\"reason\":\"Style similaire\"}");
    strcat(result, "]}");

    return result;
}

/**
 * Analyse une chanson
 */
char* ai_analyze_song(const char *title, const char *artist) {
    static char result[2048];

    sprintf(result, 
        "{\"title\":\"%s\",\"artist\":\"%s\","
        "\"summary\":\"Une chanson moderne avec des touches synthétiques.\","
        "\"meaning\":\"L'artiste explore les thèmes de la connexion humaine.\","
        "\"mood\":\"Énergique et positif\","
        "\"genre_info\":\"Pop synthétique contemporain\"}",
        title, artist);

    return result;
}
