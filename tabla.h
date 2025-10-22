#include "parser.h"
#include <stdio.h>
#include <stdlib.h>
typedef struct simbolo func, var;

typedef struct tabla {

  chat *nombre;
  simbolo *simbolos;
  int tamaño;
} tabla;

struct simbolo {

  char *lexema;
  int tipo;
:
  int num_param;
  int *tipo_param;
  int *modo_paso;
  int tipo_dev;
  tabla *puntero_tabla;

  simbolo *siguiente;
};

int add_var(tabla *T, token tok);

/* TODO:  int add_funtion(tabla* T,token tok);*/

tabla *create_table(char* nom);

FILE *tabla_archivo(tabla T);
