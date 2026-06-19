/**
 * MyMusicDNA - Simple Auth Test
 * Tests de base pour l'authentification
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../backend/auth.h"
#include "../backend/db.h"

void test_password_hash() {
    printf("🧪 Test: Password Hashing\n");
    
    char *password = "test123";
    char *hash1 = auth_hash_password(password);
    char *hash2 = auth_hash_password(password);
    
    if (strcmp(hash1, hash2) == 0) {
        printf("✅ Hashes identiques\n");
    } else {
        printf("❌ Hashes différents\n");
    }
}

void test_email_validation() {
    printf("\n🧪 Test: Email Validation\n");
    
    struct {
        char *email;
        int expected;
    } tests[] = {
        {"test@example.com", 1},
        {"invalid.email", 0},
        {"@example.com", 0},
        {"test@", 0},
        {NULL, 0}
    };
    
    for (int i = 0; tests[i].email != NULL; i++) {
        int result = auth_validate_email(tests[i].email);
        if (result == tests[i].expected) {
            printf("✅ %s: %s\n", tests[i].email, result ? "valide" : "invalide");
        } else {
            printf("❌ %s: résultat inattendu\n", tests[i].email);
        }
    }
}

void test_jwt() {
    printf("\n🧪 Test: JWT Token\n");
    
    char *token = auth_create_jwt(1, "testuser");
    
    if (token && strlen(token) > 0) {
        printf("✅ Token généré: %s\n", token);
        
        Token *t = auth_verify_jwt(token);
        if (t) {
            printf("✅ Token valide, user_id: %d\n", t->user_id);
            free(t);
        } else {
            printf("❌ Vérification du token échouée\n");
        }
    } else {
        printf("❌ Génération du token échouée\n");
    }
}

int main() {
    printf("🎵 MyMusicDNA - Auth Tests\n");
    printf("═════════════════════════════════\n\n");
    
    test_password_hash();
    test_email_validation();
    test_jwt();
    
    printf("\n✨ Tests terminés\n");
    return 0;
}
