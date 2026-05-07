#include "utils.h"
#include <time.h>
#include <fcntl.h>
#include <sys/time.h>

/* ============================================================
   PARSING
   ============================================================ */

int parse_command(const char *raw, char *cmd, char *args, size_t args_size) {
    if (!raw || !cmd || !args || args_size == 0) {
        return -1;
    }
    
    cmd[0] = '\0';
    args[0] = '\0';
    
    /* Copie locale pour ne pas modifier l'original */
    char buffer[MAX_MESSAGE];
    strncpy(buffer, raw, MAX_MESSAGE - 1);
    buffer[MAX_MESSAGE - 1] = '\0';
    
    /* Supprimer le \n ou \r\n final */
    size_t len = strlen(buffer);
    while (len > 0 && (buffer[len - 1] == '\n' || buffer[len - 1] == '\r')) {
        buffer[len - 1] = '\0';
        len--;
    }
    
    /* Ignorer les lignes vides */
    if (len == 0) {
        return -1;
    }
    
    /* Initialiser args à vide */
    args[0] = '\0';
    
    /* Trouver le premier espace */
    char *space = strchr(buffer, ' ');
    
    if (space) {
        /* Il y a une commande et des arguments */
        size_t cmd_len = space - buffer;
        if (cmd_len >= 32) cmd_len = 31;
        
        memcpy(cmd, buffer, cmd_len);
        cmd[cmd_len] = '\0';
        
        /* Copier les args (skip l'espace) */
        strncpy(args, space + 1, args_size - 1);
        args[args_size - 1] = '\0';
    } else {
        /* Pas d'arguments, juste une commande */
        strncpy(cmd, buffer, 31);
        cmd[31] = '\0';
        args[0] = '\0';
    }
    
    return 0;
}

/* ============================================================
   ENVOI RÉSEAU
   ============================================================ */

int send_message(int sockfd, const char *message) {
    if (sockfd < 0 || !message) {
        return -1;
    }
    
    size_t total = strlen(message);
    if (total == 0) {
        return 0;
    }
    
    /* S'assurer que le message se termine par \n */
    char buffer[MAX_MESSAGE];
    if (message[total - 1] != '\n') {
        snprintf(buffer, sizeof(buffer), "%s\n", message);
        total = strlen(buffer);
    } else {
        strncpy(buffer, message, sizeof(buffer) - 1);
        buffer[sizeof(buffer) - 1] = '\0';
    }
    
    size_t sent = 0;
    while (sent < total) {
        ssize_t n = send(sockfd, buffer + sent, total - sent, MSG_NOSIGNAL);
        if (n < 0) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                continue;
            }
            return -1;
        }
        if (n == 0) {
            return -1; /* Connexion fermée */
        }
        sent += n;
    }
    
    return 0;
}

/* broadcast_to_room and broadcast_to_room_except are implemented in
   server/broadcast.c (server-side only). Declarations are in utils.h. */

/* ============================================================
   FORMATAGE
   ============================================================ */

int format_message(char *buffer, size_t size, const char *cmd, const char *fmt, ...) {
    if (!buffer || size == 0 || !cmd) {
        return -1;
    }
    
    va_list args;
    va_start(args, fmt);
    
    int written = snprintf(buffer, size, "%s ", cmd);
    
    if (fmt && strlen(fmt) > 0) {
        written += vsnprintf(buffer + written, size - written, fmt, args);
    }
    
    /* Ajouter \n si pas présent */
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] != '\n' && len < size - 1) {
        buffer[len] = '\n';
        buffer[len + 1] = '\0';
        written++;
    }
    
    va_end(args);
    return written;
}

/* ============================================================
   FONCTIONS TEMPS
   ============================================================ */

int64_t get_timestamp_us(void) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (int64_t)tv.tv_sec * 1000000LL + tv.tv_usec;
}

int64_t get_timestamp_ms(void) {
    return get_timestamp_us() / 1000;
}

/* ============================================================
   LOGS
   ============================================================ */

void log_message(const char *format, ...) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    
    char time_str[16];
    strftime(time_str, sizeof(time_str), "%H:%M:%S", tm_info);
    
    printf("[%s] ", time_str);
    
    va_list args;
    va_start(args, format);
    vprintf(format, args);
    va_end(args);
    
    printf("\n");
    fflush(stdout);
}

void log_error(const char *context) {
    log_message("[ERREUR] %s: %s", context, strerror(errno));
}

/* ============================================================
   RÉSEAU AUXILIAIRE
   ============================================================ */

int set_nonblocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags < 0) {
        return -1;
    }
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

int send_cmd(int sockfd, const char *cmd, const char *fmt, ...) {
    char buffer[MAX_MESSAGE];
    
    va_list args;
    va_start(args, fmt);
    
    int written = snprintf(buffer, sizeof(buffer), "%s ", cmd);
    
    if (fmt && strlen(fmt) > 0) {
        written += vsnprintf(buffer + written, sizeof(buffer) - written, fmt, args);
    }
    
    /* Ajouter \n si pas présent */
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] != '\n' && len < sizeof(buffer) - 1) {
        buffer[len] = '\n';
        buffer[len + 1] = '\0';
    }
    
    va_end(args);
    
    return send_message(sockfd, buffer);
}