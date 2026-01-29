# ======================
# Compilateur & options
# ======================
CC      = gcc
CFLAGS  = -Wall -Wextra -g
INCLUDES = \
	-Icommun/include \
	-Iclient/include \
	-Iserver/include

# ======================
# Dossiers
# ======================
CLIENT_SRC  = client/src
SERVER_SRC  = server/src
COMMUN_SRC  = commun/src
OBJ_DIR     = obj
BIN_DIR     = bin

# ======================
# Fichiers source
# ======================
CLIENT_SRCS = $(CLIENT_SRC)/main.c \
              $(CLIENT_SRC)/tftp_client.c

SERVER_SRCS = $(SERVER_SRC)/main.c \
              $(SERVER_SRC)/tftp_server.c

COMMUN_SRCS = $(COMMUN_SRC)/net_utils.c

# ======================
# Fichiers objets
# ======================
CLIENT_OBJS = $(CLIENT_SRCS:%.c=$(OBJ_DIR)/%.o)
SERVER_OBJS = $(SERVER_SRCS:%.c=$(OBJ_DIR)/%.o)
COMMUN_OBJS = $(COMMUN_SRCS:%.c=$(OBJ_DIR)/%.o)

# ======================
# Executables
# ======================
CLIENT_BIN = $(BIN_DIR)/tftp_client
SERVER_BIN = $(BIN_DIR)/tftp_server

# ======================
# Règles principales
# ======================
all: directories client server

client: $(CLIENT_BIN)

server: $(SERVER_BIN)

# ======================
# Link
# ======================
$(CLIENT_BIN): $(CLIENT_OBJS) $(COMMUN_OBJS)
	$(CC) $(CFLAGS) $^ -o $@

$(SERVER_BIN): $(SERVER_OBJS) $(COMMUN_OBJS)
	$(CC) $(CFLAGS) $^ -o $@

# ======================
# Compilation .c -> .o
# ======================
$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# ======================
# Dossiers
# ======================
directories:
	@mkdir -p $(OBJ_DIR) $(BIN_DIR)

# ======================
# Nettoyage
# ======================
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

.PHONY: all client server clean directories
