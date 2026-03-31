%{
    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>

    int yylex();
    void yyerror(const char *s);
    
%}

%union {
  int int_val;
  char* str_val;
}

%token <int_val> NUMBER
%token <str_val> IDENTIFIER
%token TRUE FALSE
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

%%

PROG:
    ALGO_LIST MAIN_CALL
    ;

ALGO_LIST:
    ALGO_LIST ALGO
    | ALGO
    ;

ALGO:
    TOK_BEGIN LBRACE IDENTIFIER RBRACE LBRACE PARAM_LIST RBRACE INSTR_LIST TOK_END
    ;

PARAM_LIST:
    IDTFR_LIST
    | /* vide */
    ;

IDTFR_LIST:
    IDTFR_LIST COMMA IDENTIFIER
    | IDENTIFIER
    ;

INSTR_LIST:
    INSTR_LIST INSTR
    | INSTR
    ;

INSTR:
    AFCT
    | COND
    | LOOP
    | RTRN
    | CALL
    ;

AFCT:
    TOK_SET LBRACE IDENTIFIER RBRACE LBRACE EXPR RBRACE
    ;

COND:
    TOK_IF LBRACE EXPR RBRACE INSTR_LIST TOK_FI
    | TOK_IF LBRACE EXPR RBRACE INSTR_LIST TOK_ELSE INSTR_LIST TOK_FI
    ;

LOOP:
    TOK_DOWHILE LBRACE EXPR RBRACE INSTR_LIST TOK_OD
    | TOK_DOFORI LBRACE IDENTIFIER RBRACE LBRACE EXPR RBRACE LBRACE EXPR RBRACE INSTR_LIST TOK_OD
    ;

RTRN:
    TOK_RETURN LBRACE EXPR RBRACE
    ;

CALL:
    TOK_CALL LBRACE IDENTIFIER RBRACE LBRACE ARG_LIST RBRACE
    ;

MAIN_CALL:
    CALL
    ;

ARG_LIST:
    EXPR_LIST
    | /* vide */
    ;

EXPR_LIST:
    EXPR_LIST COMMA EXPR
    | EXPR
    ;

EXPR:
    NUMBER
    | IDENTIFIER
    | TRUE
    | FALSE
    //
    | LPAREN EXPR RPAREN
    //
    | EXPR ADD EXPR
    | EXPR SUB EXPR
    | EXPR MUL EXPR
    | EXPR DIV EXPR
    | SUB EXPR %prec NEG
    //
    | EXPR EQ EXPR
    | EXPR NEQ EXPR
    | EXPR LT EXPR
    | EXPR GT EXPR
    | EXPR LE EXPR
    | EXPR GE EXPR
    //
    | EXPR OR EXPR
    | EXPR AND EXPR
    | NOT EXPR
    //
    | CALL
    ;
    
%%

void yyerror(const char *s) {
    fprintf(stderr, "Erreur syntaxique : %s\n", s);
}

int main(void) {
    yyparse();
    printf("@int 0\n");
    return EXIT_SUCCESS;
}