/**
 * @file syntree.h
 * @brief Définition de la structure de l'arbre syntaxique abstrait (AST) pour
 * le compilateur. Ce module fournit des types et des fonctions pour créer et
 * manipuler l'AST, qui représente la structure hiérarchique du code source
 * après l'analyse syntaxique. L'AST est utilisé pour la génération de code et
 * l'optimisation.
 */

// =============================================================================

#ifndef SYN_TREE_H
#define SYN_TREE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// TYPES =======================================================================

/**
 * Énumération des opérateurs supportés dans l'AST. Cette énumération inclut les
 * opérateurs arithmétiques, de comparaison et logiques, ainsi que les
 * opérateurs unaires pour la négation et l'inversion logique.
 */
typedef enum {
    // Opérateurs arithmétiques
    OP_ADD,
    OP_SUB,
    OP_MUL,
    OP_DIV,

    // Opérateurs de comparaison
    OP_EQ,
    OP_NEQ,
    OP_LT,
    OP_GT,
    OP_LE,
    OP_GE,

    // Opérateurs logiques
    OP_AND,
    OP_OR,
    OP_NOT,
    OP_NEG
} Operator;

/**
 * Énumération des types de nœuds dans l'AST. Cette énumération inclut les types
 * de nœuds pour les structures globales (programme, algorithme), les structures
 * de contrôle (conditionnelles, boucles), les instructions de base
 * (affectation, appel de fonction, retour), les expressions et opérations
 * (binaires, unaires), et les terminaux (entiers, variables).
 */
typedef enum {
    // Structure globale
    NODE_PROG,
    NODE_ALGO,

    // Structure de contrôle
    NODE_COND,
    NODE_LOOP,

    // Instructions de base
    NODE_AFCT,
    NODE_CALL,
    NODE_RETURN,

    // Expressions et opérations
    NODE_BINOP,
    NODE_UNOP,

    // Terminaux
    NODE_INT,
    NODE_VAR
} NodeType;

/**
 * Structure représentant un nœud dans l'arbre syntaxique abstrait (AST). Chaque
 * nœud contient un type (NodeType) qui indique la nature du nœud, des données
 * spécifiques, des pointeurs vers les nœuds enfants (pour les structures
 * récursives) et un pointeur vers le nœud suivant (pour les listes
 * d'instructions).
 */
typedef struct Node {
    NodeType type;

    // Données spécifiques
    int value;
    char *id;
    Operator op;

    // Structure récursive
    struct Node *children[4];
    struct Node *next;

    // Génération d'étiquette
    int label_id;
} Node;

// PROTOTYPES ==================================================================

/**
 * Crée un nouveau nœud de l'AST avec un type spécifié. Les champs du nœud sont
 * initialisés à des valeurs par défaut (0 pour les entiers, NULL pour les
 * pointeurs).
 *
 * @param type Le type du nœud à créer (NodeType).
 * @return Un pointeur vers le nouveau nœud créé.
 */
Node *new_node(NodeType type);

/**
 * Ajoute un nœud à la fin d'une liste de nœuds. Si la liste est vide (NULL), le
 * nœud ajouté devient le début de la liste. Sinon, le nœud est ajouté à la fin
 * de la liste existante. Cette fonction est utile pour construire des listes
 * d'instructions ou d'expressions dans l'AST.
 *
 * @param list La liste de nœuds à laquelle ajouter le nouvel nœud. Peut être
 * NULL si la liste est vide.
 * @param item Le nœud à ajouter à la liste.
 * @return Un pointeur vers le début de la liste après l'ajout du nouvel nœud.
 */
Node *append_node(Node *list, Node *item);

/**
 * Libère récursivement la mémoire allouée pour un nœud de l'AST et tous ses
 * enfants.
 *
 * @param n Le nœud de l'AST à libérer.
 * @return void
 */
void free_node_recursive(Node *n);

#endif