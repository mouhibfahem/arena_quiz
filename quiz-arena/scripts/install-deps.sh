#!/bin/bash

# ==============================================================================
# Script d'installation des dépendances Quiz Arena - Ubuntu
# ==============================================================================

set -e

echo "╔══════════════════════════════════════════════════════════════╗"
echo "║         Installation Quiz Arena - Ubuntu                   ║"
echo "╚══════════════════════════════════════════════════════════════╝"
echo ""

# Couleurs
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Vérifier Ubuntu
if ! grep -q "Ubuntu" /etc/os-release 2>/dev/null; then
    echo -e "${YELLOW}⚠️  Avertissement: Ce script est optimisé pour Ubuntu${NC}"
fi

echo "📦 Mise à jour du système..."
sudo apt update
sudo apt upgrade -y

echo ""
echo "🔧 Installation des outils de compilation..."
sudo apt install -y build-essential gcc gdb valgrind make cmake git

echo ""
echo "🖥️  Installation de GTK4..."
sudo apt install -y libgtk-4-dev libgtk-4-1 libadwaita-1-dev libadwaita-1-0

echo ""
echo "🗄️  Installation de SQLite3..."
sudo apt install -y libsqlite3-dev sqlite3

echo ""
echo "🔊 Installation de libcanberra (son)..."
sudo apt install -y libcanberra-dev libcanberra0

echo ""
echo "🌐 Installation des outils réseau..."
sudo apt install -y netcat-openbsd nmap curl

echo ""
echo "📚 Installation des outils de documentation..."
sudo apt install -y doxygen graphviz

echo ""
echo "🧪 Installation des outils de test..."
sudo apt install -y apache2-utils

echo ""
echo "✅ Vérification des installations..."

# Vérifier GTK4
if pkg-config --exists gtk4; then
    GTK_VERSION=$(pkg-config --modversion gtk4)
    echo -e "${GREEN}✓ GTK4 installé: $GTK_VERSION${NC}"
else
    echo -e "${RED}✗ GTK4 non trouvé${NC}"
    exit 1
fi

# Vérifier SQLite3
if pkg-config --exists sqlite3; then
    SQLITE_VERSION=$(pkg-config --modversion sqlite3)
    echo -e "${GREEN}✓ SQLite3 installé: $SQLITE_VERSION${NC}"
else
    echo -e "${RED}✗ SQLite3 non trouvé${NC}"
    exit 1
fi

# Vérifier libcanberra
if pkg-config --exists libcanberra; then
    echo -e "${GREEN}✓ libcanberra installée${NC}"
else
    echo -e "${YELLOW}⚠️  libcanberra non trouvée (son désactivé)${NC}"
fi

echo ""
echo "╔══════════════════════════════════════════════════════════════╗"
echo "║              Installation terminée !                         ║"
echo "╠══════════════════════════════════════════════════════════════╣"
echo "║                                                              ║"
echo "║  Prochaines étapes:                                          ║"
echo "║  1. cd quiz-arena                                            ║"
echo "║  2. make all                                                 ║"
echo "║  3. ./bin/server -p 9000                                     ║"
echo "║  4. ./bin/client (dans un autre terminal)                    ║"
echo "║                                                              ║"
echo "╚══════════════════════════════════════════════════════════════╝"
chmod +x scripts/install-deps.sh