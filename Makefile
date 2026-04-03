# ==========================================
# ALGO COMPILER - Makefile
# ==========================================

# Compilateur et options -------------------------------------------------------
LEX = flex
YACC = bison
CC = gcc

# -Wall -Wextra : Alertes maximales
# -Wpedantic    : Respect strict de la norme ISO C
# -I$(INC_DIR)     : Cherche les headers dans le dossier include
# -I$(GEN_DIR)  : Inclut les fichiers générés par Bison (compil.tab.h)
# -O3           : Optimisation maximale pour le traitement d'image
CFLAGS = -Wall -Wextra -Wpedantic -O3 -I$(INC_DIR) -I$(GEN_DIR)
LDFLAGS = 
# Options spécifiques pour Flex et Bison
LEXOPTS = --outfile=$(LEX_C) -D_POSIX_SOURCE -DYY_NO_INPUT --nounput
YACCOPTS = --defines=$(YACC_H) --output=$(YACC_C) -v --graph

# Repértoires ------------------------------------------------------------------
INC_DIR = include
SRC_DIR = src
BIN_DIR = bin
GEN_DIR = gen
OBJ_DIR = obj

# Sources et générations -------------------------------------------------------
YACC_SOURCE = $(SRC_DIR)/compil.y
LEX_SOURCE = $(SRC_DIR)/compil.l

YACC_C = $(GEN_DIR)/compil.tab.c
YACC_H = $(GEN_DIR)/compil.tab.h
LEX_C = $(GEN_DIR)/lex.yy.c

# Cible et dépendances ---------------------------------------------------------
TARGET = $(BIN_DIR)/compil
OBJS = $(OBJ_DIR)/compil.tab.o  \
	   $(OBJ_DIR)/lex.yy.o \
       $(OBJ_DIR)/syntree.o \
	   $(OBJ_DIR)/symtable.o \
	   $(OBJ_DIR)/emitter.o \
	   $(OBJ_DIR)/build.o \
	   
# Règles -----------------------------------------------------------------------

all: directories $(TARGET)
	@echo "Algo Compiler : Binaire construit et disponible dans $(BIN_DIR)/"

directories:
	@mkdir -p $(OBJ_DIR) $(BIN_DIR) $(GEN_DIR)

# Liaisons ---------------------------------------------------------------------
$(TARGET): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) -o $(TARGET) $(LDFLAGS)

$(OBJ_DIR)/%.o: $(GEN_DIR)/%.c
	@$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@$(CC) $(CFLAGS) -c $< -o $@

$(YACC_C) $(YACC_H): $(YACC_SOURCE)
	@$(YACC) $(YACCOPTS) $(YACC_SOURCE)

$(LEX_C): $(LEX_SOURCE) $(YACC_H)
	@$(LEX) $(LEXOPTS) $(LEX_SOURCE)

# Maintenance ------------------------------------------------------------------
clean:
	@rm -rf $(OBJ_DIR) $(GEN_DIR)
	@echo "Objets et générés supprimés."
fclean: clean
	@rm -rf $(BIN_DIR)
	@echo "Binaires supprimés."

re: fclean all

.PHONY: all clean fclean re directories