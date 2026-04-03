/**
 * @file build.c
 * @brief Implémentation de la phase de génération de code. Ce module fournit
 * une fonction principale pour construire le code à partir de l'arbre
 * syntaxique, ainsi que des fonctions auxiliaires pour gérer les différentes
 * constructions du langage et la table de symboles.
 */

// =============================================================================

#include <stdio.h>

#include "build.h"
#include "emitter.h"
#include "symtable.h"
#include "syntree.h"

// =============================================================================

#define OFFSET_START 4
#define WORD_SIZE 2
#define EXPR_REG AX

int label_count = 0;

// TYPES =======================================================================

typedef void (*BuildFunc)(SymbolControl *, Node *);

// PROTOTYPES ==================================================================

/**
 * Fonction utilitaire pour construire le code à partir d'un nœud de l'arbre
 * syntaxique. Cette fonction utilise une table de symboles pour gérer les
 * variables et les fonctions, et émet le code correspondant en utilisant les
 * fonctions d'émission fournies par le module d'émission. Elle utilise une
 * table de dispatch pour appeler la fonction de construction appropriée en
 * fonction du type du nœud de l'arbre syntaxique, et gère les nœuds de type
 * entier en émettant directement la constante correspondante.
 *
 * @param t La table de symboles utilisée pour la génération du code
 * @param n Le nœud de l'arbre syntaxique à traiter
 * @return void
 */
void build_node(SymbolControl *t, Node *n);

/**
 * Fonction de construction principale pour la génération de code à partir de
 * l'arbre syntaxique. Cette fonction parcourt l'arbre syntaxique de manière
 * itérative, en appelant la fonction de construction appropriée pour chaque
 * nœud rencontré. Elle utilise une table de symboles pour gérer les variables
 * et les fonctions, et émet le code correspondant en utilisant les fonctions
 * d'émission fournies par le module d'émission.
 *
 * @param t La table de symboles utilisée pour la génération du code
 * @param n Le nœud de l'arbre syntaxique à traiter
 * @return void
 */
void build_sipro(SymbolControl *t, Node *n);

/**
 * Fonctions de construction pour chaque type de nœud de l'arbre syntaxique. Ces
 * fonctions sont responsables de la génération du code correspondant à chaque
 * type de nœud, en utilisant les fonctions d'émission fournies par le module
 * d'émission. Elles prennent en paramètre la table de symboles pour gérer les
 * variables et les fonctions, ainsi que le nœud de l'arbre syntaxique à
 * traiter.
 *
 * @param t La table de symboles utilisée pour la génération du code
 * @param n Le nœud de l'arbre syntaxique à traiter
 * @return void
 */
void build_prog(SymbolControl *t, Node *n);
void build_algo(SymbolControl *t, Node *n);
void build_cond(SymbolControl *t, Node *n);
void build_loop(SymbolControl *t, Node *n);
void build_afct(SymbolControl *t, Node *n);
void build_call(SymbolControl *t, Node *n);
void build_return(SymbolControl *t, Node *n);
void build_binop(SymbolControl *t, Node *n);
void build_unop(SymbolControl *t, Node *n);
void build_var(SymbolControl *t, Node *n);

/**
 * Fonction utilitaire pour préparer les paramètres d'une fonction avant la
 * génération du code pour le corps de la fonction. Cette fonction parcourt la
 * liste des paramètres d'une fonction, ajoute chaque paramètre à la table de
 * symboles avec le type approprié et l'offset correspondant, et prépare la
 * table de symboles pour la génération du code du corps de la fonction.
 *
 * @param table La table de symboles utilisée pour la génération du code
 * @param params Le nœud de l'arbre syntaxique représentant les paramètres de la
 * fonction
 * @return void
 */
void prepare_params(SymbolControl *table, Node *params);

/**
 * Fonction utilitaire pour pousser les arguments d'une fonction sur la pile
 * dans l'ordre inverse. Cette fonction est utilisée lors de la génération du
 * code pour les appels de fonctions, afin de s'assurer que les arguments sont
 * poussés dans le bon ordre pour l'appel de la fonction
 *
 * @param t La table de symboles utilisée pour la génération du code
 * @param n Le nœud de l'arbre syntaxique représentant les arguments à pousser
 * @return Le nombre d'arguments poussés sur la pile
 */
int push_args_rev(SymbolControl *t, Node *n);

/**
 * Fonction utilitaire pour émettre les étiquettes de toutes les variables
 * globales présentes dans la table de symboles. Cette fonction parcourt la
 * liste des symboles dans la table de symboles et émet une étiquette pour
 * chaque symbole de type global, en utilisant la fonction d'émission appropriée
 * du module d'émission.
 *
 * @param t La table de symboles contenant les symboles à traiter
 */
void dump_all_global_labels(SymbolControl *t);

// DEFINITIONS =================================================================

void build_program(Node *n, FILE *output) {
    SymbolControl *table = symtable_create();
    emitter_set_out(output);
    build_sipro(table, n);
    symtable_free(table);
    free_node_recursive(n);
}

// OUTILS ======================================================================

void build_node(SymbolControl *t, Node *n) {
    if (n == NULL) {
        return;
    }
    BuildFunc dispatch_table[] = {
        [NODE_PROG] = build_prog,
        [NODE_ALGO] = build_algo,
        [NODE_COND] = build_cond,
        [NODE_LOOP] = build_loop,
        [NODE_AFCT] = build_afct,
        [NODE_CALL] = build_call,
        [NODE_RETURN] = build_return,
        [NODE_BINOP] = build_binop,
        [NODE_UNOP] = build_unop,
        [NODE_VAR] = build_var,
    };
    if (n->type == NODE_INT) {
        emit_const(EXPR_REG, n->value);
    } else if (dispatch_table[n->type]) {
        dispatch_table[n->type](t, n);
    } else {
        // ERREUR
    }
}
void build_sipro(SymbolControl *t, Node *n) {
    while (n != NULL) {
        build_node(t, n);
        n = n->next;
    }
}

// -----------------------------------------------------------------------------

void build_prog(SymbolControl *t, Node *n) {
    generate_section_comment("Built by ALGO COMPILER");

    generate_separator();

    emit_jmp("main");

    generate_section_comment("FUNCTIONS");

    build_sipro(t, n->children[0]);

    generate_section_comment("ENTRY POINT");

    emit_label("main");
    emit_const_label(BP, "pile");
    emit_cp(SP, BP);
    emit_const(AX, 2);
    emit_binop(OP_SUB, SP, AX);
    blank();
    build_sipro(t, n->children[1]);
    emit_end();

    generate_section_comment("GLOBAL VARIABLES");

    dump_all_global_labels(t);

    generate_separator();

    emit_global_var("pile");
}

void build_algo(SymbolControl *t, Node *n) {
    emit_label(n->id);
    emit_push(BP);
    emit_cp(BP, SP);
    blank();
    prepare_params(t, n->children[0]);
    build_sipro(t, n->children[1]);
    symtable_free_locals(t);
    generate_comment("SAFE RETURN ---", 1);
    emit_pop(BP);
    emit_ret();
    blank();
}

void build_cond(SymbolControl *t, Node *n) {
    int id = label_count++;
    char label_then[32], label_else[32], label_end[32];
    sprintf(label_then, "then_%d", id);
    sprintf(label_else, "else_%d", id);
    sprintf(label_end, "end_if_%d", id);

    generate_comment("--- COND", 1);
    { // IF
        generate_comment("IF", 1);
        emit_nop();
        build_sipro(t, n->children[0]);
        emit_jmpc(label_then);
        emit_jmp(label_else);
    }
    { // THEN
        generate_comment("THEN", 1);
        emit_label(label_then);
        build_sipro(t, n->children[1]);
        emit_jmp(label_end);
    }
    { // ELSE
        generate_comment("ELSE", 1);
        emit_label(label_else);
        if (n->children[2] != NULL) {
            build_sipro(t, n->children[2]);
        }
    }
    emit_label(label_end);
    blank();
}

void build_loop(SymbolControl *t, Node *n) {
    int id = label_count++;
    char l_start[32], l_body[32], l_end[32];
    sprintf(l_start, "loop_start_%d", id);
    sprintf(l_body, "loop_body_%d", id);
    sprintf(l_end, "loop_end_%d", id);

    if (n->children[2] != NULL) {
        // Boucle FOR
        generate_comment("FOR LOOP ---", 1);
        generate_comment("Loop variable initialization", 1);

        // Evaluation de la borne inférieure
        build_sipro(t, n->children[1]);

        // Stockage de la variable de boucle
        emit_var_addr(t, n->children[0]->id, BX);
        emit_storew(EXPR_REG, BX);

        blank();
        generate_comment("Condition test", 1);
        emit_label(l_start);

        // Chargement de la variable de boucle
        emit_var_addr(t, n->children[0]->id, BX);
        emit_loadw(EXPR_REG, BX);
        emit_push(EXPR_REG);

        // Evaluation de la borne supérieure
        build_sipro(t, n->children[2]);

        // Comparaison de la variable de boucle avec la borne supérieure
        emit_cp(BX, EXPR_REG); // BX = borne supérieure
        emit_pop(EXPR_REG);    // AX = variable de boucle

        emit_sless(EXPR_REG, BX); // AX < BX
        emit_jmpc(l_body);        // Si condition vraie, on va dans le corps
        emit_jmp(l_end);          // Sinon, on sort de la boucle

        blank();
        generate_comment("Loop body", 1);
        // Corps de la boucle
        emit_label(l_body);
        build_sipro(t, n->children[3]);

        // Récupération de la variable de boucle
        emit_var_addr(t, n->children[0]->id, BX);
        emit_loadw(EXPR_REG, BX);

        // Incrémentation de la variable de boucle
        emit_const(BX, 1);
        emit_binop(OP_ADD, EXPR_REG, BX);

        // Stockage de la variable de boucle
        emit_var_addr(t, n->children[0]->id, BX);
        emit_storew(EXPR_REG, BX);

        // Retour au test de condition
        emit_jmp(l_start);
    } else {
        // Boucle WHILE
        generate_comment("WHILE LOOP ---", 1);
        generate_comment("Condition test", 1);
        emit_label(l_start);

        // Evaluation de la condition
        build_sipro(t, n->children[0]);
        emit_jmpc(l_body); // Si condition vraie, on va dans le corps
        emit_jmp(l_end);   // Sinon, on sort de la boucle

        blank();
        generate_comment("Loop body", 1);
        // Corps de la boucle
        emit_label(l_body);
        build_sipro(t, n->children[1]);

        // Retour au test de condition
        emit_jmp(l_start);
    }

    blank();
    emit_label(l_end);
    blank();
}

void build_afct(SymbolControl *t, Node *n) {
    generate_comment("SET ---", 1);
    build_sipro(t, n->children[0]);
    emit_var_addr(t, n->id, BX);
    emit_storew(EXPR_REG, BX);
    blank();
}

void build_call(SymbolControl *t, Node *n) {
    generate_comment("CALL ---", 1);
    int arg_count = push_args_rev(t, n->children[0]);
    emit_const_label(DX, n->id);
    emit_call(DX);
    if (arg_count > 0) {
        for (int i = 0; i < arg_count; i++) {
            emit_pop(BX);
        }
    }
    blank();
}

void build_return(SymbolControl *t, Node *n) {
    generate_comment("RETURN ---", 1);
    if (n->children[0] != NULL) {
        build_sipro(t, n->children[0]);
    }
    emit_pop(BP);
    emit_ret();
    blank();
}

void build_binop(SymbolControl *t, Node *n) {
    generate_comment("BIN OP ---", 1);
    build_sipro(t, n->children[1]);
    emit_push(EXPR_REG);
    build_sipro(t, n->children[0]);
    emit_pop(BX);
    emit_binop(n->op, EXPR_REG, BX);
    blank();
}

void build_unop(SymbolControl *t, Node *n) {
    generate_comment("UN OP ---", 1);
    build_sipro(t, n->children[0]);
    emit_unop(n->op, EXPR_REG);
    blank();
}

void build_var(SymbolControl *t, Node *n) {
    emit_var_addr(t, n->id, BX);
    emit_loadw(EXPR_REG, BX);
}

// -----------------------------------------------------------------------------

// ERREUR A GERER
void prepare_params(SymbolControl *table, Node *params) {
    if (params == NULL || params->type != NODE_VAR) {
        return;
    }
    int offset = OFFSET_START;
    Node *current = params;
    while (current != NULL) {
        symtable_insert(table, current->id, SYM_PARAM, offset);
        offset += WORD_SIZE;
        current = current->next;
    }
}

int push_args_rev(SymbolControl *t, Node *n) {
    if (n == NULL) {
        return 0;
    }
    int count = push_args_rev(t, n->next);
    build_node(t, n);
    emit_push(EXPR_REG);
    return count + 1;
}

void dump_all_global_labels(SymbolControl *t) {
    Symbol *current = t->head;
    while (current != NULL) {
        if (current->type == SYM_GLOBAL) {
            emit_global_var(current->value);
        }
        current = current->next;
    }
}
