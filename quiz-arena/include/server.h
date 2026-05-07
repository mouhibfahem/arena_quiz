#ifndef SERVER_H
#define SERVER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>
#include <time.h>
#include <stdint.h>
#include "protocol.h"
#include "thread_pool.h"
#include "database.h"
#include "utils.h"

/* ============================================================
   CONSTANTES DU SERVEUR
   ============================================================ */

#define MAX_EVENTS          10000
#define WORKER_THREADS      8
#define READ_BUFFER         4096
#define MAX_CLIENTS         10000
#define PING_INTERVAL_MS    30000
#define CLEANUP_INTERVAL_MS 60000

/* ============================================================
   FONCTIONS PRINCIPALES DU SERVEUR
   ============================================================ */

/**
 * Crée une socket serveur en mode non-bloquant (IPv6 dual-stack)
 * Retourne le descripteur, ou -1 si erreur
 */
int create_server_socket(int port);

/**
 * Thread principal d'acceptation (boucle epoll)
 */
void *accept_thread(void *arg);

/**
 * Gère la lecture d'un client (mode edge-triggered)
 */
void handle_client_read(int fd);

/**
 * Gère la déconnexion d'un client
 */
void handle_client_disconnect(int fd);

/**
 * Traite un message reçu d'un client (appelé par le thread pool)
 */
void process_client_message(int client_fd, const char *buffer, int len);

/**
 * Envoie le ping de keep-alive à un client
 */
void send_ping(int client_fd);

/**
 * Vérifie et nettoie les clients inactifs
 */
void cleanup_inactive_clients(void);

/* ============================================================
   INITIALISATION ET NETTOYAGE
   ============================================================ */

/**
 * Initialise le contexte serveur global
 */
int server_init(server_context_t *ctx, int port);

/**
 * Démarre le serveur (lance le thread d'acceptation)
 */
int server_start(server_context_t *ctx);

/**
 * Arrête proprement le serveur
 */
void server_shutdown(server_context_t *ctx);

/**
 * Libère toutes les ressources du serveur
 */
void server_destroy(server_context_t *ctx);

/* ============================================================
   FONCTIONS DU ROOM MANAGER
   ============================================================ */

int room_create(const char *name, question_category_t category,
                int max_players, game_mode_t mode);
int room_join(int room_id, int client_fd, const char *pseudo, player_role_t role);
int room_leave(int room_id, int client_fd);
void room_list_format(char *buffer, size_t size);
int room_count(void);
room_t *room_find_by_player_fd(int fd);
int room_set_ready(int room_id, int client_fd, int ready);
int room_start_game(int room_id);
room_t *find_room_by_id(int room_id);

/* ============================================================
   FONCTIONS DU GAME ENGINE
   ============================================================ */

int game_start(room_t *room);
int game_handle_buzz(room_t *room, const char *pseudo);
int game_handle_answer(room_t *room, const char *pseudo, const char *answer);
void update_ranking(room_t *room);
void broadcast_phase_change(room_t *room, game_phase_t phase);
int count_players(room_t *room);
int count_spectators(room_t *room);

/* ============================================================
   FONCTIONS DU CHAT
   ============================================================ */

int chat_add_message(room_t *room, const char *sender, const char *content);
int chat_whisper(room_t *room, const char *sender, const char *target, const char *content);
int chat_start(room_t *room);
void chat_stop(room_t *room);
int chat_system_message(room_t *room, const char *content);

/* ============================================================
   FONCTIONS DU BROADCAST
   ============================================================ */

int broadcast_to_room(room_t *room, const char *message, int include_spectators);
int broadcast_to_room_except(room_t *room, const char *message, int except_fd);
int send_to_player(room_t *room, const char *pseudo, const char *message);
int broadcast_to_room_except_pseudo(room_t *room, const char *message, const char *except_pseudo);
int broadcast_global(server_context_t *ctx, const char *message);
void send_room_state_to_spectator(room_t *room, int spectator_fd);

/* ============================================================
   FONCTIONS DU CLIENT MANAGER
   ============================================================ */

void submit_client_message(int fd, const char *buffer, int len);
void broadcast_to_all(const char *message);

#endif /* SERVER_H */