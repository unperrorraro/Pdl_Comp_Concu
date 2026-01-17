#ifndef PARSER_H
#define PARSER_H

#include "tabla.h"
#include "trace_manager.h"
#include "vast_manager.h"

// Constantes para el parser
#define SYNTAX_OK 0
#define SYNTAX_ERROR -1

// Tipos de error sintáctico
typedef enum {
  ERR_MISSING_SEMICOLON,
  ERR_MISSING_PAREN,
  ERR_MISSING_BRACE,
  ERR_MISSING_TYPE,
  ERR_MISSING_IDENTIFIER,
  ERR_UNEXPECTED_TOKEN,
  ERR_INVALID_EXPRESSION
} SyntaxErrorType;

// Estructura para errores sintácticos
typedef struct {
  int line_number;
  SyntaxErrorType type;
  char message[256];
  char unexpected_token[64];
} SyntaxError;

// Funciones del parser
// int parse_program(tokenptr *tokens, tabla **symbol_table, SyntaxError
// **errors,
//   int *error_count, const char *trace_filename);

void init_parser(tokenptr *tokens);
token *get_current_token();
token *peek_next_token();
int match(pal_res expected);
void report_syntax_error(SyntaxErrorType error_type, const char *message,
                         token *t);

// Funciones de análisis sintáctico

int parse_program(tokenptr *tokens, tabla **symbol_table,
                  const char *trace_filename);
int program(token **tokens);
int sentenciadecl_list(token **tokens, int is_in_func, int nivel);
int cuerpo_func(token **tokens, int is_in_func);
int sentencia_in_func(token **tokens, int is_in_func);
int sentencia(token **tokens, int is_in_func, int nivel);
int expresion(token **tokens);
int factor(token **tokens);
int expresion_resto(token **tokens);
int sentenciaydeclaration_list(token **tokens, int is_in_func, int nivel);
int es_factor(token **tokens);
// Variables globales del parser
extern tokenptr *parser_tokens;
extern int current_token_index;
extern int current_line;
extern tabla *current_symbol_table;
extern SyntaxError *syntax_errors;
extern int syntax_error_count;

// Funciones VASt
void init_vast_generator();
void save_ast_to_file(const char *filename);
void vast_add_node(const char *node_type, const char *value, int line);
void vast_start_children(const char *parent_type);
void vast_end_children();

#endif
