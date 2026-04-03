/**
 * @file syntree.c
 * @brief Implémentation de l'arbre syntaxique abstrait (AST) pour le
 * compilateur. Ce module fournit des fonctions pour créer et manipuler l'AST,
 * qui représente la structure hiérarchique du code source après l'analyse
 * syntaxique. L'AST est utilisé pour la génération de code et l'optimisation.
 */

// =============================================================================

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "syntree.h"

// DEFINITIONS =================================================================

Node *new_node(NodeType type) {
    Node *n = malloc(sizeof(Node));
    if (n == NULL) {
        fprintf(stderr, "Allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    n->type = type;
    n->value = 0;
    n->id = NULL;
    n->op = 0;
    n->next = NULL;
    for (int i = 0; i < 4; i++) {
        n->children[i] = NULL;
    }
    return n;
}

Node *append_node(Node *list, Node *item) {
    if (list == NULL) {
        return item;
    }
    Node *curr = list;
    while (curr->next != NULL) {
        curr = curr->next;
    }
    curr->next = item;
    return list;
}

void free_node_recursive(Node *n) {
    if (n == NULL) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        free_node_recursive(n->children[i]);
    }
    free_node_recursive(n->next);
    free(n->id);
    free(n);
}