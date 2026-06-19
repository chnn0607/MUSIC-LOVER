/**
 * MyMusicDNA - AI Integration Header
 * Intégration Gemini API
 */

#ifndef AI_H
#define AI_H

/* ==================== FONCTIONS ==================== */

/* Analyse Music DNA */
char* ai_analyze_music_dna(int user_id);
char* ai_get_recommendations(int user_id);
char* ai_analyze_song(const char *title, const char *artist);

#endif /* AI_H */
