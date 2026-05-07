# 🎮 Quiz Arena — Multijoueur Temps Réel

Projet de Programmation Systèmes et Réseaux — Groupe de 4

## 📋 Description
Quiz Arena est un jeu de quiz multijoueur en temps réel inspiré de Sporcle Party.  
Les joueurs s'affrontent sur des questions dans différentes catégories, avec un système de buzz et de scoring avancé.

## 🏗️ Architecture
- **Serveur** : C, epoll, thread pool, SQLite
- **Client** : C, GTK4, sockets TCP
- **Protocole** : Texte structuré sur TCP

## 👥 Équipe
| Membre | Rôle |
|--------|------|
| Personne 1 | Serveur Core + Réseau |
| Personne 2 | Moteur de Jeu + Timer |
| Personne 3 | Client GTK4 + UI |
| Personne 4 | Chat + Base de données |

## 🚀 Compilation

### Dépendances (Ubuntu)
```bash
sudo apt update
sudo apt install -y build-essential libgtk-4-dev libsqlite3-dev