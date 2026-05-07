# Référence API - Quiz Arena

## Fonctions Serveur

### Initialisation

```c
int server_init(server_context_t *ctx, int port);
Initialise le contexte serveur, crée la socket epoll, le thread pool et la base de données.
Paramètres:
ctx : Contexte serveur à initialiser
port : Port d'écoute
Retour: 0 si OK, -1 si erreur
int server_start(server_context_t *ctx);
Démarre la boucle principale epoll (bloquant).
void server_shutdown(server_context_t *ctx);
Arrête proprement le serveur (signale l'arrêt aux threads).
void server_destroy(server_context_t *ctx);
Libère toutes les ressources du serveur.
Gestion des Rooms
int room_create(const char *name, question_category_t category, 
                int max_players, game_mode_t mode);
Crée une nouvelle room.
Retour: ID de la room, ou -1 si erreur
int room_join(int room_id, int client_fd, const char *pseudo, player_role_t role);
Fait rejoindre une room à un joueur.
Retour: 0 si OK, -1 si erreur
int room_leave(int room_id, int client_fd);
Fait quitter une room à un joueur.
int room_start_game(int room_id);
Démarre une partie dans une room.
Moteur de Jeu
int game_start(room_t *room);
Démarre le thread de jeu pour une room.
int game_handle_buzz(room_t *room, const char *pseudo);
Gère un buzz d'un joueur.
Retour: 1 si buzz accepté, 0 sinon
int game_handle_answer(room_t *room, const char *pseudo, const char *answer);
Enregistre la réponse d'un joueur.
Base de Données
int db_init(const char *path);
Initialise la base de données SQLite.
int db_register_player(const char *pseudo);
Enregistre un nouveau joueur.
Retour: ID du joueur
int db_update_player_stats(const char *pseudo, int score, int correct, int wrong,
                           int buzz, int streak, double avg_response_ms);
Met à jour les statistiques d'un joueur.
int db_get_leaderboard(char *buffer, size_t size, int limit);
Récupère le classement global.
Fonctions Client
Réseau
int connect_to_server(const char *server, int port, const char *pseudo);
Connecte au serveur et envoie REGISTER.
void disconnect_from_server(void);
Déconnecte proprement du serveur.
void *network_thread_func(void *arg);
Thread de réception des messages du serveur.
GUI
void build_login_page(void);
void build_lobby_page(void);
void build_game_page(void);
void build_results_page(void);
Construisent les pages de l'interface.
gboolean process_network_message(gpointer data);
Traite un message reçu du serveur (appelée via g_idle_add).
Structures de Données
room_t
typedef struct room {
    int id;
    char name[64];
    game_phase_t phase;
    int current_question;
    int total_questions;
    
    /* Buzz */
    int buzz_locked;
    char buzz_winner[MAX_PSEUDO];
    
    /* Synchronisation */
    pthread_mutex_t room_mutex;
    pthread_cond_t phase_cond;
    pthread_cond_t buzz_cond;
    
    /* Threads */
    pthread_t game_thread;
    pthread_t timer_thread;
    pthread_t chat_thread;
    
    /* Données */
    player_node_t *players;
    player_node_t *spectators;
    question_t *questions;
} room_t;
player_node_t
typedef struct player_node {
    int socket_fd;
    char pseudo[MAX_PSEUDO];
    int score;
    int streak;
    int is_ready;
    int has_answered;
    int has_buzzed;
    char answer[MAX_REPONSE];
    player_role_t role;
    struct player_node *next;
    struct player_node *prev;
} player_node_t;

---

### ✅ Vérifie que :
1. `docs/architecture.md` est bien rempli
2. `docs/protocol-spec.md` est bien rempli
3. `docs/api-reference.md` est bien rempli
4. `scripts/install-deps.sh` est créé et exécutable
5. `scripts/test-server.sh` est créé et exécutable

**Dis-moi "ok, étape suivante"** et on passe à la **compilation finale et aux tests** ! On va vérifier que tout compile correctement et créer un script de lancement.