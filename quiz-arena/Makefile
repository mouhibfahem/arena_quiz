# ==============================================================================
# Quiz Arena - Makefile Professionnel
# Système et Réseau - Projet complet
# ==============================================================================

# Compilateur
CC              := gcc
CC_VERSION      := $(shell $(CC) --version | head -1)

# Options de compilation
CFLAGS          := -Wall -Wextra -Werror -O2 -std=c11 -D_GNU_SOURCE
CFLAGS          += -Wshadow -Wstrict-overflow -fno-strict-aliasing
CFLAGS          += -pthread

# Mode debug
DEBUG           ?= 0
ifeq ($(DEBUG),1)
    CFLAGS      += -g3 -O0 -DDEBUG -fsanitize=address,undefined
    LDFLAGS     += -fsanitize=address,undefined
else
    CFLAGS      += -DNDEBUG
endif

# Répertoires
SRC_DIR         := src
INC_DIR         := include
BUILD_DIR       := build
BIN_DIR         := bin

# GTK4
GTK_CFLAGS      := $(shell pkg-config --cflags gtk4 2>/dev/null || echo "")
GTK_LIBS        := $(shell pkg-config --libs gtk4 2>/dev/null || echo "")

# SQLite3
SQLITE_CFLAGS   := $(shell pkg-config --cflags sqlite3 2>/dev/null || echo "")
SQLITE_LIBS     := $(shell pkg-config --libs sqlite3 2>/dev/null || echo "-lsqlite3")

# Canberra (son)
CANBERRA_CFLAGS := $(shell pkg-config --cflags libcanberra 2>/dev/null || echo "")
CANBERRA_LIBS   := $(shell pkg-config --libs libcanberra 2>/dev/null || echo "-lcanberra")

# Includes
INCLUDES        := -I$(INC_DIR)

# ==============================================================================
# SOURCES
# ==============================================================================

# Sources communes
COMMON_SRC      := $(SRC_DIR)/common/protocol.c \
                   $(SRC_DIR)/common/utils.c

# Sources serveur
SERVER_SRC      := $(SRC_DIR)/server/main_server.c \
                   $(SRC_DIR)/server/server_core.c \
                   $(SRC_DIR)/server/client_manager.c \
                   $(SRC_DIR)/server/room_manager.c \
                   $(SRC_DIR)/server/game_engine.c \
                   $(SRC_DIR)/server/broadcast.c \
                   $(SRC_DIR)/server/chat_system.c \
                   $(SRC_DIR)/server/database.c \
                   $(SRC_DIR)/server/thread_pool.c \
                   $(COMMON_SRC)

# Sources client
CLIENT_SRC      := $(SRC_DIR)/client/main_client.c \
                   $(SRC_DIR)/client/gui.c \
                   $(SRC_DIR)/client/network_thread.c \
                   $(SRC_DIR)/client/game_widgets.c \
                   $(SRC_DIR)/client/animations.c \
                   $(SRC_DIR)/client/sound_manager.c \
                   $(COMMON_SRC)

# Objets
SERVER_OBJ      := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SERVER_SRC))
CLIENT_OBJ      := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(CLIENT_SRC))

# ==============================================================================
# CIBLES PRINCIPALES
# ==============================================================================

.PHONY: all clean dirs server client run-server run-client test help

all: dirs server client

help:
	@echo "Quiz Arena - Makefile"
	@echo ""
	@echo "Cibles disponibles:"
	@echo "  make all          - Compile serveur + client"
	@echo "  make server       - Compile le serveur"
	@echo "  make client       - Compile le client GTK4"
	@echo "  make run-server   - Compile et lance le serveur"
	@echo "  make run-client   - Compile et lance le client"
	@echo "  make test         - Lance les tests basiques"
	@echo "  make clean        - Nettoie les fichiers compilés"
	@echo "  make debug        - Compile en mode debug"
	@echo ""

dirs:
	@mkdir -p $(BUILD_DIR)/server $(BUILD_DIR)/client $(BUILD_DIR)/common $(BIN_DIR)

# ==============================================================================
# COMPILATION SERVEUR
# ==============================================================================

server: $(SERVER_OBJ)
	@echo "🔗 Linkage du serveur..."
	$(CC) $(CFLAGS) -o $(BIN_DIR)/server $^ $(SQLITE_LIBS)
	@echo "✅ Serveur compilé: $(BIN_DIR)/server"

$(BUILD_DIR)/server/%.o: $(SRC_DIR)/server/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(SQLITE_CFLAGS) $(INCLUDES) -c $< -o $@

# ==============================================================================
# COMPILATION CLIENT
# ==============================================================================

client: $(CLIENT_OBJ)
	@echo "🔗 Linkage du client..."
	$(CC) $(CFLAGS) $(GTK_CFLAGS) $(CANBERRA_CFLAGS) -o $(BIN_DIR)/client $^ $(GTK_LIBS) $(SQLITE_LIBS) $(CANBERRA_LIBS)
	@echo "✅ Client compilé: $(BIN_DIR)/client"

$(BUILD_DIR)/client/%.o: $(SRC_DIR)/client/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(GTK_CFLAGS) $(CANBERRA_CFLAGS) $(INCLUDES) -c $< -o $@

# ==============================================================================
# COMPILATION COMMON
# ==============================================================================

$(BUILD_DIR)/common/%.o: $(SRC_DIR)/common/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# ==============================================================================
# UTILITAIRES
# ==============================================================================

run-server: server
	./$(BIN_DIR)/server -p 9000

run-client: client
	./$(BIN_DIR)/client

debug: DEBUG=1
debug: clean all

valgrind-server: DEBUG=1
valgrind-server: clean server
	valgrind --leak-check=full --track-origins=yes ./$(BIN_DIR)/server -p 9000

test: server
	@echo "🧪 Tests basiques..."
	./$(BIN_DIR)/server -p 9999 &
	@sleep 1
	@echo "QUIT" | nc localhost 9999 || true
	@pkill -f "./$(BIN_DIR)/server -p 9999" || true
	@echo "✅ Tests terminés"

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)
	@echo "🧹 Nettoyage terminé"