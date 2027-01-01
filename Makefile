# Variables de configuracion y rutas

CC=gcc
EXEC=main.out
PKG=entrega

SRC_DIR=src
OBJ_DIR=obj
SRC_FILES=$(wildcard $(SRC_DIR)/*.c)
OBJ_FILES=$(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRC_FILES))
INCLUDE=-I./inc/

# Flag de compilacion

CFLAGS=-Wall -Wextra -Wpedantic -O3

# Reglas de compilacion

all: folders $(OBJ_FILES)
	$(CC) $(CFLAGS) -o build/$(EXEC) $(OBJ_FILES) $(INCLUDE)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c -o $@ $^ $(INCLUDE)

# utilitarios

.PHONY: clean folders run send

clean:
	rm -f $(OBJ_FILES)
	rm -rf build/*

folders:
	mkdir -p src obj inc build

run: all
	@./build/$(EXEC)

send:
	tar czf $(PKG).tgz --transform 's,^,$(PKG)/,' Makefile src inc