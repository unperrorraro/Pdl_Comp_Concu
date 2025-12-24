#define _POSIX_C_SOURCE 200809L
#include "parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Variables globales del parser
tokenptr *parser_tokens = NULL;
int current_token_index = 0;
int current_line = 1;
tabla *current_symbol_table = NULL;
SyntaxError *syntax_errors = NULL;
int syntax_error_count = 0;

// Variables para VASt
#define MAX_VAST_NODES 1000
typedef struct {
  char type[64];
  char value[128];
  int line;
  int parent_index;
} VastNode;

VastNode vast_nodes[MAX_VAST_NODES];
int vast_node_count = 0;
int vast_current_parent = -1;

// Inicializar generador VASt
void init_vast_generator() {
  vast_node_count = 0;
  vast_current_parent = -1;
}

// Añadir nodo VASt
void vast_add_node(const char *node_type, const char *value, int line) {
  if (vast_node_count < MAX_VAST_NODES) {
    strncpy(vast_nodes[vast_node_count].type, node_type, 63);
    if (value) {
      strncpy(vast_nodes[vast_node_count].value, value, 127);
    } else {
      vast_nodes[vast_node_count].value[0] = '\0';
    }
    vast_nodes[vast_node_count].line = line;
    vast_nodes[vast_node_count].parent_index = vast_current_parent;
    vast_node_count++;
  }
}

void vast_start_children(const char *parent_type) {
  for (int i = vast_node_count - 1; i >= 0; i--) {
    if (strcmp(vast_nodes[i].type, parent_type) == 0) {
      vast_current_parent = i;
      break;
    }
  }
}

void vast_end_children() { vast_current_parent = -1; }

// Guardar AST en formato DOT
void save_ast_to_file(const char *filename) {
  FILE *file = fopen(filename, "w");
  if (!file) {
    printf("Error: No se pudo crear archivo AST %s\n", filename);
    return;
  }

  fprintf(file, "digraph AST {\n");
  fprintf(file, "  node [shape=box, fontname=\"Arial\"];\n");
  fprintf(file, "  rankdir=TB;\n\n");
  SentenciaSeleccionInFunc
      // Generar nodos
      for (int i = 0; i < vast_node_count; i++) {
    char label[256];
    if (vast_nodes[i].value[0] != '\0') {
      snprintf(label, sizeof(label), "%s\\n%s", vast_nodes[i].type,
               vast_nodes[i].value);
    } else {
      snprintf(label, sizeof(label), "%s", vast_nodes[i].type);
    }
    fprintf(file, "  node%d [label=\"%s\"];\n", i, label);
  }

  fprintf(file, "\n");

  // Generar conexiones
  for (int i = 0; i < vast_node_count; i++) {
    if (vast_nodes[i].parent_index != -1) {
      fprintf(file, "  node%d -> node%d;\n", vast_nodes[i].parent_index, i);
    }
  }

  fprintf(file, "}\n");
  fclose(file);
  printf("Árbol AST guardado en: %s\n", filename);
}

// PROGRAMA → DECLARATION-LIST
int program(token **tokens) {
  printf("Analizando: program -> declaration_list\n");
  trace_production(1); // Programa -> DeclaracionLista
  vast_add_node("Program", NULL, current_line);
  vast_start_children("Program");

  token **tokens_aux = tokens;

  int result = declaration_list(tokens_aux);

  vast_end_children();
  return result;
}

// DECLARATION-LIST → DECLARATION DECLARATION-LIST | ε
int sentenciaydeclaration_list(token **tokens, int is_in_func) {

  printf("Analizando: declaration_list\n");

  token *current = *tokens;
  while (current) {

    if (es_token_pr(current) && current->id.palabra_Res == LET) { // varDec

      current = ++(*tokens);

      if (!(es_token_pr(current) &&
            (current->id.palabra_Res == INT_T || // comprueba tipo
             current->id.palabra_Res == FLOAT_T ||
             current->id.palabra_Res == STR_T ||
             current->id.palabra_Res == BOOL))) {
        perror("falta el tipo");
        return -1;
      }

      current = ++(*tokens);
      if (!(es_token_id(current))) {
        perror("falta id");
        return -1;
      } // comprueba ID

      if (!(es_token_pr(current) &&
            current->id.palabra_Res == PCOMA)) { // comprueba ;
        perror("falta ';' al final de declaracion de variable");
        return -1;
      }

      continue;

    } // Var declaratio

    else if (es_token_pr(current) &&
             current->id.palabra_Res == FUNCT) { // Declara func

      current = ++(*tokens);

      if (!(es_token_pr(current) &&
            (current->id.palabra_Res == INT_T || // comprueba tipo
             current->id.palabra_Res == FLOAT_T ||
             current->id.palabra_Res == STR_T ||
             current->id.palabra_Res == BOOL ||
             current->id.palabra_Res == VD))) {
        perror("falta el tipo");
        return -1;
      }

      current = ++(*tokens);
      if (!(es_token_id(current))) {
        perror("falta id");
        return -1;
      } // comprueba ID

      current = ++(*tokens);
      if (!(es_token_pr(current) && current->id.palabra_Res == PARINI)) {
        perror("falta (");
        return -1;
      }

      current = *(++tokens);

      if (!(es_token_pr(current) &&
            current->id.palabra_Res == VD)) { // si los param no es vacio
        while (1) {                           // empieza buc

          if (!(es_token_pr(current) &&
                (current->id.palabra_Res == INT_T || // comprueba tipo
                 current->id.palabra_Res == FLOAT_T ||
                 current->id.palabra_Res == STR_T ||
                 current->id.palabra_Res == BOOL))) {
            perror("falta tipo");
            return -1;
          }

          current = ++(*tokens);
          if (!(es_token_id(current))) {
            perror("falta id");
            return -1;
          } // comprueba ID
          current = ++(*tokens);
          if (es_token_pr(current) &&
              current->id.palabra_Res == COMA) { // si , sigue buc
            current = ++(*tokens);
            continue;
          } else if (es_token_pr(current) && // si ) fin buc y -- (merge void)
                     current->id.palabra_Res == PARFIN) {

            break;
          } else { // si no se termina bien los param
            perror("lista de parametros mal terminada");
            return -1;
          }
        }
      }
      current = *(++tokens);
      if (!(es_token_pr(current) && current->id.palabra_Res == PARFIN)) {
        perror("lista de parametros mal terminada, falta )");
        return -1;
      }
      current = *(++tokens);
      if (!(es_token_pr(current) && current->id.palabra_Res == COMINI)) {
        perror("falta {");
        return -1;
      }
      /*TODO cuerpo de Funciónon*/

    } // fun declaration

    // PARTE sentencia
    else if (es_token_id(current) ||
             es_token_literal(current)) { // Expresionsentencia

      current = --(*tokens);
      if (expression(&current) == -1) {
        perror("expresion de senttencia mal formada");
        return -1;
      }
      if (!(es_token_pr(current) && current->id.palabra_Res == PARINI)) {
        perror("falta ;");
        return -1;
      }

    } // Sentencia Exp
    else if (es_token_pr(current) &&
             current->id.palabra_Res == WR) { // Sentencia escribir
      if (expression(&current) == -1) {
        perror("expresion de wr mal formada");
        return -1;
      }
      if (!(es_token_pr(current) && current->id.palabra_Res == PCOMA)) {
        perror("falta ;");
        return -1;
      }

    } else if (es_token_pr(current) && current->id.palabra_Res == IF_T) {
      current = ++(*tokens);
      if (!(es_token_pr(current) && current->id.palabra_Res == PARINI)) {
        perror("falta (");
        return -1;
      }
      if (expression(&current) == -1) {
        perror("interior de de while () mal formada");
        return -1;
      }
      if (!(es_token_pr(current) && current->id.palabra_Res == PARFIN)) {
        perror("falta )");
        return -1;
        current = ++(*tokens);
        if (!(es_token_pr(current) && current->id.palabra_Res == COMINI)) {
          perror("falta {");
          return -1;
        }
        current = ++(*tokens);
        if (sentenciaydeclaration_list(&current) == -1) {
          perror("expresion de do {} mal formada");
          return -1;
        }
        if (!(es_token_pr(current) && current->id.palabra_Res == COMFIN)) {
          perror("falta }");
          return -1;
        }

      } // Sentencia seleccion
      //
      else if (es_token_pr(current) &&
               current->id.palabra_Res == DO_T) { // sentencia bucle do {} while

        current = ++(*tokens);
        if (!(es_token_pr(current) && current->id.palabra_Res == COMINI)) {
          perror("falta {");
          return -1;
        }
        current = ++(*tokens);
        if (sentenciaydeclaration_list(&current) == -1) {
          perror("expresion de do {} mal formada");
          return -1;
        }
        if (!(es_token_pr(current) && current->id.palabra_Res == COMFIN)) {
          perror("falta }");
          return -1;
        }
        current = ++(*tokens);
        if (!(es_token_pr(current) && current->id.palabra_Res == WHILE_T)) {
          perror("falta while");
          return -1;
        }
        current = ++(*tokens);
        if (!(es_token_pr(current) && current->id.palabra_Res == PARINI)) {
          perror("falta (");
          return -1;
        }
        if (expression(&current) == -1) {
          perror("interior de de while () mal formada");
          return -1;
        }
        if (!(es_token_pr(current) && current->id.palabra_Res == PARFIN)) {
          perror("falta )");
          return -1;
        }

      } else if (es_token_pr(current) &&
                 current->id.palabra_Res ==
                     WHILE_T) { // sentencia bucle while (){}
        current = ++(*tokens);
        if (!(es_token_pr(current) && current->id.palabra_Res == PARINI)) {
          perror("falta (");
          return -1;
        }
        if (expression(&current) == -1) {
          perror("interior de de while () mal formada");
          return -1;
        }
        if (!(es_token_pr(current) && current->id.palabra_Res == PARFIN)) {
          perror("falta )");
          return -1;
          current = ++(*tokens);
          if (!(es_token_pr(current) && current->id.palabra_Res == COMINI)) {
            perror("falta {");
            return -1;
          }
          current = ++(*tokens);
          if (sentenciaydeclaration_list(&current) == -1) {
            perror("expresion de do {} mal formada");
            return -1;
          }
          if (!(es_token_pr(current) && current->id.palabra_Res == COMFIN)) {
            perror("falta }");
            return -1;
          }
        }

      } else if (es_token_pr(current) &&
                 current->id.palabra_Res == RET) { // Sentencia escribir
        if (!is_in_func) {
          perror("no puede haber return fuera de una funcion");
          return -1;
        }
        if (expression(&current) == -1) {
          perror("expresion de return mal formada");
          return -1;
        }
        if (!(es_token_pr(current) && current->id.palabra_Res == PCOMA)) {
          perror("falta ;");
          return -1;
        }

        else {
        }
        return -1;
      }
    }
  }
}

int expresion(token **tokens) { // in : tok prev a exp out: next tok a exp
  int num_par = 0;
  token *current = ++(*tokens);

  while (es_token_pr(current) && current->id.palabra_Res == PARINI) {
    num_par++;
    *current = ++(*tokens);
  }

  if (es_factor(&current) == -1) {
    perror("falta un factor al inicio de la expresion");
    return -1;
  }
  current = ++(*tokens);

  while (
      !(es_token_pr(current) &&
        (current->id.palabra_Res == EQ || current->id.palabra_Res == SUM ||
         current->id.palabra_Res == MIN || current->id.palabra_Res == PROD ||
         current->id.palabra_Res == DIV || current->id.palabra_Res == NOT_T ||
         current->id.palabra_Res == COMPEQ))) {

    if (es_factor(&current) == -1) {
      perror("falta un factor a tras un operador");
      return -1;
    }
    current = ++(*tokens);
  }
  for (int i = 0; i < num_par; i++) {
    if (!(es_token_pr(current) && current->id.palabra_Res == PARFIN)) {
      perror("numero de ) en expresion no coincide con numero de (");
    }
  }
  return 1;
}
}

/* TODO si es fallo, no devuelve el ptr a el ultimo caracater de factor , sino
 * al siguiente*/
int es_factor(token **tokens) {

  token *tok = *(tokens);
  if (es_token_literal(tok)) {
    return 1;
  }
  if (es_token_id(tok)) {
    tok = ++(*tokens);
    if (!(es_token_pr(tok) && tok->id.palabra_Res == PARINI)) {
      tok = --(*tokens);
      perror("para llamar variable hace falta (");
      return -1;
    }

    else {
      tok = ++(*tokens);
      if ((es_token_pr((tok)) && (tok)->id.palabra_Res == PARFIN)) {

        return 1;
      }

      tok = --(*tokens);
      if (expresion(tokens) == -1) {
        perror(" argumentos  no validos");
        return -1;
      }

      tok = ++(*tokens);
      while ((es_token_pr((tok)) && (tok)->id.palabra_Res == COMA)) {
        // tok = *(++tokens);

        if (expresion(tokens) == -1) {
          perror(" argumentos  no valido tras la ultima ','");
          return -1;
        }

        tok = ++(*tokens);
      }
      if (!(es_token_pr((tok)) && (tok)->id.palabra_Res == PARFIN)) {
        tok = --(*tokens);
        perror("falta un ')'");
        return -1;
      }

      return 1;
    }
  }

  if ((es_token_pr(tok) && tok->id.palabra_Res == PARINI)) {
    /// tok = *(++tokens);
    if (expresion(tokens) == -1) {
      perror("expresion de factor mal formada");
      return -1;
    }
    tok = ++(*tokens);
    if (!(es_token_pr(*tokens) && (*tokens)->id.palabra_Res == PARFIN)) {
      perror("falta  ')'");
      tok = --(*tokens);
      return -1;
    }
    return 1;
  }
}
// Función principal del parser
int parse_program(tokenptr *tokens, tabla **symbol_table, SyntaxError **errors,
                  int *error_count, const char *trace_filename) {
  printf("=== INICIANDO ANÁLISIS SINTÁCTICO ===\n");

  // INICIALIZAR SISTEMA DE TRAZAS - ESTO ES CLAVE
  if (trace_filename) {
    printf("Inicializando sistema de trazas: %s\n", trace_filename);
    init_trace_system(trace_filename);
  }

  init_parser(tokens);

  if (program() == SYNTAX_ERROR) {
    printf("=== ANÁLISIS SINTÁCTICO: ERROR ===\n");
    *errors = syntax_errors;
    *error_count = syntax_error_count;
    if (trace_filename) {
      close_trace_system();
    }
    return SYNTAX_ERROR;
  }

  // Verificar que se consumieron todos los tokens
  if (current_token_index < tokens->size) {
    token *remaining = get_current_token();
    report_syntax_error(ERR_UNEXPECTED_TOKEN, "Tokens adicionales no esperados",
                        remaining);
    printf("=== ANÁLISIS SINTÁCTICO: ERROR ===\n");
    *errors = syntax_errors;
    *error_count = syntax_error_count;
    if (trace_filename) {
      close_trace_system();
    }
    return SYNTAX_ERROR;
  }

  *symbol_table = current_symbol_table;
  *errors = syntax_errors;
  *error_count = syntax_error_count;

  // Finalizar sistema de trazas
  if (trace_filename) {
    close_trace_system();
  }

  printf("=== ANÁLISIS SINTÁCTICO: CORRECTO ===\n");
  printf("Total de tokens procesados: %d\n", current_token_index);

  return SYNTAX_OK;
}
