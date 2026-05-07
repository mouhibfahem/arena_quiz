#ifndef CLIENT_H
#define CLIENT_H

#include <gtk/gtk.h>
#include <glib.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include "protocol.h"

/* ============================================================
   CONSTANTES CLIENT
   ============================================================ */

#define WINDOW_WIDTH    1200
#define WINDOW_HEIGHT   800
#define REFRESH_RATE_MS 100

/* ============================================================
   STRUCTURE ÉTAT CLIENT
   ============================================================ */

typedef struct {
    /* GTK Application */
    GtkApplication *app;
    
    /* Fenêtre principale */
    GtkWidget *window;
    
    /* Stack de navigation (pages) */
    GtkWidget *stack;
    
    /* === PAGE LOGIN === */
    GtkWidget *login_page;
    GtkWidget *pseudo_entry;
    GtkWidget *server_entry;
    GtkWidget *port_entry;
    GtkWidget *connect_btn;
    GtkWidget *login_status;
    
    /* === PAGE LOBBY === */
    GtkWidget *lobby_page;
    GtkWidget *room_listbox;
    GtkWidget *player_listbox;
    GtkWidget *chat_textview_lobby;
    GtkWidget *chat_entry_lobby;
    GtkWidget *ready_switch;
    GtkWidget *create_room_btn;
    
    /* === PAGE JEU === */
    GtkWidget *game_page;
    GtkWidget *question_label;
    GtkWidget *question_category;
    GtkWidget *timer_progressbar;
    GtkWidget *timer_label;
    GtkWidget *buzz_button;
    GtkWidget *answer_entry;
    GtkWidget *answer_button;
    GtkWidget *score_label;
    GtkWidget *streak_label;
    GtkWidget *rank_listbox;
    GtkWidget *chat_textview_game;
    GtkWidget *chat_entry_game;
    GtkWidget *players_flowbox;
    GtkWidget *countdown_overlay;
    GtkWidget *countdown_label;
    
    /* Animations */
    GtkWidget *buzz_revealer;
    GtkWidget *correct_revealer;
    GtkWidget *wrong_revealer;
    
    /* === PAGE RÉSULTATS === */
    GtkWidget *results_page;
    GtkWidget *winner_label;
    GtkWidget *final_rank_listbox;
    
    /* === RÉSEAU === */
    int socket_fd;
    pthread_t network_thread;
    GMutex network_mutex;
    gboolean connected;
    
    /* État du jeu */
    char pseudo[MAX_PSEUDO];
    int current_score;
    int current_streak;
    gboolean buzz_enabled;
    gboolean can_answer;
    game_phase_t current_phase;
    GHashTable *player_scores;
    
    /* Son (libcanberra) */
    void *canberra_ctx;  /* ca_context* mais on évite la dépendance directe */
    
    /* CSS */
    GtkCssProvider *css_provider;
    
} client_state_t;

/* ============================================================
   VARIABLE GLOBALE CLIENT
   ============================================================ */

extern client_state_t g_client;

/* ============================================================
   FONCTIONS GUI
   ============================================================ */

/* Construction des pages */
void build_login_page(void);
void build_lobby_page(void);
void build_game_page(void);
void build_results_page(void);

/* Mise à jour GUI depuis le thread réseau */
gboolean update_question_gui(gpointer data);
gboolean update_timer_gui(gpointer data);
gboolean update_buzz_accepted_gui(gpointer data);
gboolean update_buzz_locked_gui(gpointer data);
gboolean update_answer_result_gui(gpointer data);
gboolean update_score_gui(gpointer data);
gboolean update_rank_gui(gpointer data);
gboolean update_chat_gui(gpointer data);
gboolean update_phase_gui(gpointer data);
gboolean update_countdown_gui(gpointer data);
gboolean update_game_end_gui(gpointer data);
gboolean show_disconnect_dialog(gpointer data);

/* Handlers boutons */
void on_connect_clicked(GtkButton *button, gpointer user_data);
void on_buzz_clicked(GtkButton *button, gpointer user_data);
void on_answer_clicked(GtkButton *button, gpointer user_data);
void on_ready_toggled(GtkSwitch *widget, gboolean state, gpointer user_data);
void on_send_chat_clicked(GtkButton *button, gpointer user_data);
void on_create_room_clicked(GtkButton *button, gpointer user_data);
void on_join_room_clicked(GtkButton *button, gpointer user_data);
void on_back_to_lobby_clicked(GtkButton *button, gpointer user_data);

/* Mise à jour des listes (game_widgets.c) */
void update_room_list(const char *args);
void update_player_list(const char *args);
void remove_player_from_list(const char *args);
void update_player_ready(const char *args);

/* ============================================================
   FONCTIONS RÉSEAU
   ============================================================ */

void *network_thread_func(void *arg);
gboolean process_network_message(gpointer data);
int connect_to_server(const char *server, int port, const char *pseudo);
void disconnect_from_server(void);

/* ============================================================
   FONCTIONS UTILITAIRES
   ============================================================ */

void play_sound(const char *sound_name);
void show_notification(const char *title, const char *message);
void clear_chat_buffer(GtkTextView *textview);
void append_chat_message(GtkTextView *textview, const char *sender, const char *message, const char *color);

#endif /* CLIENT_H */