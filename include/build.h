/**
 * @file build.h
 * @brief Définition de la fonction principale pour la génération de code à
 * partir de l'arbre syntaxique. Ce module est responsable de la traversée de
 * l'arbre syntaxique et de l'émission du code correspondant en utilisant les
 * fonctions fournies par le module d'émission. Il utilise également la table de
 * symboles pour gérer les variables et les fonctions, assurant ainsi une
 * génération de code correcte et efficace.
 */

// =============================================================================

#ifndef BUILD_H
#define BUILD_H

#include "syntree.h"

// PROTOTYPES ==================================================================

/**
 * Fonction de construction principale pour la génération de code à partir de
 * l'arbre syntaxique. Cette fonction crée une table de symboles, configure la
 * sortie pour l'émission du code, et appelle la fonction de construction
 * récursive pour traiter l'arbre syntaxique. Après la génération du code, elle
 * libère la table de symboles pour éviter les fuites de mémoire.
 * 
 * @param n Le nœud de l'arbre syntaxique à traiter
 * @param output Le flux de sortie où le code généré sera écrit
 * @return void
 */
void build_program(Node *n, FILE *output);

#endif