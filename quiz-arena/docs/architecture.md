# Architecture de Quiz Arena

## Vue d'ensemble

Quiz Arena est un jeu de quiz multijoueur temps réel avec :
- **Serveur** : C, epoll, thread pool, SQLite
- **Client** : C, GTK4, sockets TCP
- **Protocole** : Texte structuré sur TCP

## Architecture Serveur
┌─────────────────────────────────────────┐
│           Thread Principal              │
│         (Accept epoll)                  │
└─────────────┬───────────────────────────┘
│
┌─────────────▼───────────────────────────┐
│           Thread Pool                   │
│    ┌─────┐ ┌─────┐ ┌─────┐ ┌─────┐     │
│    │ W1  │ │ W2  │ │ W3  │ │ W4  │ ... │
│    └──┬──┘ └──┬──┘ └──┬──┘ └──┬──┘     │
│       └───────┴───────┴───────┘         │
│              Task Queue                   │
│         (Producteur/Consommateur)       │
│              mutex + cond                 │
└─────────────────────────────────────────┘
│
┌─────────────▼───────────────────────────┐
│           Rooms (Parties)               │
│  ┌─────────┐ ┌─────────┐ ┌─────────┐   │
│  │ Room 1  │ │ Room 2  │ │ Room 3  │   │
│  │ Thread  │ │ Thread  │ │ Thread  │   │
│  │ Jeu     │ │ Jeu     │ │ Jeu     │   │
│  │ Timer   │ │ Timer   │ │ Timer   │   │
│  │ Chat    │ │ Chat    │ │ Chat    │   │
│  └─────────┘ └─────────┘ └─────────┘   │
│         Synchronisation par room        │
│         (mutex, cond, barrier)          │
└─────────────────────────────────────────┘
│
┌─────────────▼───────────────────────────┐
│           Base de données               │
│              SQLite3                    │
│    (WAL mode pour concurrence)          │
└─────────────────────────────────────────┘

## Threads du Serveur

| Thread | Rôle | Nombre |
|--------|------|--------|
| Principal | Accept epoll | 1 |
| Workers | Traitement requêtes | 8 (configurable) |
| Jeu par room | Logique de jeu | 1 par room active |
| Timer par room | Compte à rebours | 1 par room active |
| Chat par room | Diffusion messages | 1 par room active |

## Synchronisation

| Mécanisme | Utilisation |
|-----------|-------------|
| **Mutex** | Protection des rooms, scores, file de tâches |
| **Condition Variables** | Attente de phases, buzz, messages chat |
| **RWLock** | Liste des rooms (lecture multiple) |
| **Barrier** | Synchronisation départ partie |
| **Sémaphore implicite** | Limitation joueurs par room |

## Protocole Réseau

Format : `COMMANDE arguments\n`

### Client → Serveur
- `REGISTER <pseudo>` : Enregistrement
- `CREATE_ROOM <nom> <catégorie> <max>` : Créer une room
- `JOIN_ROOM <id>` : Rejoindre une room
- `READY` / `UNREADY` : Statut prêt
- `BUZZ` : Buzz pour répondre
- `ANSWER <texte>` : Soumettre une réponse
- `CHAT <message>` : Envoyer un message
- `QUIT` : Déconnexion

### Serveur → Client
- `QUESTION <id> <cat> <texte>` : Nouvelle question
- `TIMER <reste> <total>` : Mise à jour timer
- `BUZZ_ACCEPTED <temps>` : Buzz gagnant
- `BUZZ_LOCKED <pseudo>` : Buzz perdu
- `ANSWER_RESULT <CORRECT|WRONG> <pts> <réponse>` : Résultat
- `SCORE_UPDATE <pseudo> <score>` : Mise à jour score
- `RANK_UPDATE <pseudo:score,...>` : Classement
- `PHASE_CHANGE <phase>` : Changement de phase
- `GAME_END <gagnant> <score>` : Fin de partie

## Base de Données

### Tables principales
- **players** : Stats globales des joueurs (ELO, scores, etc.)
- **games** : Historique des parties
- **game_players** : Résultats détaillés par joueur et partie
- **leaderboard_daily** : Classement quotidien

### Indices
- `idx_players_pseudo` : Recherche rapide par pseudo
- `idx_players_elo` : Classement ELO
- `idx_games_start` : Historique chronologique