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
    // También mostrar en consola para depuración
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

// Mapeo de producciones a números (según gramatica.txt)
int get_production_number(const char *production_name) {
  // Programa (1-1)
  if (strcmp(production_name, "Programa -> DeclaracionLista") == 0)
    return 1;

  // DeclaracionLista (2-3)
  if (strcmp(production_name,
             "DeclaracionLista -> Declaracion DeclaracionLista") == 0)
    return 2;
  if (strcmp(production_name, "DeclaracionLista -> Lambda") == 0)
    return 3;

  // Declaracion (4-5)
  if (strcmp(production_name, "Declaracion -> VarDeclaracion") == 0)
    return 4;
  if (strcmp(production_name, "Declaracion -> FunDeclaracion") == 0)
    return 5;

  // VarDeclaracion (6)
  if (strcmp(production_name, "VarDeclaracion -> let Tipo ID ;") == 0)
    return 6;

  // FunDeclaracion (7)
  if (strcmp(production_name, "FunDeclaracion -> function Tipo ID ( Parametros "
                              ") SentenciaCompuesta") == 0)
    return 7;

  // Tipo (8-12)
  if (strcmp(production_name, "Tipo -> int") == 0)
    return 8;
  if (strcmp(production_name, "Tipo -> float") == 0)
    return 9;
  if (strcmp(production_name, "Tipo -> boolean") == 0)
    return 10;
  if (strcmp(production_name, "Tipo -> string") == 0)
    return 11;
  if (strcmp(production_name, "Tipo -> void") == 0)
    return 12;

  // Parametros (13-15)
  if (strcmp(production_name, "Parametros -> ListaParametros") == 0)
    return 13;
  if (strcmp(production_name, "Parametros -> void") == 0)
    return 14;
  if (strcmp(production_name, "Parametros -> Lambda") == 0)
    return 15;

  // ListaParametros (16-17)
  if (strcmp(production_name, "ListaParametros -> Parametro") == 0)
    return 16;
  if (strcmp(production_name,
             "ListaParametros -> Parametro , ListaParametros") == 0)
    return 17;

  // Parametro (18)
  if (strcmp(production_name, "Parametro -> Tipo ID") == 0)
    return 18;

  // SentenciaCompuesta (19)
  if (strcmp(
          production_name,
          "SentenciaCompuesta -> { DeclaracionesLocales ListaSentencias }") ==
      0)
    return 19;

  // DeclaracionesLocales (20-21)
  if (strcmp(production_name, "DeclaracionesLocales -> Lambda") == 0)
    return 20;
  if (strcmp(production_name,
             "DeclaracionesLocales -> VarDeclaracion DeclaracionesLocales") ==
      0)
    return 21;

  // ListaSentencias (22-23)
  if (strcmp(production_name, "ListaSentencias -> Lambda") == 0)
    return 22;
  if (strcmp(production_name, "ListaSentencias -> Sentencia ListaSentencias") ==
      0)
    return 23;

  // Sentencia (24-28)
  if (strcmp(production_name, "Sentencia -> ExpresionSentencia") == 0)
    return 24;
  if (strcmp(production_name, "Sentencia -> SentenciaCompuesta") == 0)
    return 25;
  if (strcmp(production_name, "Sentencia -> SentenciaSeleccion") == 0)
    return 26;
  if (strcmp(production_name, "Sentencia -> SentenciaIteracion") == 0)
    return 27;
  if (strcmp(production_name, "Sentencia -> SentenciaRetorno") == 0)
    return 28;
  if (strcmp(production_name, "Sentencia -> SentenciaEscribir") == 0)
    return 54;

  // ExpresionSentencia (29-30)
  if (strcmp(production_name, "ExpresionSentencia -> Expresion ;") == 0)
    return 29;
  if (strcmp(production_name, "ExpresionSentencia -> ;") == 0)
    return 30;

  // SentenciaSeleccion (31-32)
  if (strcmp(production_name,
             "SentenciaSeleccion -> if ( Expresion ) Sentencia") == 0)
    return 31;
  if (strcmp(
          production_name,
          "SentenciaSeleccion -> if ( Expresion ) Sentencia else Sentencia") ==
      0)
    return 32;

  // SentenciaIteracion (33)
  if (strcmp(production_name,
             "SentenciaIteracion -> while ( Expresion ) Sentencia") == 0)
    return 33;

  // SentenciaRetorno (34-35)
  if (strcmp(production_name, "SentenciaRetorno -> return ;") == 0)
    return 34;
  if (strcmp(production_name, "SentenciaRetorno -> return Expresion ;") == 0)
    return 35;

  if (strcmp(production_name, "SentenciaEscribir -> write Expresion ;") == 0)
    return 55;

  // Expresion (36-37)
  if (strcmp(production_name, "Expresion -> ID = Expresion") == 0)
    return 36;
  if (strcmp(production_name, "Expresion -> ExpresionSimple") == 0)
    return 37;

  // ExpresionSimple (38-40)
  if (strcmp(production_name, "ExpresionSimple -> ExpresionAditiva") == 0)
    return 38;
  if (strcmp(production_name,
             "ExpresionSimple -> ExpresionAditiva == ExpresionAditiva") == 0)
    return 39;
  if (strcmp(production_name,
             "ExpresionSimple -> ExpresionAditiva != ExpresionAditiva") == 0)
    return 40;

  // ExpresionAditiva (41-42)
  if (strcmp(production_name, "ExpresionAditiva -> Termino") == 0)
    return 41;
  if (strcmp(production_name,
             "ExpresionAditiva -> ExpresionAditiva + Termino") == 0)
    return 42;

  // Termino (43)
  if (strcmp(production_name, "Termino -> Factor") == 0)
    return 43;

  // Factor (44-48)
  if (strcmp(production_name, "Factor -> ( Expresion )") == 0)
    return 44;
  if (strcmp(production_name, "Factor -> ID") == 0)
    return 45;
  if (strcmp(production_name, "Factor -> ID ( Argumentos )") == 0)
    return 46;
  if (strcmp(production_name, "Factor -> NUMERO") == 0)
    return 47;
  if (strcmp(production_name, "Factor -> CADENA") == 0)
    return 48;

  // Llamada (49)
  if (strcmp(production_name, "Llamada -> ID ( Argumentos )") == 0)
    return 49;

  // Argumentos (50-51)
  if (strcmp(production_name, "Argumentos -> ListaArgumentos") == 0)
    return 50;
  if (strcmp(production_name, "Argumentos -> Lambda") == 0)
    return 51;

  // ListaArgumentos (52-53)
  if (strcmp(production_name, "ListaArgumentos -> Expresion") == 0)
    return 52;
  if (strcmp(production_name,
             "ListaArgumentos -> Expresion , ListaArgumentos") == 0)
    return 53;

  return 0; // Producción no encontrada
}
