/**
 * @file symtable.h
 * @brief Définition de la table de symboles pour la gestion des variables et
 * des fonctions. Ce module fournit des fonctions pour créer une table de
 * symboles, insérer des symboles, rechercher des symboles et libérer la mémoire
 * associée à la table de symboles. Chaque symbole est représenté par une
 * structure contenant une chaîne de caractères pour l'identifiant, un type de
 * symbole (variable globale ou paramètre) et un offset pour les paramètres. La
 * table de symboles est implémentée comme une liste chaînée de symboles, avec
 * un pointeur vers le symbole suivant.
 */

// =============================================================================

#ifndef SYMTABLE_H
#define SYMTABLE_H

// TYPES =======================================================================

/**
 * Énumération des types de symboles. Cette énumération inclut les types de
 * symboles pour les variables globales et les paramètres, permettant de
 * différencier les symboles dans la table de symboles.
 */
typedef enum { SYM_GLOBAL, SYM_PARAM } SymbolType;

/**
 * Structure représentant un symbole dans la table de symboles. Chaque symbole
 * contient une chaîne de caractères pour l'identifiant du symbole, un type de
 * symbole, un offset pour les paramètres et un pointeur vers le symbole
 * suivant dans la liste chaînée. Cette structure permet de stocker les
 * informations nécessaires pour gérer les symboles dans la table de symboles.
 */
typedef struct Symbol {
    char *value;
    SymbolType type;
    int offset;
    struct Symbol *next;
} Symbol;

/**
 * Structure de contrôle pour la table de symboles. Cette structure contient un
 * pointeur vers le symbole de tête de la liste chaînée de symboles. La
 * structure de contrôle permet de gérer la table de symboles de manière
 * efficace, en facilitant l'insertion, la recherche et la libération des
 * symboles.
 */
typedef struct SymbolControl {
    struct Symbol *head;
} SymbolControl;

// PROTOTYPES ==================================================================

/**
 * Crée une nouvelle table de symboles. Cette fonction alloue de la mémoire pour
 * une nouvelle structure de contrôle de la table de symboles et initialise le
 * pointeur de tête à NULL. Si l'allocation de mémoire échoue, la fonction
 * affiche une erreur et termine le programme.
 *
 * @return Un pointeur vers la nouvelle table de symboles créée.
 */
SymbolControl *symtable_create();

/**
 * Insère un nouveau symbole dans la table de symboles. Cette fonction alloue de
 * la mémoire pour un nouveau symbole, copie l'identifiant du symbole, définit
 * le type de symbole et l'offset, puis insère le symbole au début de la liste
 * chaînée de symboles. Si l'allocation de mémoire échoue, la fonction affiche
 * une erreur et termine le programme.
 *
 * @param table Un pointeur vers la table de symboles dans laquelle le symbole
 * doit être inséré.
 * @param value La chaîne de caractères représentant l'identifiant du symbole à
 * insérer.
 * @param type Le type de symbole (SYM_GLOBAL ou SYM_PARAM) à associer au
 * symbole inséré.
 * @param offset L'offset à associer au symbole inséré, utilisé pour les
 * paramètres.
 * @return void
 */
void symtable_insert(SymbolControl *table,
                     const char *value,
                     SymbolType type,
                     int offset);

/**
 * Recherche un symbole dans la table de symboles. Cette fonction parcourt la
 * liste chaînée de symboles à partir du symbole de tête, comparant
 * l'identifiant de chaque symbole avec la chaîne de caractères fournie. Si un
 * symbole avec l'identifiant correspondant est trouvé, un pointeur vers ce
 * symbole est retourné. Si aucun symbole correspondant n'est trouvé, la
 * fonction retourne NULL.
 *
 * @param table Un pointeur vers la table de symboles dans laquelle la recherche
 * doit être effectuée.
 * @param value La chaîne de caractères représentant l'identifiant du symbole à
 * rechercher.
 * @return Un pointeur vers le symbole trouvé, ou NULL si aucun symbole
 * correspondant n'est trouvé.
 */
Symbol *symtable_lookup(SymbolControl *table, const char *value);

/**
 * Libère la mémoire associée aux symboles de type paramètre dans la table de
 * symboles. Cette fonction parcourt la liste chaînée de symboles et libère
 * la mémoire pour les symboles de type paramètre, tout en conservant les
 * symboles de type variable globale.
 *
 * @param table Un pointeur vers la table de symboles dont les symboles de type
 * paramètre doivent être libérés.
 * @return void
 */
void symtable_free_locals(SymbolControl *table);

/**
 * Libère la mémoire associée à l'ensemble de la table de symboles, y compris
 * tous les symboles qu'elle contient. Cette fonction parcourt la liste chaînée
 * de symboles et libère la mémoire pour chaque symbole, ainsi que la mémoire
 * pour la structure de contrôle de la table de symboles elle-même.
 *
 * @param table Un pointeur vers la table de symboles à libérer.
 * @return void
 */
void symtable_free(SymbolControl *table);

#endif