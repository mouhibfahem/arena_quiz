#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stdint.h>
#include <pthread.h>
#include <sys/time.h>
#include <time.h>
#include <inttypes.h>

/* ============================================================
   CONSTANTES RÉSEAU
   ============================================================ */

#define PORT_DEFAULT        9000
#define PORT_MAX            65535
#define MAX_PSEUDO          32
#define MAX_QUESTION        512
#define MAX_REPONSE         256
#define MAX_MESSAGE         2048
#define MAX_CHAT_MSG        512
#define MAX_JOUEURS_ROOM    20
#define MAX_ROOMS           100
#define MAX_SPECTATORS      50
#define TEMPS_QUESTION      30
#define TEMPS_BUZZ          10
#define TEMPS_COUNTDOWN     5
#define TEMPS_RESULTATS     5
#define BACKLOG_EPOLL       10000

/* ============================================================
   COMMANDES CLIENT → SERVEUR
   ============================================================ */

#define CMD_REGISTER        "REGISTER"
#define CMD_LIST_ROOMS      "LIST_ROOMS"
#define CMD_CREATE_ROOM     "CREATE_ROOM"
#define CMD_JOIN_ROOM       "JOIN_ROOM"
#define CMD_SPECTATE_ROOM   "SPECTATE_ROOM"
#define CMD_READY           "READY"
#define CMD_UNREADY         "UNREADY"
#define CMD_BUZZ            "BUZZ"
#define CMD_ANSWER          "ANSWER"
#define CMD_CHAT            "CHAT"
#define CMD_WHISPER         "WHISPER"
#define CMD_QUIT            "QUIT"
#define CMD_GET_STATS       "GET_STATS"
#define CMD_GET_LEADERBOARD "GET_LEADERBOARD"
#define CMD_PONG            "PONG"

/* ============================================================
   COMMANDES SERVEUR → CLIENT
   ============================================================ */

#define SRV_OK              "OK"
#define SRV_ERROR           "ERROR"
#define SRV_WELCOME         "WELCOME"
#define SRV_ROOM_LIST       "ROOM_LIST"
#define SRV_ROOM_CREATED    "ROOM_CREATED"
#define SRV_ROOM_JOINED     "ROOM_JOINED"
#define SRV_PLAYER_JOIN     "PLAYER_JOIN"
#define SRV_PLAYER_LEFT     "PLAYER_LEFT"
#define SRV_PLAYER_READY    "PLAYER_READY"
#define SRV_COUNTDOWN       "COUNTDOWN"
#define SRV_QUESTION        "QUESTION"
#define SRV_TIMER           "TIMER"
#define SRV_TIMER_URGENT    "TIMER_URGENT"
#define SRV_BUZZ_ACCEPTED   "BUZZ_ACCEPTED"
#define SRV_BUZZ_LOCKED     "BUZZ_LOCKED"
#define SRV_ANSWER_RESULT   "ANSWER_RESULT"
#define SRV_SCORE_UPDATE    "SCORE_UPDATE"
#define SRV_RANK_UPDATE     "RANK_UPDATE"
#define SRV_PHASE_CHANGE    "PHASE_CHANGE"
#define SRV_CHAT            "CHAT"
#define SRV_WHISPER         "WHISPER"
#define SRV_GAME_START      "GAME_START"
#define SRV_GAME_END        "GAME_END"
#define SRV_STATS           "STATS"
#define SRV_LEADERBOARD     "LEADERBOARD"
#define SRV_SPECTATOR_DATA  "SPECTATOR_DATA"
#define SRV_PING            "PING"
#define SRV_KICK            "KICK"

/* ============================================================
   ÉNUMÉRATIONS
   ============================================================ */

typedef enum {
    PHASE_LOBBY,
    PHASE_COUNTDOWN,
    PHASE_QUESTION,
    PHASE_BUZZ,
    PHASE_ANSWER,
    PHASE_RESULTS,
    PHASE_INTERMISSION,
    PHASE_END
} game_phase_t;

typedef enum {
    ROLE_PLAYER,
    ROLE_SPECTATOR,
    ROLE_ADMIN
} player_role_t;

typedef enum {
    CAT_GENERAL,
    CAT_SCIENCE,
    CAT_HISTORY,
    CAT_GEOGRAPHY,
    CAT_MOVIES,
    CAT_MUSIC,
    CAT_SPORTS,
    CAT_TECH,
    CAT_MIXED,
    CAT_COUNT
} question_category_t;

typedef enum {
    MODE_CLASSIC,
    MODE_SPEED,
    MODE_SURVIVAL,
    MODE_TEAM,
    MODE_BLITZ,
    MODE_KNOCKOUT,
    MODE_COUNT
} game_mode_t;

/* ============================================================
   STRUCTURES DE DONNÉES
   ============================================================ */

/* --- Question --- */
typedef struct {
    int id;
    char text[MAX_QUESTION];
    char expected_answer[MAX_REPONSE];
    question_category_t category;
    int difficulty;
    int base_points;
    char explanation[512];
} question_t;

/* --- Joueur (noeud de liste chaînée) --- */
typedef struct player_node {
    int socket_fd;
    char pseudo[MAX_PSEUDO];
    int score;
    int streak;
    int total_correct;
    int total_wrong;
    int buzz_count;
    int64_t total_response_time_us;
    player_role_t role;
    int is_ready;
    int is_connected;
    int has_answered;
    int has_buzzed;
    char answer[MAX_REPONSE];
    int64_t last_ping;
    
    struct player_node *next;
    struct player_node *prev;
} player_node_t;

/* --- Message de chat --- */
typedef struct chat_message {
    char sender[MAX_PSEUDO];
    char content[MAX_CHAT_MSG];
    time_t timestamp;
    struct chat_message *next;
} chat_message_t;

/* --- File de chat --- */
typedef struct {
    chat_message_t *head;
    chat_message_t *tail;
    int count;
    pthread_mutex_t mutex;
    pthread_cond_t new_message_cond;
} chat_queue_t;

/* --- Room (partie) --- */
typedef struct room {
    int id;
    char name[64];
    question_category_t category;
    game_mode_t mode;
    int max_players;
    int max_spectators;
    game_phase_t phase;
    int current_question;
    int total_questions;
    int countdown_value;
    int timer_value;
    int timer_total;
    int timer_running;
    
    /* Buzz system */
    int buzz_locked;
    char buzz_winner[MAX_PSEUDO];
    int64_t buzz_timestamp_us;
    
    /* Scoring */
    int streak_bonus;
    int combo_multiplier;
    
    /* Synchronisation */
    pthread_mutex_t room_mutex;
    pthread_cond_t phase_cond;
    pthread_cond_t buzz_cond;
    pthread_cond_t all_ready_cond;
    pthread_barrier_t start_barrier;
    
    /* Threads */
    pthread_t game_thread;
    pthread_t timer_thread;
    pthread_t chat_thread;
    int threads_running;
    int game_thread_active;
    
    /* Données dynamiques */
    player_node_t *players;
    player_node_t *spectators;
    question_t *questions;
    chat_queue_t chat;
    
    struct room *next;
    struct room *prev;
} room_t;

/* --- Forward declaration du thread pool --- */
struct thread_pool;

/* --- Contexte serveur --- */
typedef struct {
    int epoll_fd;
    int server_fd;
    int running;
    room_t *rooms;
    int room_count;
    pthread_rwlock_t rooms_rwlock;
    uint64_t total_connections;
    uint64_t active_connections;
    uint64_t total_rooms_created;
    uint64_t total_games_played;
    pthread_mutex_t stats_mutex;
    struct thread_pool *task_queue;  /* Thread pool */
} server_context_t;

/* ============================================================
   FONCTIONS DU PROTOCOLE (implémentées dans protocol.c)
   ============================================================ */

/* Conversions enum ↔ string */
const char* category_to_string(question_category_t cat);
const char* mode_to_string(game_mode_t mode);
const char* phase_to_string(game_phase_t phase);
question_category_t string_to_category(const char *str);
game_mode_t string_to_mode(const char *str);

#endif /* PROTOCOL_H */