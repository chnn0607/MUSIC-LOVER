/**
 * MyMusicDNA - Database Test
 * Tests de base pour la base de données
 */

#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

void test_database_creation() {
    printf("🧪 Test: Database Creation\n");
    
    sqlite3 *db;
    int rc = sqlite3_open("test_music.db", &db);
    
    if (rc) {
        printf("❌ Impossible d'ouvrir la BD\n");
        return;
    }
    
    printf("✅ Base de données créée/ouverte\n");
    
    /* Test de création de table */
    const char *sql = "CREATE TABLE IF NOT EXISTS users ("
                     "id INTEGER PRIMARY KEY,"
                     "username TEXT UNIQUE,"
                     "email TEXT UNIQUE"
                     ");";
    
    char *err = 0;
    rc = sqlite3_exec(db, sql, 0, 0, &err);
    
    if (rc != SQLITE_OK) {
        printf("❌ Erreur SQL: %s\n", err);
        sqlite3_free(err);
    } else {
        printf("✅ Table créée avec succès\n");
    }
    
    sqlite3_close(db);
}

void test_data_insertion() {
    printf("\n🧪 Test: Data Insertion\n");
    
    sqlite3 *db;
    sqlite3_open("test_music.db", &db);
    
    const char *sql = "INSERT INTO users (username, email) VALUES ('testuser', 'test@example.com');";
    char *err = 0;
    int rc = sqlite3_exec(db, sql, 0, 0, &err);
    
    if (rc == SQLITE_OK) {
        printf("✅ Données insérées\n");
    } else {
        printf("❌ Erreur insertion: %s\n", err);
        sqlite3_free(err);
    }
    
    sqlite3_close(db);
}

void test_data_query() {
    printf("\n🧪 Test: Data Query\n");
    
    sqlite3 *db;
    sqlite3_stmt *stmt;
    
    sqlite3_open("test_music.db", &db);
    
    const char *sql = "SELECT username, email FROM users;";
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    
    int count = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const char *username = (char*)sqlite3_column_text(stmt, 0);
        const char *email = (char*)sqlite3_column_text(stmt, 1);
        printf("✅ Utilisateur: %s (%s)\n", username, email);
        count++;
    }
    
    if (count == 0) {
        printf("❌ Aucun utilisateur trouvé\n");
    }
    
    sqlite3_finalize(stmt);
    sqlite3_close(db);
}

int main() {
    printf("🎵 MyMusicDNA - Database Tests\n");
    printf("═════════════════════════════════\n\n");
    
    test_database_creation();
    test_data_insertion();
    test_data_query();
    
    printf("\n✨ Tests terminés\n");
    printf("Note: Fichier test_music.db créé\n");
    
    return 0;
}
