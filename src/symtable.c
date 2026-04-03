/**
 * @file symtable.c
 * @brief Implémentation de la table de symboles pour la gestion des variables
 * et des fonctions. Ce module fournit des fonctions pour créer une table de
 * symboles, insérer des symboles, rechercher des symboles et libérer la mémoire
 * associée à la table de symboles. Chaque symbole est représenté par une
 * structure contenant une chaîne de caractères pour l'identifiant, un type de
 * symbole (variable globale ou paramètre) et un offset pour les paramètres. La
 * table de symboles est implémentée comme une liste chaînée de symboles, avec
 * un pointeur vers le symbole suivant.
 */

// =============================================================================

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "symtable.h"

// DEFINITIONS =================================================================

SymbolControl *symtable_create() {
    SymbolControl *table = malloc(sizeof(SymbolControl));
    if (table == NULL) {
        fprintf(stderr, "Allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    table->head = NULL;
    return table;
}

void symtable_insert(SymbolControl *table,
                     const char *value,
                     SymbolType type,
                     int offset) {
    Symbol *sym = malloc(sizeof(Symbol));
    if (sym == NULL) {
        fprintf(stderr, "Allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    sym->value = malloc(strlen(value) + 1);
    if (sym->value == NULL) {
        fprintf(stderr, "Allocation failed.\n");
        free(sym);
        exit(EXIT_FAILURE);
    }
    strcpy(sym->value, value);
    sym->type = type;
    sym->offset = offset;
    sym->next = table->head;
    table->head = sym;
}

Symbol *symtable_lookup(SymbolControl *table, const char *value) {
    Symbol *current = table->head;
    while (current != NULL) {
        if (strcmp(current->value, value) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void symtable_free_locals(SymbolControl *table) {
    Symbol **current_ptr = &(table->head);
    while (*current_ptr != NULL) {
        Symbol *current = *current_ptr;
        if (current->type == SYM_PARAM) {
            *current_ptr = current->next;
            free(current->value);
            free(current);
        } else {
            current_ptr = &((*current_ptr)->next);
        }
    }
}

void symtable_free(SymbolControl *table) {
    Symbol *current = table->head;
    while (current != NULL) {
        Symbol *next = current->next;
        free(current->value);
        free(current);
        current = next;
    }
    free(table);
}