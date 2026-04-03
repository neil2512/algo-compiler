// =============================================================================

#include <stdio.h>

#include "emitter.h"
#include "symtable.h"
#include "syntree.h"

// =============================================================================

static FILE *output = NULL;
static int label_count = 0;

// PROTOTYPES ==================================================================

void print_separator();

// DEFINITIONS =================================================================

void emitter_set_out(FILE *out) {
    if (out == NULL) {
        // ERROR: Output file cannot be NULL
        return;
    }
    output = out;
}

void emit_const(const char *reg, int val) {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    fprintf(output, "\tconst %s,%d\n", reg, val);
}

void emit_const_label(const char *reg, const char *label) {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    fprintf(output, "\tconst %s,%s\n", reg, label);
}

void emit_loadw(const char *dest_reg, const char *addr_reg) {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    fprintf(output, "\tloadw %s,%s\n", dest_reg, addr_reg);
}

void emit_storew(const char *src_reg, const char *addr_reg) {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    fprintf(output, "\tstorew %s,%s\n", src_reg, addr_reg);
}

void emit_cp(const char *dest_reg, const char *src_reg) {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    fprintf(output, "\tcp %s,%s\n", dest_reg, src_reg);
}

void emit_push(const char *reg) {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    fprintf(output, "\tpush %s\n", reg);
}

void emit_pop(const char *reg) {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    fprintf(output, "\tpop %s\n", reg);
}

void emit_cmp(const char *reg1, const char *reg2) {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    fprintf(output, "\tcmp %s,%s\n", reg1, reg2);
}

void emit_sless(const char *reg1, const char *reg2) {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    fprintf(output, "\tsless %s,%s\n", reg1, reg2);
}

void emit_label(const char *label) {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    fprintf(output, ":%s\n", label);
}

void emit_jmp(const char *label) {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    fprintf(output, "\tconst %s,%s\n", DX, label);
    fprintf(output, "\tjmp %s\n", DX);
}

void emit_jmpc(const char *label) {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    fprintf(output, "\tconst %s,%s\n", DX, label);
    fprintf(output, "\tjmpc %s\n", DX);
}

void emit_nop() {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    fprintf(output, "\tnop\n");
}

void emit_call(const char *reg) {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    fprintf(output, "\tcall %s\n", reg);
}
void emit_ret() {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    fprintf(output, "\tret\n");
}

void emit_end() {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    fprintf(output, "\tend\n");
}

void emit_unop(Operator op, const char *reg1) {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    switch (op) {
    case OP_NOT: {
        fprintf(output, "\tnot %s\n", reg1);
        break;
    }
    case OP_NEG: {
        fprintf(output, "\tpush %s\n", BX);
        fprintf(output, "\txor %s,%s\n", BX, BX);
        fprintf(output, "\tsub %s,%s\n", BX, reg1);
        fprintf(output, "\tcp %s,%s\n", reg1, BX);
        fprintf(output, "\tpop %s\n", BX);
        break;
    }

    default:
        break;
    }
}

void emit_binop(Operator op, const char *reg1, const char *reg2) {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    switch (op) {

    // Opérateurs arithmétiques
    case OP_ADD: {
        fprintf(output, "\tadd %s,%s\n", reg1, reg2);
        break;
    }
    case OP_SUB: {
        fprintf(output, "\tsub %s,%s\n", reg1, reg2);
        break;
    }
    case OP_MUL: {
        fprintf(output, "\tmul %s,%s\n", reg1, reg2);
        break;
    }
    case OP_DIV: {
        fprintf(output, "\tdiv %s,%s\n", reg1, reg2);
        break;
    }

    // Opérateurs logiques
    case OP_AND: {
        fprintf(output, "\tand %s,%s\n", reg1, reg2);
        break;
    }
    case OP_OR: {
        fprintf(output, "\tor %s,%s\n", reg1, reg2);
        break;
    }

    // Opérateurs de comparaison
    case OP_EQ: {
        fprintf(output, "\tcmp %s,%s\n", reg1, reg2);
        break;
    }
    case OP_NEQ: {
        int id = label_count++;
        fprintf(output, "\tconst %s,is_eq_%d\n", DX, id);
        fprintf(output, "\tcmp %s,%s\n", reg1, reg2);
        fprintf(output, "\tconst %s,0\n", CX);
        fprintf(output, "\tjmpc %s\n", DX);
        fprintf(output, "\tconst %s,1\n", CX);
        fprintf(output, ":is_eq_%d\n", id);
        fprintf(output, "\tshiftr cx\n");
        break;
    }
    case OP_LT: {
        fprintf(output, "\tsless %s,%s\n", reg1, reg2);
        break;
    }
    case OP_GT: {
        fprintf(output, "\tsless %s,%s\n", reg2, reg1);
        break;
    }
    case OP_LE:
    case OP_GE: {
        if (op == OP_GE) {
            // Pour >=, on inverse les registres pour réutiliser le code de <=
            const char *temp = reg1;
            reg1 = reg2;
            reg2 = temp;
        }
        int id = label_count++;
        fprintf(output, "\tconst %s,le_%d\n", DX, id);
        fprintf(output, "\tcmp %s,%s\n", reg1, reg2);   // c = 1 si égal
        fprintf(output, "\tjmpc %s\n", DX);                  //
        fprintf(output, "\tsless %s,%s\n", reg1, reg2); // c = 1 si inférieur
        fprintf(output, ":le_%d\n", id);
        break;
    }

    default:
        break;
    }
}

// -----------------------------------------------------------------------------

void emit_var_addr(SymbolControl *t, char *id, const char *dest) {
    Symbol *s = symtable_lookup(t, id);
    if (s != NULL && s->type == SYM_PARAM) {
        emit_cp(dest, BP);
        emit_const(CX, s->offset);
        emit_binop(OP_SUB, dest, CX);
    } else {
        emit_const_label(dest, id);
        if (s == NULL) {
            symtable_insert(t, id, SYM_GLOBAL, 0);
        }
    }
}

void emit_global_var(const char *id) {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    fprintf(output, ":%s\n", id);
    fprintf(output, "@int 0\n");
}

// -----------------------------------------------------------------------------

void blank() {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    fprintf(output, "\n");
}

void generate_separator() {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    fprintf(output, "\n");
    print_separator();
    fprintf(output, "\n");
}

void generate_comment(const char *text, int inset) {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    fprintf(output, ";");
    for (int i = 0; i < inset; i++) {
        fprintf(output, "\t");
    }
    fprintf(output, "%s\n", text);
}

void generate_comment_line(const char *text) {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    fprintf(output, "; %s ", text);
    int len = strlen(text);
    for (int i = 0; i < (LINE_SIZE - 3 - len); i++) {
        fprintf(output, SEPARATOR_CHAR);
    }
    fprintf(output, "\n");
}

void generate_section_comment(const char *name) {
    if (output == NULL) {
        // ERROR: Output file not set
        return;
    }
    fprintf(output, "\n");
    print_separator();
    generate_comment_line(name);
    print_separator();
    fprintf(output, "\n");
}

// OUTILS ======================================================================

void print_separator() {
    fprintf(output, "; ");
    for (int i = 0; i < (LINE_SIZE - 2); i++) {
        fprintf(output, SEPARATOR_CHAR);
    }
    fprintf(output, "\n");
}