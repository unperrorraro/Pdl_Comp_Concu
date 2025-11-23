
#include "estados.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>


struct simbolo;

typedef struct tabla {

  char *nombre;
  struct simbolo **simbolos;
  struct simbolo **hash_symbols;
  int tamano;
  int* hash_ptr;
  int tamano_hash;
} tabla;


typedef struct simbolo {

  char *lexema;
  pal_res tipo;

  int num_param;
  pal_res *tipo_param;

  pal_res tipo_dev;
  tabla *puntero_tabla;
  struct simbolo *siguiente;

}simbolo;

int insertarOrdenado(int **arr, int *size, int valor) ;
int estaEnArray(int *arr, int size, int valor);

void liberar_simbolo(simbolo* s); 
void liberar_tabla(tabla* T);

tabla *create_table(char* nom);
simbolo*  add_var(tabla *T,  token Id,token var);
simbolo*  add_func(tabla *T, token Id, token var) ;

void formatear_tabla2(tabla *T);

tabla* procesar_tokens(token* test_tokens, int num_tokens);
