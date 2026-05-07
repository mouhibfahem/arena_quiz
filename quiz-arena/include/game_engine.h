#ifndef GAME_ENGINE_H
#define GAME_ENGINE_H

#include "protocol.h"

/* ============================================================
   FONCTIONS DU MOTEUR DE JEU
   ============================================================ */

/**
 * Démarre le thread de jeu pour une room
 * Retourne 0 si OK, -1 si erreur
 */
int game_start(room_t *room);

/**
 * Gère un buzz d'un joueur
 * Retourne 1 si le buzz est accepté, 0 sinon
 */
int game_handle_buzz(room_t *room, const char *pseudo);

/**
 * Enregistre la réponse d'un joueur
 * Retourne 0 si OK, -1 si erreur
 */
int game_handle_answer(room_t *room, const char *pseudo, const char *answer);

/**
 * Met à jour le classement et le diffuse à tous
 */
void update_ranking(room_t *room);

/**
 * Envoie le changement de phase à tous les joueurs
 */
void broadcast_phase_change(room_t *room, game_phase_t phase);

/**
 * Compte les joueurs dans une room (fonction utilitaire)
 */
int count_players(room_t *room);

/**
 * Compte les spectateurs dans une room (fonction utilitaire)
 */
int count_spectators(room_t *room);

#endif /* GAME_ENGINE_H */