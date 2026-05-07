#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>
#include <pthread.h>
#include <stdint.h>
#include "protocol.h"

/* ============================================================
   FONCTIONS D'INITIALISATION
   ============================================================ */

int db_init(const char *path);
void db_close(void);

/* ============================================================
   GESTION DES JOUEURS
   ============================================================ */

int db_register_player(const char *pseudo);
int db_get_player_id(const char *pseudo);

/* ============================================================
   STATISTIQUES
   ============================================================ */

int db_update_player_stats(const char *pseudo, int score, int correct, int wrong,
                           int buzz, int streak, double avg_response_ms);
int db_increment_wins(const char *pseudo);

/* ============================================================
   ELO RATING
   ============================================================ */

int db_update_elo(const char *winner, const char *loser);
int db_update_elo_multi(room_t *room, const char *winner_pseudo);

/* ============================================================
   CLASSEMENTS
   ============================================================ */

int db_get_leaderboard(char *buffer, size_t size, int limit);
int db_get_player_stats(const char *pseudo, char *buffer, size_t size);
int db_get_daily_leaderboard(char *buffer, size_t size, int limit);

/* ============================================================
   HISTORIQUE DES PARTIES
   ============================================================ */

int db_record_game_start(const char *room_name, question_category_t category,
                         game_mode_t mode, int num_players, int num_questions);
int db_record_game_end(int game_id, const char *winner, int winner_score, int duration_seconds);
int db_record_player_game(int game_id, int player_id, int score, int correct,
                          int wrong, int buzz, int streak, double avg_time, int rank);

/* ============================================================
   LEADERBOARD JOURNALIER
   ============================================================ */

int db_update_daily_leaderboard(int player_id, int score);

#endif /* DATABASE_H */