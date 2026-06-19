/**
 * MyMusicDNA - HTTP Server
 * Serveur HTTP simple avec endpoints API
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
    #include <winsock2.h>
    #include <windows.h>
    /* #pragma comment(lib, "ws2_32.lib"); */  /* For MSVC; ignore with GCC */
    typedef int socklen_t;
    #define close closesocket
#else
    #include <unistd.h>
    #include <sys/types.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <pthread.h>
#endif
#include "config.h"
#include "db.h"
#include "auth.h"
#include "music.h"
#include "ai.h"

/* Buffer pour les requêtes */
typedef struct {
    char method[10];
    char path[256];
    char query[512];
    char body[4096];
    char headers[2048];
    char token[256];
} Request;

/* Global pour le socket serveur */
static int server_socket = -1;

/**
 * Parse une requête HTTP
 */
void parse_request(const char *data, Request *req) {
    memset(req, 0, sizeof(Request));

    sscanf(data, "%9s %255s", req->method, req->path);

    /* Parse la query string */
    char *q = strchr(req->path, '?');
    if (q) {
        strcpy(req->query, q + 1);
        *q = '\0';
    }

    /* Extrait le token du header Authorization */
    const char *auth_header = strstr(data, "Authorization: Bearer ");
    if (auth_header) {
        sscanf(auth_header, "Authorization: Bearer %255s", req->token);
    }

    /* Parse le body (POST) - cherche \r\n\r\n */
    const char *body_start = strstr(data, "\r\n\r\n");
    if (body_start) {
        const char *body_ptr = body_start + 4;
        int body_len = strlen(body_ptr);
        if (body_len > 0 && body_len < 4096) {
            strncpy(req->body, body_ptr, 4095);
            req->body[4095] = '\0';
        }
    }
}

/**
 * Envoie une réponse HTTP
 */
void send_response(int client, int status, const char *content_type, const char *body) {
    char response[8192];
    const char *status_text = "OK";

    if (status == 400) status_text = "Bad Request";
    else if (status == 401) status_text = "Unauthorized";
    else if (status == 404) status_text = "Not Found";
    else if (status == 500) status_text = "Internal Server Error";

    sprintf(response,
            "HTTP/1.1 %d %s\r\n"
            "Content-Type: %s\r\n"
            "Content-Length: %zu\r\n"
            "Access-Control-Allow-Origin: *\r\n"
            "Connection: close\r\n"
            "\r\n"
            "%s",
            status, status_text, content_type, strlen(body), body);

    send(client, response, strlen(response), 0);
}

/**
 * Handler pour endpoints - auth
 */
void handle_auth(Request *req, int client) {
    char response[2048];

    if (strcmp(req->method, "POST") == 0) {
        if (strstr(req->path, "/register")) {
            /* Extraction du JSON (simple) */
            char username[100], email[100], password[100];
            sscanf(req->body, "{\"username\":\"%[^\"]\",\"email\":\"%[^\"]\",\"password\":\"%[^\"]\"",
                   username, email, password);

            int user_id = auth_register(username, email, password);
            if (user_id > 0) {
                sprintf(response, "{\"status\":\"success\",\"message\":\"Registered\",\"user_id\":%d}", user_id);
                send_response(client, 200, "application/json", response);
            } else {
                sprintf(response, "{\"status\":\"error\",\"message\":\"Registration failed\"}");
                send_response(client, 400, "application/json", response);
            }
        } else if (strstr(req->path, "/login")) {
            char username[100], password[100];
            memset(username, 0, 100);
            memset(password, 0, 100);
            sscanf(req->body, "{\"username\":\"%[^\"]\",\"password\":\"%[^\"]\"",
                   username, password);

            printf("📍 DEBUG login: body='%s'\n", req->body);
            printf("📍 DEBUG login: parsed username='%s' password='%s'\n", username, password);

            char *token = auth_login(username, password);
            if (token) {
                sprintf(response, "{\"status\":\"success\",\"token\":\"%s\"}", token);
                send_response(client, 200, "application/json", response);
            } else {
                sprintf(response, "{\"status\":\"error\",\"message\":\"Invalid credentials\"}");
                send_response(client, 401, "application/json", response);
            }
        }
    }
}

/**
 * Handler pour endpoints - music
 */
void handle_music(Request *req, int client) {
    (void)client;  /* May be used in responses */

    if (strstr(req->path, "/search") && strlen(req->query) > 0) {
        char query[256];
        sscanf(req->query, "q=%255s", query);

        char *results = music_search(query);
        send_response(client, 200, "application/json", results);

    } else if (strstr(req->path, "/song/")) {
        char song_id[50];
        sscanf(req->path, "/api/music/song/%[^/]", song_id);

        char *details = music_get_details(song_id);
        send_response(client, 200, "application/json", details);

    } else if (strstr(req->path, "/recommendations/")) {
        char song_id[50];
        sscanf(req->path, "/api/music/recommendations/%[^/]", song_id);

        char *recs = music_get_recommendations(song_id);
        send_response(client, 200, "application/json", recs);
    }
}

/**
 * Handler pour endpoints - favorites
 */
void handle_favorites(Request *req, int client) {
    (void)client;  /* May be used in responses */

    if (!strlen(req->token)) {
        send_response(client, 401, "application/json", "{\"error\":\"Unauthorized\"}");
        return;
    }

    /* Pour démo: user_id = 1 */
    int user_id = 1;

    if (strcmp(req->method, "GET") == 0) {
        char *favorites = db_get_favorites(user_id);
        send_response(client, 200, "application/json", favorites);

    } else if (strcmp(req->method, "POST") == 0) {
        char song_id[50], title[200], artist[200];
        sscanf(req->body, "{\"song_id\":\"%[^\"]\",\"title\":\"%[^\"]\",\"artist\":\"%[^\"]\"",
               song_id, title, artist);

        if (db_add_favorite(user_id, song_id, title, artist)) {
            send_response(client, 201, "application/json", "{\"status\":\"added\"}");
        } else {
            send_response(client, 400, "application/json", "{\"error\":\"Failed\"}");
        }

    } else if (strcmp(req->method, "DELETE") == 0) {
        char song_id[50];
        sscanf(req->path, "/api/favorites/%[^/]", song_id);

        if (db_remove_favorite(user_id, song_id)) {
            send_response(client, 200, "application/json", "{\"status\":\"removed\"}");
        } else {
            send_response(client, 400, "application/json", "{\"error\":\"Failed\"}");
        }
    }
}

/**
 * Handler pour endpoints - music-dna
 */
void handle_music_dna(Request *req, int client) {
    (void)client;  /* May be used in responses */
    int user_id = 1; /* Pour démo */

    if (strstr(req->path, "/generate") && strcmp(req->method, "POST") == 0) {
        char *dna = ai_analyze_music_dna(user_id);
        send_response(client, 200, "application/json", dna);

    } else if (strcmp(req->method, "GET") == 0) {
        char *dna = db_get_music_dna(user_id);
        send_response(client, 200, "application/json", dna);
    }
}

/**
 * Handler pour endpoints - stats
 */
void handle_stats(Request *req, int client) {
    char response[4096];

    if (strstr(req->path, "/top-songs")) {
        char *songs = db_get_top_songs(10);
        send_response(client, 200, "application/json", songs);

    } else if (strstr(req->path, "/top-artists")) {
        char *artists = db_get_top_artists(10);
        send_response(client, 200, "application/json", artists);

    } else if (strstr(req->path, "/user-count")) {
        int count = db_get_user_count();
        sprintf(response, "{\"count\":%d}", count);
        send_response(client, 200, "application/json", response);
    }
}

/**
 * Handler pour les fichiers statiques (frontend)
 */
void handle_static(Request *req, int client) {
    char filepath[512];

    if (strcmp(req->path, "/") == 0) {
        strcpy(filepath, "../frontend/index.html");
    } else {
        sprintf(filepath, "../frontend%s", req->path);
    }

    FILE *f = fopen(filepath, "rb");
    if (!f) {
        send_response(client, 404, "text/html", "<h1>404 Not Found</h1>");
        return;
    }

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *content = malloc(size + 1);
    fread(content, 1, size, f);
    content[size] = '\0';
    fclose(f);

    const char *content_type = "text/html";
    if (strstr(filepath, ".css")) content_type = "text/css";
    else if (strstr(filepath, ".js")) content_type = "application/javascript";
    else if (strstr(filepath, ".json")) content_type = "application/json";
    else if (strstr(filepath, ".png")) content_type = "image/png";
    else if (strstr(filepath, ".jpg")) content_type = "image/jpeg";

    char response[size + 256];
    sprintf(response,
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: %s\r\n"
            "Content-Length: %ld\r\n"
            "Connection: close\r\n"
            "\r\n"
            "%s",
            content_type, size, content);

    send(client, response, strlen(response), 0);
    free(content);
}

/**
 * Thread pour gérer chaque client
 */
#ifdef _WIN32
DWORD WINAPI client_handler(LPVOID arg) {
#else
void* client_handler(void *arg) {
#endif
    int client = *(int*)arg;
    free(arg);

    char buffer[BUFFER_SIZE];
    int bytes = recv(client, buffer, BUFFER_SIZE - 1, 0);

    if (bytes > 0) {
        buffer[bytes] = '\0';
        
        /* Find Content-Length header */
        int content_length = 0;
        const char *cl_header = strstr(buffer, "Content-Length: ");
        if (cl_header) {
            sscanf(cl_header, "Content-Length: %d", &content_length);
        }
        
        /* Find where headers end (blank line) */
        const char *body_marker = strstr(buffer, "\r\n\r\n");
        if (body_marker) {
            int header_len = body_marker - buffer + 4;
            int body_received = bytes - header_len;
            int body_needed = content_length - body_received;
            
            printf("\n📍 Request: Headers=%d, ContentLength=%d, BodyReceived=%d, BodyNeeded=%d\n", 
                   header_len, content_length, body_received, body_needed);
            
            /* If body not fully received, read more */
            if (body_needed > 0 && body_needed < 4096) {
                printf("📍 Waiting for %d more bytes of body...\n", body_needed);
                int extra = recv(client, buffer + bytes, body_needed, 0);
                if (extra > 0) {
                    bytes += extra;
                    buffer[bytes] = '\0';
                    printf("📍 Received %d more bytes, total now: %d\n", extra, bytes);
                }
            }
        }

        Request req;
        parse_request(buffer, &req);

        printf("📍 %s %s\n", req.method, req.path);

        /* Route les endpoints */
        if (strstr(req.path, "/api/auth")) {
            handle_auth(&req, client);
        } else if (strstr(req.path, "/api/music")) {
            handle_music(&req, client);
        } else if (strstr(req.path, "/api/favorites")) {
            handle_favorites(&req, client);
        } else if (strstr(req.path, "/api/music-dna")) {
            handle_music_dna(&req, client);
        } else if (strstr(req.path, "/api/stats")) {
            handle_stats(&req, client);
        } else {
            handle_static(&req, client);
        }
    }

    close(client);
    return 0;
}

/**
 * Démarre le serveur
 */
void start_server(int port) {
    struct sockaddr_in server_addr, client_addr;
    int client;
    socklen_t addr_len = sizeof(client_addr);

#ifdef _WIN32
    WSADATA wsa_data;
    if (WSAStartup(MAKEWORD(2, 2), &wsa_data) != 0) {
        fprintf(stderr, "❌ WSAStartup failed\n");
        return;
    }
#endif

    /* Crée le socket */
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation error");
        return;
    }

#ifdef _WIN32
    const char opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
#else
    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
#endif

    /* Bind */
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        return;
    }

    /* Listen */
    listen(server_socket, MAX_CONNECTIONS);
    printf("\n🚀 Serveur MyMusicDNA lancé sur http://localhost:%d\n", port);
    printf("📊 Accédez à http://localhost:%d\n\n", port);

    /* Accepte les connexions */
    while (1) {
        client = accept(server_socket, (struct sockaddr*)&client_addr, &addr_len);
        if (client < 0) continue;

        /* Crée un thread pour chaque client */
        int *client_ptr = malloc(sizeof(int));
        *client_ptr = client;

#ifdef _WIN32
        HANDLE thread = CreateThread(NULL, 0, client_handler, 
                                     (LPVOID)client_ptr, 0, NULL);
        if (thread) CloseHandle(thread);
#else
        pthread_t thread;
        pthread_create(&thread, NULL, client_handler, client_ptr);
        pthread_detach(thread);
#endif
    }

#ifdef _WIN32
    WSACleanup();
#endif
    close(server_socket);
}

/**
 * Main
 */
int main(int argc, char *argv[]) {
    (void)argc;  (void)argv;
    printf("🎵 ====================================\n");
    printf("🎵 MyMusicDNA - AI Music Explorer\n");
    printf("🎵 ====================================\n\n");

    /* Initialise la base de données */
    if (!db_init()) {
        fprintf(stderr, "❌ Impossible d'initialiser la BD\n");
        return 1;
    }

    /* Lance le serveur */
    start_server(SERVER_PORT);

    /* Ferme la BD */
    db_close();

    return 0;
}
