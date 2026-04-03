/**
 * @file emitter.h
 * @brief Définition des fonctions d'émission de code pour la génération de code
 * à partir de l'arbre syntaxique. Ce module fournit des fonctions pour émettre
 * des instructions de bas niveau. Il utilise une table de symboles pour gérer
 * les variables et les fonctions, assurant ainsi une génération de code
 * correcte et efficace.
 */

// =============================================================================

#ifndef EMITTER_H
#define EMITTER_H

#include "symtable.h"
#include "syntree.h"

// =============================================================================

// REGISTRES -------------------------------------------------------------------

#define AX "ax"
#define BX "bx"
#define CX "cx"
#define DX "dx"
#define BP "bp"
#define SP "sp"

// FORMATAGE -------------------------------------------------------------------

#define LINE_SIZE 80
#define SEPARATOR_CHAR "="

// PROTOTYPES ==================================================================

// Configuration ---------------------------------------------------------------

/**
 * Configure la sortie pour l'émission du code. Cette fonction doit être appelée
 * avant toute autre fonction d'émission pour s'assurer que le code est émis
 * dans le bon flux de sortie. Si le paramètre `out` est NULL, la fonction
 * affiche une erreur et ne configure pas la sortie.
 *
 * @param out Le flux de sortie pour l'émission du code. Ne peut pas être NULL.
 * @return void
 */
void emitter_set_out(FILE *out);

// Opérations arithmétiques et logiques ----------------------------------------

/**
 * Émet une instruction pour une opération unitaire (NOT, NEG) sur un registre.
 *
 * @param op L'opérateur unitaire à émettre (OP_NOT ou OP_NEG).
 * @param reg1 Le registre sur lequel l'opération doit être effectuée.
 * @return void
 */
void emit_unop(Operator op, const char *reg1);

/**
 * Émet une instruction pour une opération binaire (ADD, SUB, MUL, DIV, AND, OR,
 * EQ, NEQ, LT, GT, LE, GE) entre deux registres.
 *
 * @param op L'opérateur binaire à émettre.
 * @param reg1 Le premier registre.
 * @param reg2 Le deuxième registre.
 * @return void
 */
void emit_binop(Operator op, const char *reg1, const char *reg2);

// Chargement et déchargement --------------------------------------------------

/**
 * Émet une instruction pour charger un mot depuis une adresse mémoire pointée
 * par un registre vers un autre registre.
 *
 * @param dest_reg Le registre de destination où le mot sera chargé.
 * @param addr_reg Le registre qui contient l'adresse mémoire d'où le mot sera
 * chargé.
 * @return void
 */
void emit_cp(const char *dest_reg, const char *src_reg);

/**
 * Émet une instruction pour charger un mot depuis une adresse mémoire pointée
 * par un registre vers un autre registre.
 *
 * @param dest_reg Le registre de destination où le mot sera chargé.
 * @param addr_reg Le registre qui contient l'adresse mémoire d'où le mot sera
 * chargé.
 * @return void
 */
void emit_loadw(const char *dest_reg, const char *addr_reg);

/**
 * Émet une instruction pour stocker un mot depuis un registre vers une adresse
 * mémoire pointée par un autre registre.
 *
 * @param src_reg Le registre source qui contient le mot à stocker.
 * @param addr_reg Le registre qui contient l'adresse mémoire où le mot sera
 * stocké.
 * @return void
 */
void emit_storew(const char *src_reg, const char *addr_reg);

/**
 * Émet une instruction pour charger une constante entière dans un registre.
 *
 * @param reg Le registre de destination où la constante sera chargée.
 * @param val La valeur entière constante à charger.
 * @return void
 */
void emit_const(const char *reg, int val);

/**
 * Émet une instruction pour charger une étiquette constante dans un registre.
 *
 * @param reg Le registre de destination où l'étiquette sera chargée.
 * @param label L'étiquette constante à charger.
 * @return void
 */
void emit_const_label(const char *reg, const char *label);

// Opérations de pile ----------------------------------------------------------

/**
 * Émet une instruction pour pousser un registre sur la pile.
 *
 * @param reg Le registre à pousser sur la pile.
 * @return void
 */
void emit_push(const char *reg);

/**
 * Émet une instruction pour dépiler un registre de la pile.
 *
 * @param reg Le registre où le contenu dépilé sera stocké.
 * @return void
 */
void emit_pop(const char *reg);

// Comparaison -----------------------------------------------------------------

/**
 * Émet une instruction pour comparer deux registres. Le résultat de la
 * comparaison est stocké dans le bit c du registre de drapeau.
 *
 * @param reg1 Le premier registre à comparer.
 * @param reg2 Le deuxième registre à comparer.
 * @return void
 */
void emit_cmp(const char *reg1, const char *reg2);

/**
 * Émet une instruction pour comparer si un registre est strictement inférieur à
 * un autre registre. Le résultat de la comparaison est stocké dans le bit c du
 * registre de drapeau.
 *
 * @param reg1 Le premier registre à comparer.
 * @param reg2 Le deuxième registre à comparer.
 * @return void
 */
void emit_sless(const char *reg1, const char *reg2);

// Branchement -----------------------------------------------------------------

/**
 * Émet une instruction pour définir une étiquette de saut.
 *
 * @param label L'étiquette de saut à définir.
 * @return void
 */
void emit_label(const char *label);

/**
 * Émet une instruction pour effectuer un saut inconditionnel vers une
 * étiquette.
 *
 * @param label L'étiquette de saut vers laquelle effectuer le saut.
 * @return void
 */
void emit_jmp(const char *label);

/**
 * Émet une instruction pour effectuer un saut conditionnel vers une étiquette
 * si le bit c du registre de drapeau est égal à 1.
 *
 * @param label L'étiquette de saut vers laquelle effectuer le saut
 * conditionnel.
 * @return void
 */
void emit_jmpc(const char *label);

/**
 * Émet une instruction pour appeler une fonction dont l'adresse est stockée
 * dans un registre.
 *
 * @param reg Le registre qui contient l'adresse de la fonction à appeler.
 * @return void
 */
void emit_call(const char *reg);

/**
 * Émet une instruction pour retourner d'une fonction. Cette instruction doit
 * être utilisée à la fin de chaque fonction pour assurer un retour correct à
 * l'appelant.
 *
 * @return void
 */
void emit_ret();

// Instructions diverses -------------------------------------------------------

/**
 * Émet une instruction pour remettre à zéro le registe de drapeau.
 *
 * @return void
 */
void emit_nop();

/**
 * Émet une instruction pour marquer la fin du programme. Cette instruction doit
 * être utilisée à la fin du programme pour indiquer que l'exécution est
 * terminée.
 */
void emit_end();

// Accès mémoire ---------------------------------------------------------------

/**
 * Émet une instruction pour calculer l'adresse d'une variable et la stocker
 * dans un registre de destination. Si la variable est un paramètre de fonction,
 * l'adresse est calculée en utilisant le registre de base (BP) et l'offset du
 * paramètre. Si la variable est une variable globale, l'adresse est simplement
 * l'étiquette de la variable. Si la variable n'existe pas encore dans la table
 * de symboles, elle est ajoutée en tant que variable globale avec un offset de
 * 0.
 *
 * @param t La table de symboles utilisée pour rechercher la variable.
 * @param id L'identifiant de la variable dont l'adresse doit être calculée.
 * @param dest Le registre de destination où l'adresse calculée sera stockée.
 * @return void
 */
void emit_var_addr(SymbolControl *t, char *id, const char *dest);

/**
 * Émet une instruction pour déclarer une variable globale avec un identifiant
 * donné. Cette fonction émet une étiquette pour la variable globale et
 * initialise sa valeur à 0. Si la variable globale existe déjà dans la table de
 * symboles, elle n'est pas ajoutée à nouveau, mais une étiquette est tout de
 * même émise pour la variable.
 */
void emit_global_var(const char *id);

// Commentaires et séparateurs -------------------------------------------------

/**
 * Émet une ligne vide pour séparer les sections de code.
 *
 * @return void
 */
void blank();

/**
 * Émet une ligne de séparation composée de caractères définis par
 * SEPARATOR_CHAR.
 *
 * @return void
 */
void generate_separator();

/**
 * Émet un commentaire dans le code émis. Le commentaire est précédé d'un
 * point-virgule et peut être indenté en fonction du paramètre `inset`.
 *
 * @param text Le texte du commentaire à émettre.
 * @param inset Le nombre de tabulations à insérer avant le commentaire pour
 * l'indentation. Si `inset` est égal à 0, le commentaire n'est pas indenté.
 * @return void
 */
void generate_comment(const char *text, int inset);

/**
 * Émet une ligne de commentaire formatée pour séparer les sections de code. La
 * ligne de commentaire est composée du texte fourni suivi de caractères de
 * séparation pour remplir la ligne jusqu'à la longueur définie par LINE_SIZE.
 *
 * @param text Le texte du commentaire à inclure dans la ligne de commentaire.
 * @return void
 */
void generate_comment_line(const char *text);

/**
 * Émet une section de commentaire pour séparer les différentes sections du
 * code. La section de commentaire est composée d'une ligne de séparation,
 * suivie d'une ligne de commentaire formatée avec le nom de la section, puis
 * d'une autre ligne de séparation.
 *
 * @param name Le nom de la section à inclure dans le commentaire.
 * @return void
 */
void generate_section_comment(const char *name);

#endif