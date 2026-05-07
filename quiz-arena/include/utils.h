#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <unistd.h>
#include <sys/socket.h>
#include <errno.h>
#include "protocol.h"

/* ============================================================
   FONCTIONS DE PARSING
   ============================================================ */

/**
 * Parse une ligne de commande en format "CMD args..."
 * Retourne 0 si OK, -1 si erreur
 */
int parse_command(const char *raw, char *cmd, char *args, size_t args_size);

/* ============================================================
   FONCTIONS D'ENVOI RÉSEAU
   ============================================================ */

/**
 * Envoie un message sur une socket (garantit l'envoi complet)
 * Retourne 0 si OK, -1 si erreur
 */
int send_message(int sockfd, const char *message);

/* Note: broadcast_to_room and broadcast_to_room_except are server-only
   functions declared in server.h and implemented in server/broadcast.c */

/* ============================================================
   FONCTIONS DE FORMATAGE
   ============================================================ */

/**
 * Formate un message avec printf-style
 * Retourne le nombre de caractères écrits
 */
int format_message(char *buffer, size_t size, const char *cmd, const char *fmt, ...);

/* ============================================================
   FONCTIONS TEMPS
   ============================================================ */

/**
 * Retourne le timestamp actuel en microsecondes
 */
int64_t get_timestamp_us(void);

/**
 * Retourne le timestamp actuel en millisecondes
 */
int64_t get_timestamp_ms(void);

/* ============================================================
   FONCTIONS DE LOG
   ============================================================ */

/**
 * Log avec timestamp [HH:MM:SS]
 */
void log_message(const char *format, ...);

/**
 * Log d'erreur système
 */
void log_error(const char *context);

/* ============================================================
   FONCTIONS RÉSEAU AUXILIAIRES
   ============================================================ */

/**
 * Met une socket en mode non-bloquant
 */
int set_nonblocking(int fd);

/**
 * Envoie un message formaté avec préfixe de commande
 */
int send_cmd(int sockfd, const char *cmd, const char *fmt, ...);

#endif /* UTILS_H */