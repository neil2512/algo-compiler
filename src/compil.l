%{
/**
 * @file compil.l
 * @brief Analyseur lexical pour le compilateur d'algorithmes en pseudo-code 
 * LaTeX.
 */

// =============================================================================

    #include <string.h>
    #include <stdio.h>
    #include <stdlib.h>
    
    #include "compil.tab.h"

    void yyerror(const char *s);
    void yytext_copy(char **id, const char *s);

// =============================================================================
%}


%option noyywrap

%%

[ \t\n\r]+              {/* Ignore */}

"\\begin{algo}"         { return TOK_BEGIN; }
"\\end{algo}"           { return TOK_END; }

"\\SET"                 { return TOK_SET; }
"\\IF"                  { return TOK_IF; }
"\\ELSE"                { return TOK_ELSE; }
"\\FI"                  { return TOK_FI; }
"\\DOWHILE"             { return TOK_DOWHILE; }
"\\DOFORI"              { return TOK_DOFORI; }
"\\OD"                  { return TOK_OD; }
"\\RETURN"              { return TOK_RETURN; }           
"\\CALL"                { return TOK_CALL; }

"{"                     { return LBRACE; }
"}"                     { return RBRACE; }
"("                     { return LPAREN; }
")"                     { return RPAREN; }
","                     { return COMMA; }

"+"                     { return ADD; }
"-"                     { return SUB; }
"*"                     { return MUL; }
"/"                     { return DIV; }

"="                     { return EQ; }
"!="                    { return NEQ; }
"<"                     { return LT; }
">"                     { return GT; }
"<="                    { return LE; }
">="                    { return GE; }

"&&"                    { return AND; }
"||"                    { return OR; }
"!"                     { return NOT; }

[0-9]+                  { 
                            yylval.int_val = atoi(yytext); 
                            return NUMBER; 
                        }
[a-zA-Z][a-zA-Z0-9]*    { 
                            yytext_copy(&yylval.str_val, yytext);
                            return IDENTIFIER; 
                        }


.                       {
                            fprintf(stderr, "Unknown character: %s\n", yytext);
                            exit(EXIT_FAILURE);
                        }
%%

// =============================================================================

void yytext_copy(char **id, const char *s) {
  char *copy = malloc(strlen(s) + 1);
  if (copy == NULL) {
    fprintf(stderr, "Memory allocation problem.\n");
    exit(EXIT_FAILURE);
  }
  strcpy(copy,s);
  *id = copy;
}