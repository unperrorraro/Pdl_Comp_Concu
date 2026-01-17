#include <stdio.h>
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
    printf("[TRAZA] Producción: %d   ", prod_number);
    printf("%s\n", get_production_string(prod_number));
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

  // SentenciayDeclaracionLista (2-4)
  if (strcmp(production_name, "SentenciayDeclaracionLista -> Declaracion "
                              "SentenciayDeclaracionLista") == 0)
    return 2;
  if (strcmp(production_name, "SentenciayDeclaracionLista -> Sentencia "
                              "SentenciayDeclaracionLista") == 0)
    return 3;
  if (strcmp(production_name, "SentenciayDeclaracionLista -> Lambda") == 0)
    return 4;

  // Declaracion (5-6)
  if (strcmp(production_name, "Declaracion -> VarDeclaracion") == 0)
    return 5;
  if (strcmp(production_name, "Declaracion -> FunDeclaracion") == 0)
    return 6;

  // Sentencia (7-12) - Ahora empiezan en 7
  if (strcmp(production_name, "Sentencia -> SentenciaSeleccion") == 0)
    return 7;
  if (strcmp(production_name, "Sentencia -> SentenciaIteracion") == 0)
    return 8;
  if (strcmp(production_name, "Sentencia -> ExpresionSentencia") == 0)
    return 9;
  if (strcmp(production_name, "Sentencia -> SentenciaEscribir") == 0)
    return 10;
  if (strcmp(production_name, "Sentencia -> SentenciaLeer") == 0)
    return 11;

  // VarDeclaracion (12)
  if (strcmp(production_name, "VarDeclaracion -> let TipoVar ID ;") == 0)
    return 12;

  // FunDeclaracion (13)
  if (strcmp(production_name, "FunDeclaracion -> function TipoFunc ID ( "
                              "Parametros ) { CuerpoFunc }") == 0)
    return 13;

  // TipoVar (14-17)
  if (strcmp(production_name, "TipoVar -> int") == 0)
    return 14;
  if (strcmp(production_name, "TipoVar -> float") == 0)
    return 15;
  if (strcmp(production_name, "TipoVar -> boolean") == 0)
    return 16;
  if (strcmp(production_name, "TipoVar -> string") == 0)
    return 17;

  // TipoFunc (18-19)
  if (strcmp(production_name, "TipoFunc -> TipoVar") == 0)
    return 18;
  if (strcmp(production_name, "TipoFunc -> void") == 0)
    return 19;

  // Parametros (20-21)
  if (strcmp(production_name, "Parametros -> void") == 0)
    return 20;
  if (strcmp(production_name, "Parametros -> Parametro-aux") == 0)
    return 21;

  // Parametro-aux (22-24)
  if (strcmp(production_name,
             "Parametro-aux -> Parametro Parametro-auxResto") == 0)
    return 22;
  if (strcmp(production_name,
             "Parametro-auxResto -> , Parametro Parametro-auxResto") == 0)
    return 23;
  if (strcmp(production_name, "Parametro-auxResto -> Lambda") == 0)
    return 24;

  // Parametro (25)
  if (strcmp(production_name, "Parametro -> TipoVar ID") == 0)
    return 25;

  // CuerpoFunc (26-28)
  if (strcmp(production_name, "CuerpoFunc -> VarDeclaracion CuerpoFunc") == 0)
    return 26;
  if (strcmp(production_name, "CuerpoFunc -> SentenciaInFunc CuerpoFunc") == 0)
    return 27;
  if (strcmp(production_name, "CuerpoFunc -> Lambda") == 0)
    return 28;

  // SentenciaInFunc (29-33)
  if (strcmp(production_name, "SentenciaInFunc -> SentenciaSeleccionInFunc") ==
      0)
    return 29;
  if (strcmp(production_name, "SentenciaInFunc -> SentenciaIteracionInFunc") ==
      0)
    return 30;
  if (strcmp(production_name, "SentenciaInFunc -> SentenciaRetorno") == 0)
    return 31;
  if (strcmp(production_name, "SentenciaInFunc -> ExpresionSentencia") == 0)
    return 32;
  if (strcmp(production_name, "SentenciaInFunc -> SentenciaEscribir") == 0)
    return 33;
  if (strcmp(production_name, "SentenciaInFunc -> SentenciaLeer") == 0)
    return 34;

  // SentenciaSeleccion (35)
  if (strcmp(production_name, "SentenciaSeleccion -> if ( Expresion ) { "
                              "SentenciayDeclaracionLista }") == 0)
    return 35;

  // SentenciaIteracion (36-37)
  if (strcmp(production_name,
             "SentenciaIteracion -> do { SentenciayDeclaracionLista } while ( "
             "Expresion ) ;") == 0)
    return 36;
  if (strcmp(production_name, "SentenciaIteracion -> while ( Expresion ) { "
                              "SentenciayDeclaracionLista }") == 0)
    return 37;

  // SentenciaSeleccionInFunc (38)
  if (strcmp(production_name,
             "SentenciaSeleccionInFunc -> if ( Expresion ) { CuerpoFunc }") ==
      0)
    return 38;

  // SentenciaIteracionInFunc (39-40)
  if (strcmp(production_name, "SentenciaIteracionInFunc -> do { CuerpoFunc } "
                              "while ( Expresion ) ;") == 0)
    return 39;
  if (strcmp(
          production_name,
          "SentenciaIteracionInFunc -> while ( Expresion ) { CuerpoFunc }") ==
      0)
    return 40;

  // SentenciaLeer (41)
  if (strcmp(production_name, "SentenciaLeer -> read ID ;") == 0)
    return 41;

  // SentenciaEscribir (42)
  if (strcmp(production_name, "SentenciaEscribir -> write Expresion ;") == 0)
    return 42;

  // ExpresionSentencia (43)
  if (strcmp(production_name, "ExpresionSentencia -> Expresion ;") == 0)
    return 43;

  // SentenciaRetorno (44-45)
  if (strcmp(production_name, "SentenciaRetorno -> return ;") == 0)
    return 44;
  if (strcmp(production_name, "SentenciaRetorno -> return Expresion ;") == 0)
    return 45;

  // Expresion (46-48)
  if (strcmp(production_name, "Expresion -> ( Expresion )") == 0)
    return 46;
  if (strcmp(production_name, "Expresion -> Factor ExpresionResto") == 0)
    return 47;
  if (strcmp(production_name,
             "ExpresionResto -> Operador Factor ExpresionResto") == 0)
    return 48;

  // Operador (49-52)
  if (strcmp(production_name, "Operador -> +") == 0)
    return 49;
  if (strcmp(production_name, "Operador -> =") == 0)
    return 50;
  if (strcmp(production_name, "Operador -> ==") == 0)
    return 51;
  if (strcmp(production_name, "Factor -> ! ID") == 0)
    return 52;

  // Factor (53-58)
  if (strcmp(production_name, "Factor -> ID ++") == 0)
    return 53;
  if (strcmp(production_name, "Factor -> ++ ID") == 0)
    return 54;
  if (strcmp(production_name, "Factor -> ID") == 0)
    return 55;
  if (strcmp(production_name, "Factor -> ID ( Argumentos )") == 0)
    return 56;
  if (strcmp(production_name, "Factor -> NUMERO") == 0)
    return 57;
  if (strcmp(production_name, "Factor -> CADENA") == 0)
    return 58;

  // Argumentos (59-61)
  if (strcmp(production_name, "Argumentos -> Expresion ArgumentosResto") == 0)
    return 59;
  if (strcmp(production_name,
             "ArgumentosResto -> , Expresion ArgumentosResto") == 0)
    return 60;
  if (strcmp(production_name, "ArgumentosResto -> Lambda") == 0)
    return 61;
  if (strcmp(production_name, "Factor -> ( Expresion )") == 0)
    return 62;

  return 0;
}
const char *get_production_string(int production_number) {
  switch (production_number) {
  case 1:
    return "Programa -> SentenciayDeclaracionLista";

  case 2:
    return "SentenciayDeclaracionLista -> Declaracion "
           "SentenciayDeclaracionLista";
  case 3:
    return "SentenciayDeclaracionLista -> Sentencia SentenciayDeclaracionLista";
  case 4:
    return "SentenciayDeclaracionLista -> Lambda";

  case 5:
    return "Declaracion -> VarDeclaracion";
  case 6:
    return "Declaracion -> FunDeclaracion";

  case 7:
    return "Sentencia -> SentenciaSeleccion";
  case 8:
    return "Sentencia -> SentenciaIteracion";
  case 9:
    return "Sentencia -> ExpresionSentencia";
  case 10:
    return "Sentencia -> SentenciaEscribir";
  case 11:
    return "Sentencia -> SentenciaLeer";

  case 12:
    return "VarDeclaracion -> let TipoVar ID ;";

  case 13:
    return "FunDeclaracion -> function TipoFunc ID ( Parametros ) { CuerpoFunc "
           "}";

  case 14:
    return "TipoVar -> int";
  case 15:
    return "TipoVar -> float";
  case 16:
    return "TipoVar -> boolean";
  case 17:
    return "TipoVar -> string";

  case 18:
    return "TipoFunc -> TipoVar";
  case 19:
    return "TipoFunc -> void";

  case 20:
    return "Parametros -> void";
  case 21:
    return "Parametros -> Parametro-aux";

  case 22:
    return "Parametro-aux -> Parametro Parametro-auxResto";
  case 23:
    return "Parametro-auxResto -> , Parametro Parametro-auxResto";
  case 24:
    return "Parametro-auxResto -> Lambda";

  case 25:
    return "Parametro -> TipoVar ID";

  case 26:
    return "CuerpoFunc -> VarDeclaracion CuerpoFunc";
  case 27:
    return "CuerpoFunc -> SentenciaInFunc CuerpoFunc";
  case 28:
    return "CuerpoFunc -> Lambda";

  case 29:
    return "SentenciaInFunc -> SentenciaSeleccionInFunc";
  case 30:
    return "SentenciaInFunc -> SentenciaIteracionInFunc";
  case 31:
    return "SentenciaInFunc -> SentenciaRetorno";
  case 32:
    return "SentenciaInFunc -> ExpresionSentencia";
  case 33:
    return "SentenciaInFunc -> SentenciaEscribir";
  case 34:
    return "SentenciaInFunc -> SentenciaLeer";

  case 35:
    return "SentenciaSeleccion -> if ( Expresion ) { "
           "SentenciayDeclaracionLista }";

  case 36:
    return "SentenciaIteracion -> do { SentenciayDeclaracionLista } while ( "
           "Expresion ) ;";
  case 37:
    return "SentenciaIteracion -> while ( Expresion ) { "
           "SentenciayDeclaracionLista }";

  case 38:
    return "SentenciaSeleccionInFunc -> if ( Expresion ) { CuerpoFunc }";

  case 39:
    return "SentenciaIteracionInFunc -> do { CuerpoFunc } while ( Expresion ) "
           ";";
  case 40:
    return "SentenciaIteracionInFunc -> while ( Expresion ) { CuerpoFunc }";

  case 41:
    return "SentenciaLeer -> read ID ;";

  case 42:
    return "SentenciaEscribir -> write Expresion ;";

  case 43:
    return "ExpresionSentencia -> Expresion ;";

  case 44:
    return "SentenciaRetorno -> return ;";
  case 45:
    return "SentenciaRetorno -> return Expresion ;";

  case 46:
    return "Expresion -> ( Expresion )";
  case 47:
    return "Expresion -> Factor ExpresionResto";
  case 48:
    return "ExpresionResto -> Operador Factor ExpresionResto";

  case 49:
    return "Operador -> +";
  case 50:
    return "Operador -> =";
  case 51:
    return "Operador -> ==";
  case 52:
    return "Factor -> ! ID";

  case 53:
    return "Factor -> ID ++";
  case 54:
    return "Factor -> ++ ID";
  case 55:
    return "Factor -> ID";
  case 56:
    return "Factor -> ID ( Argumentos )";
  case 57:
    return "Factor -> NUMERO";
  case 58:
    return "Factor -> CADENA";

  case 59:
    return "Argumentos -> Expresion ArgumentosResto";
  case 60:
    return "ArgumentosResto -> , Expresion ArgumentosResto";
  case 61:
    return "ArgumentosResto -> Lambda";

  case 62:
    return "Factor -> ( Expresion )";

  default:
    return "Producción desconocida";
  }
}
