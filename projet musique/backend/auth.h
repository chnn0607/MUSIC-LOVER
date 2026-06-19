/**
 * MyMusicDNA - Authentication Header
 * Gestion JWT et authentification
 */

#ifndef AUTH_H
#define AUTH_H

typedef struct {
    int user_id;
    char username[100];
    long expiry;
} Token;

/* ==================== FONCTIONS ==================== */

/* Hachage de mot de passe */
char* auth_hash_password(const char *password);
int auth_verify_password(const char *password, const char *hash);

/* Tokens JWT */
char* auth_create_jwt(int user_id, const char *username);
Token* auth_verify_jwt(const char *token);

/* Authentification */
int auth_register(const char *username, const char *email, const char *password);
char* auth_login(const char *username, const char *password);
int auth_validate_email(const char *email);

#endif /* AUTH_H */
