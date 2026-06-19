/**
 * MyMusicDNA - Simple API Test
 * Tests des endpoints API
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *endpoint;
    char *method;
    char *description;
} APITest;

void test_music_search() {
    printf("🧪 Test: Music Search\n");
    printf("   GET /api/music/search?q=Blinding%%20Lights\n");
    printf("   Expected: Liste de chansons\n");
    printf("✅ Test défini\n\n");
}

void test_favorites() {
    printf("🧪 Test: Favorites\n");
    printf("   GET /api/favorites\n");
    printf("   POST /api/favorites (ajout)\n");
    printf("   DELETE /api/favorites/:id (suppression)\n");
    printf("✅ Tests définis\n\n");
}

void test_music_dna() {
    printf("🧪 Test: Music DNA\n");
    printf("   GET /api/music-dna\n");
    printf("   POST /api/music-dna/generate\n");
    printf("✅ Tests définis\n\n");
}

void test_stats() {
    printf("🧪 Test: Statistics\n");
    printf("   GET /api/stats/top-songs\n");
    printf("   GET /api/stats/top-artists\n");
    printf("   GET /api/stats/user-count\n");
    printf("✅ Tests définis\n\n");
}

int main() {
    printf("🎵 MyMusicDNA - API Tests\n");
    printf("═════════════════════════════════\n\n");
    
    printf("Instruction: Lancer le serveur puis exécuter:\n\n");
    printf("curl http://localhost:8080/api/stats/top-songs\n\n");
    
    test_music_search();
    test_favorites();
    test_music_dna();
    test_stats();
    
    printf("✨ Tests de documentation terminés\n");
    printf("Pour des tests réels, utilisez curl ou Postman\n");
    
    return 0;
}
