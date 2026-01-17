#define _POSIX_C_SOURCE 200809L
#include "parser.h"
#include "error_manager.h"
#include <stdio.h>

tokenptr *parser_tokens = NULL;

int parse_program(tokenptr *tokens, tabla **symbol_table,
                  const char *trace_filename) {
  printf("=== INICIANDO ANALISIS SINTACTICO ===\n");

  if (trace_filename) {
    init_trace_system(trace_filename);
  }

  // Inicializar VASt
  init_vast_generator();

  parser_tokens = tokens;

  if (program(&(tokens->ptr)) == -1) {
    printf("=== ANALISIS SINTACTICO: ERROR ===\n");
    if (trace_filename)
      close_trace_system();
    return SYNTAX_ERROR;
  }

  if (trace_filename)
    close_trace_system();

  printf("=== ANALISIS SINTACTICO: CORRECTO ===\n");

  // Guardar árbol VASt
  save_ast_to_file("ast.dot");

  return SYNTAX_OK;
}

int program(token **tokens) {
  trace_production(1); // Programa -> SentenciayDeclaracionLista

  vast_add_node("Programa", NULL, 0);
  vast_start_children("Programa");

  int result = sentenciaydeclaration_list(tokens, 0, 0);

  vast_end_children();

  return result;
}

int sentenciaydeclaration_list(token **tokens, int is_in_func, int nivel) {
  token *current = *tokens;

  while (current) {

    // VarDeclaracion: let TipoVar ID ;
    if (es_token_pr(current) && current->id == LET) {
      // TRAZA: SentenciayDeclaracionLista -> Declaracion
      // SentenciayDeclaracionLista
      if (!is_in_func) {
        trace_production(2);
      } else {
        trace_production(26); // CuerpoFunc -> VarDeclaracion CuerpoFunc
      }

      trace_production(12); // VarDeclaracion -> let TipoVar ID ;

      vast_add_node("VarDeclaracion", NULL, current->linea);
      vast_start_children("VarDeclaracion");

      current = ++(*tokens);
      if (!(es_token_pr(current) &&
            (current->id == INT_T || current->id == FLOAT_T ||
             current->id == STR_T || current->id == BOOL))) {
        report_error(ERROR_SINTACTICO, 205, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      // TipoVar
      if (current->id == INT_T) {
        trace_production(14); // TipoVar -> int
        vast_add_node("TipoVar", "int", current->linea);
      } else if (current->id == FLOAT_T) {
        trace_production(15); // TipoVar -> float
        vast_add_node("TipoVar", "float", current->linea);
      } else if (current->id == BOOL) {
        trace_production(16); // TipoVar -> boolean
        vast_add_node("TipoVar", "boolean", current->linea);
      } else if (current->id == STR_T) {
        trace_production(17); // TipoVar -> string
        vast_add_node("TipoVar", "string", current->linea);
      }

      current = ++(*tokens);
      if (!es_token_id(current)) {
        report_error(ERROR_SINTACTICO, 206, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      vast_add_node("ID", current->atrib.cadena, current->linea);

      current = ++(*tokens);
      if (!(es_token_pr(current) && current->id == PCOMA)) {
        report_error(ERROR_SINTACTICO, 200, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      vast_end_children();
      current = ++(*tokens);
      continue;
    }

    // FunDeclaracion
    if (es_token_pr(current) && current->id == FUNCT) {
      // TRAZA: SentenciayDeclaracionLista -> Declaracion
      // SentenciayDeclaracionLista
      if (!is_in_func) {
        trace_production(2);
      }

      trace_production(13); // FunDeclaracion -> function TipoFunc ID (
                            // Parametros ) { CuerpoFunc }

      vast_add_node("FunDeclaracion", NULL, current->linea);
      vast_start_children("FunDeclaracion");

      current = ++(*tokens);
      if (!(es_token_pr(current) &&
            (current->id == INT_T || current->id == FLOAT_T ||
             current->id == STR_T || current->id == BOOL ||
             current->id == VD))) {
        report_error(ERROR_SINTACTICO, 205, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      // TipoFunc
      if (current->id == VD) {
        trace_production(19); // TipoFunc -> void
        vast_add_node("TipoFunc", "void", current->linea);
      } else {
        trace_production(18); // TipoFunc -> TipoVar
        vast_add_node("TipoFunc", NULL, current->linea);
        vast_start_children("TipoFunc");

        // TipoVar dentro de TipoFunc
        if (current->id == INT_T) {
          trace_production(14); // TipoVar -> int
          vast_add_node("TipoVar", "int", current->linea);
        } else if (current->id == FLOAT_T) {
          trace_production(15); // TipoVar -> float
          vast_add_node("TipoVar", "float", current->linea);
        } else if (current->id == BOOL) {
          trace_production(16); // TipoVar -> boolean
          vast_add_node("TipoVar", "boolean", current->linea);
        } else if (current->id == STR_T) {
          trace_production(17); // TipoVar -> string
          vast_add_node("TipoVar", "string", current->linea);
        }

        vast_end_children();
      }

      current = ++(*tokens);
      if (!es_token_id(current)) {
        report_error(ERROR_SINTACTICO, 206, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      vast_add_node("ID", current->atrib.cadena, current->linea);

      current = ++(*tokens);
      if (!(es_token_pr(current) && current->id == PARINI)) {
        report_error(ERROR_SINTACTICO, 201, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      current = ++(*tokens);

      // Parametros
      vast_add_node("Parametros", NULL, current->linea);
      vast_start_children("Parametros");

      if (es_token_pr(current) && current->id == VD) {
        trace_production(20); // Parametros -> void
        vast_add_node("void", NULL, current->linea);
        current = ++(*tokens);
      } else if (es_token_pr(current) && current->id == PARFIN) {
        trace_production(20); // Parametros -> void (implícito)
        vast_add_node("void", NULL, current->linea);
      } else {
        trace_production(21); // Parametros -> Parametro-aux
        int first_param = 1;

        while (1) {
          if (first_param) {
            trace_production(
                22); // Parametro-aux -> Parametro Parametro-auxResto
            first_param = 0;
          } else {
            trace_production(
                23); // Parametro-auxResto -> , Parametro Parametro-auxResto
          }

          trace_production(25); // Parametro -> TipoVar ID

          vast_add_node("Parametro", NULL, current->linea);
          vast_start_children("Parametro");

          if (!(es_token_pr(current) &&
                (current->id == INT_T || current->id == FLOAT_T ||
                 current->id == STR_T || current->id == BOOL))) {
            report_error(ERROR_SINTACTICO, 210, current->linea, NULL);
            vast_end_children();
            vast_end_children();
            vast_end_children();
            return -1;
          }

          // TipoVar
          if (current->id == INT_T) {
            trace_production(14); // TipoVar -> int
            vast_add_node("TipoVar", "int", current->linea);
          } else if (current->id == FLOAT_T) {
            trace_production(15); // TipoVar -> float
            vast_add_node("TipoVar", "float", current->linea);
          } else if (current->id == BOOL) {
            trace_production(16); // TipoVar -> boolean
            vast_add_node("TipoVar", "boolean", current->linea);
          } else if (current->id == STR_T) {
            trace_production(17); // TipoVar -> string
            vast_add_node("TipoVar", "string", current->linea);
          }

          current = ++(*tokens);
          if (!es_token_id(current)) {
            report_error(ERROR_SINTACTICO, 206, current->linea, NULL);
            vast_end_children();
            vast_end_children();
            vast_end_children();
            return -1;
          }

          vast_add_node("ID", current->atrib.cadena, current->linea);
          vast_end_children(); // Fin Parametro

          current = ++(*tokens);
          if (es_token_pr(current) && current->id == COMA) {
            current = ++(*tokens);
            continue;
          } else if (es_token_pr(current) && current->id == PARFIN) {
            trace_production(24); // Parametro-auxResto -> Lambda
            break;
          } else {
            report_error(ERROR_SINTACTICO, 209, current->linea, NULL);
            vast_end_children();
            vast_end_children();
            return -1;
          }
        }
      }

      vast_end_children(); // Fin Parametros

      if (!(es_token_pr(current) && current->id == PARFIN)) {
        report_error(ERROR_SINTACTICO, 202, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      current = ++(*tokens);
      if (!(es_token_pr(current) && current->id == COMINI)) {
        report_error(ERROR_SINTACTICO, 203, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      vast_add_node("CuerpoFunc", NULL, current->linea);
      vast_start_children("CuerpoFunc");

      current = ++(*tokens);
      if (sentenciaydeclaration_list(tokens, 1, nivel + 1) == -1) {
        vast_end_children();
        vast_end_children();
        return -1;
      }

      vast_end_children(); // Fin CuerpoFunc

      current = *tokens;
      if (!es_token_pr(current) || current->id != COMFIN) {
        report_error(ERROR_SINTACTICO, 204, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      vast_end_children(); // Fin FunDeclaracion
      current = ++(*tokens);
      continue;
    }

    // ExpresionSentencia
    if (es_token_id(current) || es_token_literal(current) ||
        (es_token_pr(current) &&
         (current->id == PARINI || current->id == AUTINCR))) {

      // TRAZA: SentenciayDeclaracionLista -> Sentencia
      // SentenciayDeclaracionLista
      if (!is_in_func) {
        trace_production(3);
        trace_production(9); // Sentencia -> ExpresionSentencia
      } else {
        trace_production(27); // CuerpoFunc -> SentenciaInFunc CuerpoFunc
        trace_production(32); // SentenciaInFunc -> ExpresionSentencia
      }

      trace_production(43); // ExpresionSentencia -> Expresion ;

      vast_add_node("ExpresionSentencia", NULL, current->linea);
      vast_start_children("ExpresionSentencia");

      current = --(*tokens);
      if (expresion(tokens) == -1) {
        report_error(ERROR_SINTACTICO, 208, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      current = ++(*tokens);
      if (!(es_token_pr(current) && current->id == PCOMA)) {
        report_error(ERROR_SINTACTICO, 200, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      vast_end_children();
      current = ++(*tokens);
      continue;
    }

    // SentenciaEscribir
    if (es_token_pr(current) && current->id == WR) {
      // TRAZA: SentenciayDeclaracionLista -> Sentencia
      // SentenciayDeclaracionLista
      if (!is_in_func) {
        trace_production(3);
        trace_production(10); // Sentencia -> SentenciaEscribir
      } else {
        trace_production(27); // CuerpoFunc -> SentenciaInFunc CuerpoFunc
        trace_production(33); // SentenciaInFunc -> SentenciaEscribir
      }

      trace_production(42); // SentenciaEscribir -> write Expresion ;

      vast_add_node("SentenciaEscribir", NULL, current->linea);
      vast_start_children("SentenciaEscribir");

      if (expresion(tokens) == -1) {
        report_error(ERROR_SINTACTICO, 208, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      current = ++(*tokens);
      if (!(es_token_pr(current) && current->id == PCOMA)) {
        report_error(ERROR_SINTACTICO, 200, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      vast_end_children();
      current = ++(*tokens);
      continue;
    }

    // SentenciaLeer
    if (es_token_pr(current) && current->id == RD) {
      // TRAZA: SentenciayDeclaracionLista -> Sentencia
      // SentenciayDeclaracionLista
      if (!is_in_func) {
        trace_production(3);
        trace_production(11); // Sentencia -> SentenciaLeer
      } else {
        trace_production(27); // CuerpoFunc -> SentenciaInFunc CuerpoFunc
        trace_production(34); // SentenciaInFunc -> SentenciaLeer
      }

      trace_production(41); // SentenciaLeer -> read ID ;

      vast_add_node("SentenciaLeer", NULL, current->linea);
      vast_start_children("SentenciaLeer");

      current = ++(*tokens);
      if (!es_token_id(current)) {
        report_error(ERROR_SINTACTICO, 206, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      vast_add_node("ID", current->atrib.cadena, current->linea);

      current = ++(*tokens);
      if (!(es_token_pr(current) && current->id == PCOMA)) {
        report_error(ERROR_SINTACTICO, 200, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      vast_end_children();
      current = ++(*tokens);
      continue;
    }

    // SentenciaSeleccion
    if (es_token_pr(current) && current->id == IF_T) {
      // TRAZA: SentenciayDeclaracionLista -> Sentencia
      // SentenciayDeclaracionLista
      if (!is_in_func) {
        trace_production(3);
        trace_production(7);  // Sentencia -> SentenciaSeleccion
        trace_production(35); // SentenciaSeleccion -> if ( Expresion ) {
                              // SentenciayDeclaracionLista }

      }

      else {
        trace_production(27); // CuerpoFunc -> SentenciaInFunc CuerpoFunc
        trace_production(29); // SentenciaInFunc -> SentenciaSeleccionInFunc
        trace_production(
            38); // SentenciaSeleccionInFunc -> if ( Expresion ) { CuerpoFunc }
      }

      vast_add_node("SentenciaSeleccion", "if", current->linea);
      vast_start_children("SentenciaSeleccion");

      current = ++(*tokens);
      if (!(es_token_pr(current) && current->id == PARINI)) {
        report_error(ERROR_SINTACTICO, 201, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      if (expresion(tokens) == -1) {
        report_error(ERROR_SINTACTICO, 208, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      current = ++(*tokens);
      if (!(es_token_pr(current) && current->id == PARFIN)) {
        report_error(ERROR_SINTACTICO, 202, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      current = ++(*tokens);
      if (!(es_token_pr(current) && current->id == COMINI)) {
        report_error(ERROR_SINTACTICO, 203, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      vast_add_node("BloqueSentencias", NULL, current->linea);
      vast_start_children("BloqueSentencias");

      current = ++(*tokens);
      if (sentenciaydeclaration_list(tokens, is_in_func, nivel + 1) == -1) {
        vast_end_children();
        vast_end_children();
        return -1;
      }

      vast_end_children(); // Fin BloqueSentencias

      current = *tokens;

      if (!(es_token_pr(current) && current->id == COMFIN)) {
        report_error(ERROR_SINTACTICO, 204, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      vast_end_children(); // Fin SentenciaSeleccion
      current = ++(*tokens);
      continue;
    }

    // SentenciaIteracion: do-while
    if (es_token_pr(current) && current->id == DO_T) {
      // TRAZA: SentenciayDeclaracionLista -> Sentencia
      // SentenciayDeclaracionLista
      if (!is_in_func) {
        trace_production(3);
        trace_production(8); // Sentencia -> SentenciaIteracion
        trace_production(
            36); // SentenciaIteracion -> do { SentenciayDeclaracionLista }
                 // while ( Expresion ) ;

      }

      else {
        trace_production(27); // CuerpoFunc -> SentenciaInFunc CuerpoFunc
        trace_production(30); // SentenciaInFunc -> SentenciaIteracionInFunc
        trace_production(39); // SentenciaIteracionInFunc -> do { CuerpoFunc }
                              // while ( Expresion ) ;
      }

      vast_add_node("SentenciaIteracion", "do-while", current->linea);
      vast_start_children("SentenciaIteracion");

      current = ++(*tokens);
      if (!(es_token_pr(current) && current->id == COMINI)) {
        report_error(ERROR_SINTACTICO, 203, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      vast_add_node("BloqueSentencias", NULL, current->linea);
      vast_start_children("BloqueSentencias");

      current = ++(*tokens);
      if (sentenciaydeclaration_list(tokens, is_in_func, nivel + 1) == -1) {
        vast_end_children();
        vast_end_children();
        return -1;
      }

      vast_end_children(); // Fin BloqueSentencias

      current = *tokens;
      if (!(es_token_pr(current) && current->id == COMFIN)) {
        report_error(ERROR_SINTACTICO, 204, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      current = ++(*tokens);
      if (!(es_token_pr(current) && current->id == WHILE_T)) {
        report_error(ERROR_SINTACTICO, 207, current->linea, "while");
        vast_end_children();
        return -1;
      }

      current = ++(*tokens);
      if (!(es_token_pr(current) && current->id == PARINI)) {
        report_error(ERROR_SINTACTICO, 201, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      vast_add_node("Condicion", NULL, current->linea);
      vast_start_children("Condicion");

      if (expresion(tokens) == -1) {
        report_error(ERROR_SINTACTICO, 208, current->linea, NULL);
        vast_end_children();
        vast_end_children();
        return -1;
      }

      vast_end_children(); // Fin Condicion

      current = ++(*tokens);
      if (!(es_token_pr(current) && current->id == PARFIN)) {
        report_error(ERROR_SINTACTICO, 202, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      current = ++(*tokens);
      if (!(es_token_pr(current) && current->id == PCOMA)) {
        report_error(ERROR_SINTACTICO, 200, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      vast_end_children(); // Fin SentenciaIteracion
      current = ++(*tokens);
      continue;
    }

    // SentenciaIteracion: while
    if (es_token_pr(current) && current->id == WHILE_T) {
      // TRAZA: SentenciayDeclaracionLista -> Sentencia
      // SentenciayDeclaracionLista
      if (!is_in_func) {
        trace_production(3);
        trace_production(8);  // Sentencia -> SentenciaIteracion
        trace_production(37); // SentenciaIteracion -> while ( Expresion ) {
                              // SentenciayDeclaracionLista }
      }

      if (is_in_func) {
        trace_production(27); // CuerpoFunc -> SentenciaInFunc CuerpoFunc
        trace_production(30); // SentenciaInFunc -> SentenciaIteracionInFunc
        trace_production(40); // SentenciaIteracionInFunc -> while ( Expresion )
                              // { CuerpoFunc }
      }

      vast_add_node("SentenciaIteracion", "while", current->linea);
      vast_start_children("SentenciaIteracion");

      current = ++(*tokens);
      if (!(es_token_pr(current) && current->id == PARINI)) {
        report_error(ERROR_SINTACTICO, 201, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      vast_add_node("Condicion", NULL, current->linea);
      vast_start_children("Condicion");

      if (expresion(tokens) == -1) {
        report_error(ERROR_SINTACTICO, 208, current->linea, NULL);
        vast_end_children();
        vast_end_children();
        return -1;
      }

      vast_end_children(); // Fin Condicion

      current = ++(*tokens);
      if (!(es_token_pr(current) && current->id == PARFIN)) {
        report_error(ERROR_SINTACTICO, 202, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      current = ++(*tokens);
      if (!(es_token_pr(current) && current->id == COMINI)) {
        report_error(ERROR_SINTACTICO, 203, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      vast_add_node("BloqueSentencias", NULL, current->linea);
      vast_start_children("BloqueSentencias");

      current = ++(*tokens);
      if (sentenciaydeclaration_list(tokens, is_in_func, nivel + 1) == -1) {
        vast_end_children();
        vast_end_children();
        return -1;
      }

      vast_end_children(); // Fin BloqueSentencias

      current = *tokens;
      if (!(es_token_pr(current) && current->id == COMFIN)) {
        report_error(ERROR_SINTACTICO, 204, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      vast_end_children(); // Fin SentenciaIteracion
      current = ++(*tokens);
      continue;
    }

    // SentenciaRetorno
    if (es_token_pr(current) && current->id == RET) {
      if (!is_in_func) {
        report_error(ERROR_SINTACTICO, 212, current->linea, NULL);
        return -1;
      }

      trace_production(27); // CuerpoFunc -> SentenciaInFunc CuerpoFunc
      trace_production(31); // SentenciaInFunc -> SentenciaRetorno

      vast_add_node("SentenciaRetorno", NULL, current->linea);
      vast_start_children("SentenciaRetorno");

      current = ++(*tokens);
      if (es_token_pr(current) && current->id == PCOMA) {
        trace_production(44); // SentenciaRetorno -> return ;
        vast_end_children();
        current = ++(*tokens);
        continue;
      }

      trace_production(45); // SentenciaRetorno -> return Expresion ;
      current = --(*tokens);

      if (expresion(tokens) == -1) {
        report_error(ERROR_SINTACTICO, 208, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      current = ++(*tokens);
      if (!(es_token_pr(current) && current->id == PCOMA)) {
        report_error(ERROR_SINTACTICO, 200, current->linea, NULL);
        vast_end_children();
        return -1;
      }

      vast_end_children();
      current = ++(*tokens);
      continue;
    }

    // Fin de bloque
    if (es_token_pr(current) && current->id == COMFIN) {
      if (!nivel) {
        report_error(ERROR_SINTACTICO, 207, current->linea, "}");
        return -1;
      }
      if (is_in_func) {
        trace_production(28); // CuerpoFunc -> Lambda
      } else {
        trace_production(4); // SentenciayDeclaracionLista -> Lambda
      }
      return 0;
    }

    if (current->id == EOF) {
      if (!is_in_func) {
        trace_production(4); // SentenciayDeclaracionLista -> Lambda
      }
      return 0;
    }

    report_error(ERROR_SINTACTICO, 207, current->linea, NULL);
    return -1;
  }

  return 0;
}

int expresion(token **tokens) {
  trace_production(47); // Expresion -> Factor ExpresionResto
  int num_par = 0;
  token *current = ++(*tokens);
  vast_add_node("Expresion", NULL, current->linea);
  vast_start_children("Expresion");

  while (es_token_pr(current) && current->id == PARINI) {
    trace_production(46); // Expresion -> ( Expresion )
    num_par++;
    current = ++(*tokens);
  }

  if (es_factor(tokens) == -1) {
    vast_end_children();
    return -1;
  }

  current = ++(*tokens);

  while (es_token_pr(current) &&
         (current->id == EQ || current->id == SUM || current->id == NOT_T ||
          current->id == COMPEQ)) {

    trace_production(48); // ExpresionResto -> Operador Factor ExpresionResto

    // Operador
    const char *op_str = NULL;
    if (current->id == SUM) {
      trace_production(49); // Operador -> +
      op_str = "+";
    } else if (current->id == EQ) {
      trace_production(50); // Operador -> =
      op_str = "=";
    } else if (current->id == COMPEQ) {
      trace_production(51); // Operador -> ==
      op_str = "==";
    } /*else if (current->id == NOT_T) {
      trace_production(52); // Operador -> !
      op_str = "!";
    }*/

    vast_add_node("Operador", op_str, current->linea);

    current = ++(*tokens);
    if (es_factor(tokens) == -1) {
      vast_end_children();
      return -1;
    }
    current = ++(*tokens);
  }

  for (int i = 0; i < num_par; i++) {
    if (!(es_token_pr(current) && current->id == PARFIN)) {
      report_error(ERROR_SINTACTICO, 202, current->linea, NULL);
      vast_end_children();
      return -1;
    }
    current = ++(*tokens);
  }

  current = --(*tokens);

  vast_end_children();
  return 0;
}

int es_factor(token **tokens) {
  token *tok = *tokens;

  // NUMERO o CADENA
  if (es_token_literal(tok)) {
    if (tok->id == INT_L || tok->id == FLOAT_L) {
      trace_production(57); // Factor -> NUMERO
      char valor_str[64];
      if (tok->id == INT_L) {
        snprintf(valor_str, sizeof(valor_str), "%d", (int)tok->atrib.valor);
      } else {
        snprintf(valor_str, sizeof(valor_str), "%g", tok->atrib.valor);
      }
      vast_add_node("Factor", valor_str, tok->linea);
    } else {
      trace_production(58); // Factor -> CADENA
      vast_add_node("Factor", tok->atrib.cadena, tok->linea);
    }
    return 0;
  }

  // Preincremento: ++ ID
  if (es_token_pr(tok) && tok->id == AUTINCR) {
    trace_production(54); // Factor -> ++ ID

    vast_add_node("Factor", "++ID", tok->linea);
    vast_start_children("Factor");

    tok = ++(*tokens);
    if (!es_token_id(tok)) {
      report_error(ERROR_SINTACTICO, 206, tok->linea, NULL);
      vast_end_children();
      return -1;
    }

    vast_add_node("ID", tok->atrib.cadena, tok->linea);
    vast_end_children();
    return 0;
  }
  if (es_token_pr(tok) && tok->id == NOT_T) {
    trace_production(52); // Factor -> ! ID

    vast_add_node("Factor", "! ID", tok->linea);
    vast_start_children("Factor");

    tok = ++(*tokens);
    if (!es_token_id(tok)) {
      report_error(ERROR_SINTACTICO, 206, tok->linea, NULL);
      vast_end_children();
      return -1;
    }

    vast_add_node("ID", tok->atrib.cadena, tok->linea);
    vast_end_children();
    return 0;
  }
  // ID, ID++, o ID(args)
  if (es_token_id(tok)) {
    char *id_name = tok->atrib.cadena;
    tok = ++(*tokens);

    // Postincremento: ID ++
    if (es_token_pr(tok) && tok->id == AUTINCR) {
      trace_production(53); // Factor -> ID ++

      vast_add_node("Factor", "ID++", tok->linea);
      vast_start_children("Factor");
      vast_add_node("ID", id_name, tok->linea);
      vast_end_children();
      return 0;
    }

    // Llamada: ID ( args )
    if (es_token_pr(tok) && tok->id == PARINI) {
      trace_production(56); // Factor -> ID ( Argumentos )

      vast_add_node("Llamada", id_name, tok->linea);
      vast_start_children("Llamada");

      tok = ++(*tokens);

      // Sin argumentos
      if (es_token_pr(tok) && tok->id == PARFIN) {
        vast_add_node("Argumentos", "void", tok->linea);
        vast_end_children();
        return 0;
      }

      // Con argumentos
      vast_add_node("Argumentos", NULL, tok->linea);
      vast_start_children("Argumentos");

      trace_production(59); // Argumentos -> Expresion ArgumentosResto

      tok = --(*tokens);

      if (expresion(tokens) == -1) {
        vast_end_children();
        vast_end_children();
        return -1;
      }

      tok = ++(*tokens);
      while (es_token_pr(tok) && tok->id == COMA) {
        trace_production(60); // ArgumentosResto -> , Expresion ArgumentosResto

        if (expresion(tokens) == -1) {
          vast_end_children();
          vast_end_children();
          return -1;
        }
        tok = ++(*tokens);
      }

      if (!(es_token_pr(tok) && tok->id == PARFIN)) {
        report_error(ERROR_SINTACTICO, 202, tok->linea, NULL);
        vast_end_children();
        vast_end_children();
        return -1;
      }

      trace_production(61); // ArgumentosResto -> Lambda

      vast_end_children(); // Fin Argumentos
      vast_end_children(); // Fin Llamada
      return 0;
    }

    // Solo ID
    trace_production(55); // Factor -> ID
    vast_add_node("Factor", id_name, tok->linea);
    tok = --(*tokens);
    return 0;
  }

  report_error(ERROR_SINTACTICO, 208, tok->linea, NULL);
  return -1;
}
