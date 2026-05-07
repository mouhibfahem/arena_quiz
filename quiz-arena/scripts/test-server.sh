#!/bin/bash

# ==============================================================================
# Script de test du serveur Quiz Arena
# ==============================================================================

PORT=9999
SERVER="./bin/server"
TIMEOUT=5

echo "🧪 Test du serveur Quiz Arena"
echo "=============================="

# Vérifier que le serveur est compilé
if [ ! -f "$SERVER" ]; then
    echo "❌ Serveur non compilé. Lancer 'make server' d'abord."
    exit 1
fi

# Lancer le serveur en arrière-plan
echo "🚀 Démarrage du serveur sur le port $PORT..."
$SERVER -p $PORT &
SERVER_PID=$!

# Attendre que le serveur démarre
sleep 2

# Test 1: Connexion basique
echo ""
echo "Test 1: Connexion basique"
echo "REGISTER TestPlayer" | nc -q 1 localhost $PORT | grep -q "OK" && echo "✅ Connexion OK" || echo "❌ Échec connexion"

# Test 2: Liste des rooms
echo ""
echo "Test 2: Liste des rooms"
echo -e "REGISTER TestPlayer2\nLIST_ROOMS" | nc -q 1 localhost $PORT | grep -q "ROOM_LIST" && echo "✅ Liste rooms OK" || echo "❌ Échec liste rooms"

# Test 3: Création de room
echo ""
echo "Test 3: Création de room"
echo -e "REGISTER TestPlayer3\nCREATE_ROOM TestRoom General 8" | nc -q 1 localhost $PORT | grep -q "ROOM_CREATED" && echo "✅ Création room OK" || echo "❌ Échec création room"

# Arrêter le serveur
echo ""
echo "🛑 Arrêt du serveur..."
kill $SERVER_PID 2>/dev/null
wait $SERVER_PID 2>/dev/null

echo ""
echo "✅ Tests terminés"
chmod +x scripts/test-server.sh