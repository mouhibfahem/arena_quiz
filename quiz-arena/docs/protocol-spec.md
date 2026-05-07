# Spécification du Protocole Quiz Arena

## Format général

Tous les messages sont en **texte ASCII** terminés par `\n` (LF).

Format : `COMMANDE [arguments...]\n`

Longueur maximale : 2048 octets par message.

## Commandes Client → Serveur

| Commande | Arguments | Description |
|----------|-----------|-------------|
| `REGISTER` | `&lt;pseudo&gt;` | Enregistrement initial |
| `LIST_ROOMS` | - | Demander la liste des rooms |
| `CREATE_ROOM` | `&lt;nom&gt; &lt;catégorie&gt; &lt;max_joueurs&gt;` | Créer une nouvelle room |
| `JOIN_ROOM` | `&lt;id&gt;` | Rejoindre une room existante |
| `SPECTATE_ROOM` | `&lt;id&gt;` | Rejoindre en spectateur |
| `READY` | - | Marquer comme prêt |
| `UNREADY` | - | Annuler le prêt |
| `BUZZ` | - | Buzz pour répondre (phase question) |
| `ANSWER` | `&lt;texte&gt;` | Soumettre une réponse |
| `CHAT` | `&lt;message&gt;` | Message dans le chat |
| `WHISPER` | `&lt;pseudo&gt; &lt;message&gt;` | Message privé |
| `GET_STATS` | `[pseudo]` | Obtenir les statistiques |
| `GET_LEADERBOARD` | - | Obtenir le classement |
| `PONG` | - | Réponse au ping keep-alive |
| `QUIT` | - | Déconnexion propre |

## Commandes Serveur → Client

| Commande | Arguments | Description |
|----------|-----------|-------------|
| `OK` | `&lt;message&gt;` | Confirmation |
| `ERROR` | `&lt;message&gt;` | Erreur |
| `WELCOME` | `&lt;version&gt;` | Message de bienvenue |
| `ROOM_LIST` | `&lt;id:nom:cat:nb/max:phase:spec;...&gt;` | Liste des rooms |
| `ROOM_CREATED` | `&lt;id&gt;` | Room créée avec succès |
| `ROOM_JOINED` | - | Rejoint la room |
| `PLAYER_JOIN` | `&lt;pseudo&gt; &lt;score&gt;` | Nouveau joueur |
| `PLAYER_LEFT` | `&lt;pseudo&gt;` | Joueur parti |
| `PLAYER_READY` | `&lt;pseudo&gt; &lt;0|1&gt;` | Changement statut ready |
| `COUNTDOWN` | `&lt;secondes&gt;` | Compte à rebours |
| `QUESTION` | `&lt;id&gt; &lt;catégorie&gt; &lt;texte&gt;` | Nouvelle question |
| `TIMER` | `&lt;restant&gt; &lt;total&gt;` | Mise à jour timer |
| `TIMER_URGENT` | `&lt;secondes&gt;` | Timer &lt; 5 secondes |
| `BUZZ_ACCEPTED` | `&lt;temps&gt;` | Buzz accepté (temps pour répondre) |
| `BUZZ_LOCKED` | `&lt;pseudo&gt;` | Quelqu'un d'autre a buzzé |
| `ANSWER_RESULT` | `&lt;CORRECT\|WRONG\|TIMEOUT&gt; &lt;pts&gt; &lt;réponse&gt;` | Résultat |
| `SCORE_UPDATE` | `&lt;pseudo&gt; &lt;score&gt;` | Mise à jour score |
| `RANK_UPDATE` | `&lt;pseudo:score,...&gt;` | Classement complet |
| `PHASE_CHANGE` | `&lt;phase&gt;` | Changement de phase |
| `CHAT` | `&lt;pseudo&gt; &lt;time&gt; &lt;message&gt;` | Message de chat |
| `WHISPER` | `&lt;expéditeur&gt; &lt;message&gt;` | Message privé |
| `GAME_START` | - | Début de partie |
| `GAME_END` | `&lt;gagnant&gt; &lt;score&gt;` | Fin de partie |
| `STATS` | `&lt;JSON&gt;` | Statistiques du joueur |
| `LEADERBOARD` | `&lt;rank:pseudo:elo:score:wins:rate;...&gt;` | Classement |
| `PING` | - | Keep-alive |
| `KICK` | `&lt;raison&gt;` | Expulsion du serveur |

## Phases de jeu

1. **LOBBY** : Attente des joueurs
2. **COUNTDOWN** : Compte à rebours avant départ
3. **QUESTION** : Affichage question, buzz ouvert
4. **BUZZ** : Quelqu'un a buzzé (transition)
5. **ANSWER** : Attente réponse du gagnant du buzz
6. **RESULTS** : Affichage résultats
7. **INTERMISSION** : Pause entre questions
8. **END** : Fin de partie, retour lobby

## Exemple de flux
Client → Serveur: REGISTER Alice
Serveur → Client: OK Welcome Alice
Serveur → Client: ROOM_LIST 1:Fun:General:2/8:Lobby:0
Client → Serveur: JOIN_ROOM 1
Serveur → Client: ROOM_JOINED
Serveur → Tous: PLAYER_JOIN Alice 0
Client → Serveur: READY
Serveur → Tous: PLAYER_READY Alice 1
[Tous prêts → démarrage]
Serveur → Tous: PHASE_CHANGE COUNTDOWN
Serveur → Tous: COUNTDOWN 5
...
Serveur → Tous: COUNTDOWN 1
Serveur → Tous: COUNTDOWN 0
Serveur → Tous: PHASE_CHANGE QUESTION
Serveur → Tous: QUESTION 1 General Quelle est la capitale de la France ?
Serveur → Tous: TIMER 30 30
[Alice buzz en premier]
Client Alice → Serveur: BUZZ
Serveur → Alice: BUZZ_ACCEPTED 10
Serveur → Autres: BUZZ_LOCKED Alice
[Alice répond]
Client Alice → Serveur: ANSWER Paris
Serveur → Alice: ANSWER_RESULT CORRECT 150 Paris
Serveur → Autres: ANSWER_RESULT OTHER CORRECT Alice 150
Serveur → Tous: SCORE_UPDATE Alice 150
Serveur → Tous: RANK_UPDATE Alice:150,Bob:0
[Fin question]
Serveur → Tous: PHASE_CHANGE RESULTS
...
Serveur → Tous: PHASE_CHANGE QUESTION
[Question suivante]

## Codes d'erreur courants

| Message | Cause |
|---------|-------|
| `ERROR Invalid pseudo` | Pseudo vide ou trop long |
| `ERROR Pseudo already taken` | Pseudo déjà utilisé |
| `ERROR Not registered` | Action avant REGISTER |
| `ERROR Not in a room` | Action hors room |
| `ERROR Cannot create room` | Limite rooms atteinte |
| `ERROR Cannot join room` | Room pleine ou inexistante |
| `ERROR Buzz rejected` | Mauvaise phase ou déjà buzzé |
| `ERROR Cannot record answer` | Mauvaise phase ou pas le bon joueur |
| `ERROR Unknown command` | Commande non reconnue |