#define _POSIX_C_SOURCE 200809L
#include "trace_manager.h"
#include <string.h>

static FILE *trace_file = NULL;

void init_trace_system(const char *filename) {
  trace_file = fopen(filename, "w");
  if (trace_file) {
    fprintf(trace_file, "Des ");
    printf("Sistema de trazas inicializado: %s\n", filename);
  } else {
    printf("Error: No se pudo crear archivo de traza %s\n", filename);
  }
}

void trace_production(int prod_number) {
  if (trace_file && prod_number > 0) {
    fprintf(trace_file, "%d ", prod_number);
    printf("[TRAZA] Producción: %d\n", prod_number);
  }
}

void close_trace_system() {
  if (trace_file) {
    fprintf(trace_file, "\n");
    fclose(trace_file);
    trace_file = NULL;
    printf("Sistema de trazas finalizado\n");
  }
}

int get_production_number(const char *production_name) {
  // Programa (1)
  if (strcmp(production_name, "Programa -> SentenciayDeclaracionLista") == 0)
    return 1;

  // SentenciayDeclaracionLista (2-5)
  if (strcmp(production_name, "SentenciayDeclaracionLista -> Declaracion "
                              "SentenciayDeclaracionLista") == 0)
    return 2;
  if (strcmp(production_name, "SentenciayDeclaracionLista -> Sentencia "
                              "SentenciayDeclaracionLista") == 0)
    return 3;
  if (strcmp(production_name, "SentenciayDeclaracionLista -> Declaracion") == 0)
    return 4;
  if (strcmp(production_name, "SentenciayDeclaracionLista -> Sentencia") == 0)
    return 5;

  // Declaracion (6-7)
  if (strcmp(production_name, "Declaracion -> VarDeclaracion") == 0)
    return 6;
  if (strcmp(production_name, "Declaracion -> FunDeclaracion") == 0)
    return 7;

  // Sentencia (8-12)
  if (strcmp(production_name, "Sentencia -> SentenciaSeleccion") == 0)
    return 8;
  if (strcmp(production_name, "Sentencia -> SentenciaIteracion") == 0)
    return 9;
  if (strcmp(production_name, "Sentencia -> ExpresionSentencia") == 0)
    return 10;
  if (strcmp(production_name, "Sentencia -> SentenciaEscribir") == 0)
    return 11;
  if (strcmp(production_name, "Sentencia -> SentenciaLeer") == 0)
    return 12;

  // VarDeclaracion (13)
  if (strcmp(production_name, "VarDeclaracion -> let TipoVar ID ;") == 0)
    return 13;

  // FunDeclaracion (14)
  if (strcmp(production_name, "FunDeclaracion -> function TipoFunc ID ( "
                              "Parametros ) { CuerpoFunc }") == 0)
    return 14;

  // TipoVar (15-18)
  if (strcmp(production_name, "TipoVar -> int") == 0)
    return 15;
  if (strcmp(production_name, "TipoVar -> float") == 0)
    return 16;
  if (strcmp(production_name, "TipoVar -> boolean") == 0)
    return 17;
  if (strcmp(production_name, "TipoVar -> string") == 0)
    return 18;

  // TipoFunc (19-20)
  if (strcmp(production_name, "TipoFunc -> TipoVar") == 0)
    return 19;
  if (strcmp(production_name, "TipoFunc -> void") == 0)
    return 20;

  // Parametros (21-22)
  if (strcmp(production_name, "Parametros -> void") == 0)
    return 21;
  if (strcmp(production_name, "Parametros -> Parametro-aux") == 0)
    return 22;

  // Parametro-aux (23-24)
  if (strcmp(production_name, "Parametro-aux -> Parametro , Parametro-aux") ==
      0)
    return 23;
  if (strcmp(production_name, "Parametro-aux -> Parametro") == 0)
    return 24;

  // Parametro (25)
  if (strcmp(production_name, "Parametro -> TipoVar ID") == 0)
    return 25;

  // CuerpoFunc (26)
  if (strcmp(production_name,
             "CuerpoFunc -> SentenciayDeclaracionInFuncLista") == 0)
    return 26;

  // SentenciayDeclaracionInFuncLista (27-30)
  if (strcmp(production_name,
             "SentenciayDeclaracionInFuncLista -> VarDeclaracion "
             "SentenciayDeclaracionInFuncLista") == 0)
    return 27;
  if (strcmp(production_name,
             "SentenciayDeclaracionInFuncLista -> SentenciaInFunc "
             "SentenciayDeclaracionInFuncLista") == 0)
    return 28;
  if (strcmp(production_name,
             "SentenciayDeclaracionInFuncLista -> SentenciaInFunc") == 0)
    return 29;
  if (strcmp(production_name,
             "SentenciayDeclaracionInFuncLista -> VarDeclaracion") == 0)
    return 30;

  // SentenciaInFunc (31-32)
  if (strcmp(production_name, "SentenciaInFunc -> Sentencia") == 0)
    return 31;
  if (strcmp(production_name, "SentenciaInFunc -> SentenciaRetorno") == 0)
    return 32;

  // SentenciaSeleccion (33)
  if (strcmp(production_name, "SentenciaSeleccion -> if ( Expresion ) { "
                              "SentenciayDeclaracionLista }") == 0)
    return 33;

  // SentenciaIteracion (34-35)
  if (strcmp(production_name,
             "SentenciaIteracion -> do { SentenciayDeclaracionLista } while ( "
             "Expresion ) ;") == 0)
    return 34;
  if (strcmp(production_name, "SentenciaIteracion -> while ( Expresion ) { "
                              "SentenciayDeclaracionLista }") == 0)
    return 35;

  // SentenciaLeer (36)
  if (strcmp(production_name, "SentenciaLeer -> read ID ;") == 0)
    return 36;

  // SentenciaEscribir (37)
  if (strcmp(production_name, "SentenciaEscribir -> write Expresion ;") == 0)
    return 37;

  // ExpresionSentencia (38)
  if (strcmp(production_name, "ExpresionSentencia -> Expresion ;") == 0)
    return 38;

  // SentenciaRetorno (39-40)
  if (strcmp(production_name, "SentenciaRetorno -> return ;") == 0)
    return 39;
  if (strcmp(production_name, "SentenciaRetorno -> return Expresion ;") == 0)
    return 40;

  // Expresion (41-43)
  if (strcmp(production_name, "Expresion -> ( Expresion )") == 0)
    return 41;
  if (strcmp(production_name, "Expresion -> Expresion Operador Factor") == 0)
    return 42;
  if (strcmp(production_name, "Expresion -> Factor") == 0)
    return 43;

  // Operador (44-47)
  if (strcmp(production_name, "Operador -> +") == 0)
    return 44;
  if (strcmp(production_name, "Operador -> =") == 0)
    return 45;
  if (strcmp(production_name, "Operador -> ==") == 0)
    return 46;
  if (strcmp(production_name, "Operador -> !") == 0)
    return 47;

  // Factor (48-53)
  if (strcmp(production_name, "Factor -> ID ++") == 0)
    return 48;
  if (strcmp(production_name, "Factor -> ++ ID") == 0)
    return 49;
  if (strcmp(production_name, "Factor -> ID") == 0)
    return 50;
  if (strcmp(production_name, "Factor -> ID ( Argumentos )") == 0)
    return 51;
  if (strcmp(production_name, "Factor -> NUMERO") == 0)
    return 52;
  if (strcmp(production_name, "Factor -> CADENA") == 0)
    return 53;

  // Argumentos (54-55)
  if (strcmp(production_name, "Argumentos -> Expresion") == 0)
    return 54;
  if (strcmp(production_name, "Argumentos -> Argumentos , Expresion") == 0)
    return 55;

  return 0;
}
