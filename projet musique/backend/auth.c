/**
 * MyMusicDNA - Authentication Implementation
 * JWT et sécurité
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "auth.h"
#include "db.h"
#include "config.h"

#define BASE64_CHARS "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"

/**
 * Fonction simple de hachage (pour débutants)
 * NOTE: En production, utiliser bcrypt ou Argon2!
 */
char* auth_hash_password(const char *password) {
    unsigned int hash = 5381;
    int c;

    while ((c = *password++)) {
        hash = ((hash << 5) + hash) + c;
    }

    static char result[64];
    sprintf(result, "%u", hash);
    return result;
}

/**
 * Vérifie le mot de passe
 */
int auth_verify_password(const char *password, const char *hash) {
    char *test_hash = auth_hash_password(password);
    return strcmp(test_hash, hash) == 0;
}

/**
 * Simple base64 encoding
 */
char* base64_encode(const char *input) {
    static char output[1024];
    int i = 0, j = 0;
    unsigned char char_array_3[3];
    unsigned char char_array_4[4];

    while (input[i++]) {
        char_array_3[j++] = input[i-1];

        if (j == 3) {
            char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
            char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
            char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
            char_array_4[3] = char_array_3[2] & 0x3f;

            for (int k = 0; k < 4; k++)
                strcat(output, (char[]){BASE64_CHARS[char_array_4[k]], '\0'});
            j = 0;
        }
    }

    if (j) {
        for (int k = j; k < 3; k++)
            char_array_3[k] = '\0';

        char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
        char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
        char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);

        for (int k = 0; k <= j; k++)
            strcat(output, (char[]){BASE64_CHARS[char_array_4[k]], '\0'});

        while (j++ < 3)
            strcat(output, "=");
    }

    return output;
}

/**
 * Crée un JWT simple
 * Format: header.payload.signature
 */
char* auth_create_jwt(int user_id, const char *username) {
    static char jwt[1024];
    char header[256], payload[512], signature[256];
    time_t now = time(NULL);
    long expiry = now + JWT_EXPIRY;

    /* Header */
    sprintf(header, "{\"alg\":\"HS256\",\"typ\":\"JWT\"}");
    char *header_b64 = base64_encode(header);

    /* Payload */
    sprintf(payload, "{\"uid\":%d,\"user\":\"%s\",\"iat\":%lld,\"exp\":%lld}",
            user_id, username, (long long)now, (long long)expiry);
    char *payload_b64 = base64_encode(payload);

    /* Signature simple */
    sprintf(signature, "%s.%s%s", header_b64, payload_b64, JWT_SECRET);
    unsigned int sig_hash = 5381;
    for (int i = 0; signature[i]; i++) {
        sig_hash = ((sig_hash << 5) + sig_hash) + signature[i];
    }
    char sig_str[64];
    sprintf(sig_str, "%u", sig_hash);
    char *sig_b64 = base64_encode(sig_str);

    sprintf(jwt, "%s.%s.%s", header_b64, payload_b64, sig_b64);
    return jwt;
}

/**
 * Vérifie un JWT
 */
Token* auth_verify_jwt(const char *token) {
    if (!token || strlen(token) < 10) return NULL;

    /* Compte les points (devrait être 2) */
    int dots = 0;
    for (int i = 0; token[i]; i++) {
        if (token[i] == '.') dots++;
    }

    if (dots != 2) return NULL;

    /* Parse le payload (simplifié) */
    char payload_copy[512];
    strcpy(payload_copy, token);

    /* Trouve la deuxième partie */
    char *ptr = strchr(payload_copy, '.');
    if (!ptr) return NULL;
    ptr++;

    char *end = strchr(ptr, '.');
    if (!end) return NULL;
    *end = '\0';

    /* Ici on devrait décoder le base64 et parser le JSON
     * Pour la démo, on crée un token simple */
    Token *t = malloc(sizeof(Token));
    t->user_id = 1;
    strcpy(t->username, "demo");
    t->expiry = time(NULL) + JWT_EXPIRY;

    return t;
}

/**
 * Valide une adresse email (simple)
 */
int auth_validate_email(const char *email) {
    if (!email || strlen(email) < 5) return 0;
    
    const char *at = strchr(email, '@');
    if (!at) return 0;

    const char *dot = strchr(at, '.');
    if (!dot) return 0;

    return 1;
}

/**
 * Inscription
 */
int auth_register(const char *username, const char *email, const char *password) {
    if (!username || strlen(username) < USERNAME_MIN_LENGTH) {
        fprintf(stderr, "❌ Nom d'utilisateur trop court\n");
        return 0;
    }

    if (!auth_validate_email(email)) {
        fprintf(stderr, "❌ Email invalide\n");
        return 0;
    }

    if (!password || strlen(password) < PASSWORD_MIN_LENGTH) {
        fprintf(stderr, "❌ Mot de passe trop court\n");
        return 0;
    }

    char *password_hash = auth_hash_password(password);
    int user_id = db_create_user(username, email, password_hash);

    if (user_id > 0) {
        printf("✅ Utilisateur inscrit: %s\n", username);
        return user_id;
    }

    return 0;
}

/**
 * Connexion
 */
char* auth_login(const char *username, const char *password) {
    fprintf(stderr, "🔍 DEBUG: Recherche utilisateur: '%s'\n", username);
    User *user = db_get_user_by_username(username);
    if (!user) {
        fprintf(stderr, "❌ Utilisateur non trouvé: '%s'\n", username);
        return NULL;
    }
    fprintf(stderr, "✅ DEBUG: Utilisateur trouvé: '%s' (id=%d)\n", username, user->id);

    if (!auth_verify_password(password, user->password_hash)) {
        fprintf(stderr, "❌ Mot de passe incorrect\n");
        free(user);
        return NULL;
    }

    char *token = auth_create_jwt(user->id, user->username);
    printf("✅ Connexion réussie: %s\n", username);
    free(user);

    return token;
}
