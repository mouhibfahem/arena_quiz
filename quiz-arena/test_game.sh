#!/bin/bash
# Script de test pour Quiz Arena
# Tue les anciens processus, recompile, et lance serveur + 2 clients

set -e

echo "=== Arrêt des anciens processus ==="
pkill -f "bin/server" 2>/dev/null || true
pkill -f "bin/client" 2>/dev/null || true
sleep 1

echo "=== Recompilation complète ==="
cd "$(dirname "$0")"
make clean
make all

echo ""
echo "=== Compilation OK ==="
echo ""

echo "=== Démarrage du serveur ==="
./bin/server &
SERVER_PID=$!
sleep 2

# Supprimer les avertissements Mesa/EGL (pas de GPU = normal en VM)
export MESA_GLSL_CACHE_DISABLE=true
export LIBGL_ALWAYS_SOFTWARE=1
export GSK_RENDERER=cairo

echo ""
echo "=== Démarrage Client 1 ==="
./bin/client 2>/dev/null &
CLIENT1_PID=$!
sleep 1

echo "=== Démarrage Client 2 ==="
./bin/client 2>/dev/null &
CLIENT2_PID=$!

echo ""
echo "========================================="
echo "  Quiz Arena lancé !"
echo "  Serveur PID: $SERVER_PID"
echo "  Client 1 PID: $CLIENT1_PID"  
echo "  Client 2 PID: $CLIENT2_PID"
echo ""
echo "  Instructions importantes:"
echo "  1. Allez sur la PREMIÈRE fenêtre et entrez un pseudo (ex: Joueur1)"
echo "  2. Allez sur la DEUXIÈME fenêtre et entrez un pseudo DIFFÉRENT (ex: Joueur2)"
echo "  3. Cliquez sur Connexion sur les deux."
echo "  4. Sur UNE SEULE fenêtre, cliquez sur 'Créer une salle'."
echo "  5. Sur l'AUTRE fenêtre, sélectionnez la salle dans la liste et cliquez 'Rejoindre'."
echo "  6. Vous verrez un message de confirmation dans le chat."
echo "  7. Les deux joueurs cliquent sur le switch 'Prêt'."
echo "  8. La partie démarre !"
echo "========================================="
echo ""
echo "Appuyez sur Ctrl+C pour tout arrêter"
wait
