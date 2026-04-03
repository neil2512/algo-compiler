%{

/**
 * @file compil.y
 * @brief Analyseur syntaxique pour le compilateur d'algorithmes en pseudo-code 
 * LaTeX.
 */

// =============================================================================

    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>

    #include "syntree.h"
    #include "build.h"

    Node *root = NULL;

    int yylex();
    void yyerror(const char *s);

// =============================================================================
%}

%union {
  int int_val;
  char* str_val;
  struct Node *node;
}

%token <int_val> NUMBER
%token <str_val> IDENTIFIER
%token TOK_BEGIN TOK_END
%token TOK_SET TOK_IF TOK_ELSE TOK_FI
%token TOK_DOWHILE TOK_DOFORI TOK_OD
%token TOK_RETURN TOK_CALL
%token LBRACE RBRACE LPAREN RPAREN COMMA

%left OR
%left AND
%left EQ NEQ LT GT LE GE
%left ADD SUB
%left MUL DIV
%right NOT
%left NEG

%type<node> PROG ALGO_LIST ALGO IDTFR_LIST PARAM_LIST INSTR_LIST INSTR AFCT COND LOOP RTRN CALL ARG_LIST EXPR_LIST EXPR MAIN_CALL

%%
PROG:
    ALGO_LIST MAIN_CALL
        {
            $$ = new_node(NODE_PROG);   
            $$->children[0] = $1;
            $$->children[1] = $2;
            root = $$;
        }
    ;

ALGO_LIST:
    ALGO_LIST ALGO
        {$$ = append_node($1, $2);}
    | ALGO
        {$$ = $1;}
    ;

ALGO:
    TOK_BEGIN LBRACE IDENTIFIER RBRACE LBRACE PARAM_LIST RBRACE INSTR_LIST 
    TOK_END
        {
            $$ = new_node(NODE_ALGO);
            $$->id = $3;
            $$->children[0] = $6;
            $$->children[1] = $8;
        }
    ;

PARAM_LIST:
    IDTFR_LIST
        {$$ = $1;}
    | /* vide */
        {$$ = NULL;}
    ;

IDTFR_LIST:
    IDTFR_LIST COMMA IDENTIFIER
        {
            Node *n = new_node(NODE_VAR);
            n->id = $3;
            $$ = append_node($1, n);
        }
    | IDENTIFIER
        {
            $$ = new_node(NODE_VAR); 
            $$->id = $1;
        }
    ;

INSTR_LIST:
    INSTR_LIST INSTR
        { $$ = append_node($1, $2); }
    | INSTR
        { $$ = $1; }
    ;

INSTR:
    AFCT    { $$ = $1; }
    | COND  { $$ = $1; }
    | LOOP  { $$ = $1; }
    | RTRN  { $$ = $1; }
    | CALL  { $$ = $1; }
    ;

AFCT:
    TOK_SET LBRACE IDENTIFIER RBRACE LBRACE EXPR RBRACE
        {
            $$ = new_node(NODE_AFCT);
            $$->id = $3;
            $$->children[0] = $6;
        }
    ;

COND:
    TOK_IF LBRACE EXPR RBRACE INSTR_LIST TOK_FI
        {
            $$ = new_node(NODE_COND);
            $$->children[0] = $3;
            $$->children[1] = $5;
        }
    | TOK_IF LBRACE EXPR RBRACE INSTR_LIST TOK_ELSE INSTR_LIST TOK_FI
        {
            $$ = new_node(NODE_COND);
            $$->children[0] = $3;
            $$->children[1] = $5;
            $$->children[2] = $7;
        }
    ;

LOOP:
    TOK_DOWHILE LBRACE EXPR RBRACE INSTR_LIST TOK_OD
        {
            $$ = new_node(NODE_LOOP);
            $$->children[0] = $3;
            $$->children[1] = $5;
        }
    | TOK_DOFORI LBRACE IDENTIFIER RBRACE LBRACE EXPR RBRACE LBRACE EXPR RBRACE INSTR_LIST TOK_OD
        {
            Node *n = new_node(NODE_VAR);
            n->id = $3;
            $$ = new_node(NODE_LOOP);
            $$->children[0] = n;
            $$->children[1] = $6;
            $$->children[2] = $9;
            $$->children[3] = $11;
        }
    ;

RTRN:
    TOK_RETURN LBRACE EXPR RBRACE
        {
            $$ = new_node(NODE_RETURN);
            $$->children[0] = $3;
        }
    ;

MAIN_CALL:
    CALL
        {
            $$ = $1;
        }
    ;

CALL:
    TOK_CALL LBRACE IDENTIFIER RBRACE LBRACE ARG_LIST RBRACE
        {
            $$ = new_node(NODE_CALL);
            $$->id = $3;
            $$->children[0] = $6;
        }
    ;

ARG_LIST:
    EXPR_LIST
        {$$ = $1;}
    | /* vide */
        {$$ = NULL;}
    ;

EXPR_LIST:
    EXPR_LIST COMMA EXPR
        {$$ = append_node($1, $3);}
    | EXPR
        {$$ = $1;}
    ;

EXPR:
    NUMBER
        {$$ = new_node(NODE_INT); $$->value = $1;}
    | IDENTIFIER
        {$$ = new_node(NODE_VAR); $$->id = $1;}
    //
    | LPAREN EXPR RPAREN
        {$$ = $2;}
    //
    | EXPR ADD EXPR 
        {
            $$ = new_node(NODE_BINOP); 
            $$->op = OP_ADD; 
            $$->children[0] = $1; 
            $$->children[1] = $3;
        }
    | EXPR SUB EXPR
        {
            $$ = new_node(NODE_BINOP);
            $$->op = OP_SUB; 
            $$->children[0] = $1; 
            $$->children[1] = $3;
        }
    | EXPR MUL EXPR
        {
            $$ = new_node(NODE_BINOP); 
            $$->op = OP_MUL; 
            $$->children[0] = $1; 
            $$->children[1] = $3;
        }
    | EXPR DIV EXPR
        {
            $$ = new_node(NODE_BINOP); 
            $$->op = OP_DIV; 
            $$->children[0] = $1; 
            $$->children[1] = $3;
        }
    | SUB EXPR %prec NEG
        {
            $$ = new_node(NODE_UNOP); 
            $$->op = OP_NEG; 
            $$->children[0] = $2;
        }
    //
    | EXPR EQ EXPR
        {
            $$ = new_node(NODE_BINOP); 
            $$->op = OP_EQ; 
            $$->children[0] = $1; 
            $$->children[1] = $3;
            }
    | EXPR NEQ EXPR
        {
            $$ = new_node(NODE_BINOP);
            $$->op = OP_NEQ; 
            $$->children[0] = $1; 
            $$->children[1] = $3;
        }
    | EXPR LT EXPR
        {
            $$ = new_node(NODE_BINOP); 
            $$->op = OP_LT; 
            $$->children[0] = $1; 
            $$->children[1] = $3;
        }
    | EXPR GT EXPR
        {
            $$ = new_node(NODE_BINOP); 
            $$->op = OP_GT; 
            $$->children[0] = $1; 
            $$->children[1] = $3;
        }
    | EXPR LE EXPR
        {
            $$ = new_node(NODE_BINOP); 
            $$->op = OP_LE; 
            $$->children[0] = $1; 
            $$->children[1] = $3;
        }
    | EXPR GE EXPR
        {
            $$ = new_node(NODE_BINOP); 
            $$->op = OP_GE; 
            $$->children[0] = $1; 
            $$->children[1] = $3;
        }
    //
    | EXPR OR EXPR
        {
            $$ = new_node(NODE_BINOP); 
            $$->op = OP_OR; 
            $$->children[0] = $1; 
            $$->children[1] = $3;
        }
    | EXPR AND EXPR
        {
            $$ = new_node(NODE_BINOP); 
            $$->op = OP_AND; 
            $$->children[0] = $1; 
            $$->children[1] = $3;
        }
    | NOT EXPR
        {
            $$ = new_node(NODE_UNOP); 
            $$->op = OP_NOT; 
            $$->children[0] = $2;
        }
    //
    | CALL
        {
            $$ = $1;
        }
    ;
    
%%

void yyerror(const char *s) {
    fprintf(stderr, "Erreur syntaxique : %s\n", s);
}

// POINT D'ENTRÉE ==============================================================

int main(void) {
    if (yyparse() == 0) {
        if (root != NULL) {
            FILE *output = fopen("out.asm", "w");
            if (output == NULL) {
                fprintf(stderr, "[ERROR] Could not open output file.\n");
                return EXIT_FAILURE;
            }

            build_program(root, output);

            if (fclose(output) != 0) {
                fprintf(stderr, "[ERROR] Could not close output file.\n");
                return EXIT_FAILURE;
            }
        }
    } else {
        fprintf(stderr, "[ERROR] Analysis failed. No code generated.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}