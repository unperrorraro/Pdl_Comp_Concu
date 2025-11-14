#include "tabla.h"
#include <stdio.h>
#include <string.h>

void liberar_simbolo(simbolo* s) {
    if (!s) return;
    
    // Liberar el lexema
    if (s->lexema) {
        free(s->lexema);
        s->lexema = NULL;
    }
    
    // Liberar el array de tipos de parámetros
    if (s->tipo_param) {
        free(s->tipo_param);
        s->tipo_param = NULL;
    }
    
    // Si es una función, liberar su tabla local recursivamente
    if (s->tipo == FUNCT && s->puntero_tabla) {
        liberar_tabla(s->puntero_tabla);
        s->puntero_tabla = NULL;
    }
    
    // NO liberamos s->siguiente aquí porque lo manejaremos en liberar_tabla
}

/**
 * Libera toda la memoria de una tabla de símbolos
 * incluyendo todas sus tablas locales (recursivamente)
 * 
 * @param T Puntero a la tabla a liberar
 */
void liberar_tabla(tabla* T) {
    if (!T) return;
    
    int i;
    
    // Liberar el nombre de la tabla
    if (T->nombre) {
        free(T->nombre);
        T->nombre = NULL;
    }
    
    // Liberar todos los símbolos del array principal
    if (T->simbolos) {
        for (i = 0; i < T->tamano; i++) {
            if (T->simbolos[i]) {
                liberar_simbolo(T->simbolos[i]);
                free(T->simbolos[i]);
                T->simbolos[i] = NULL;
            }
        }
        free(T->simbolos);
        T->simbolos = NULL;
    }
    
    // Liberar el array de hash_symbols
    // NOTA: No liberamos los símbolos apuntados porque ya se liberaron arriba
    if (T->hash_symbols) {
        free(T->hash_symbols);
        T->hash_symbols = NULL;
    }
    
    // Liberar el array de hash_ptr
    if (T->hash_ptr) {
        free(T->hash_ptr);
        T->hash_ptr = NULL;
    }
    
    // Finalmente liberar la tabla misma
    free(T);
}


int insertarOrdenado(int **arr, int *size, int valor) {

    
    int left = 0, right = *size - 1, mid,i;

    /* Buscamos la posición usando búsqueda binaria*/
    while (left <= right) {
        mid = left + (right - left) / 2;
        if ((*arr)[mid] < valor)
            left = mid + 1;
        else
            right = mid - 1;
    }

    /* Redimensionamos el array*/
    *arr = realloc(*arr, (*size + 1) * sizeof(int));
    if (!*arr ) {
        perror("Error realloc");
        return -1 ;}


    /*Desplazamos los elementos a la derecha*/
    for ( i = *size; i > left; i--) {
        (*arr)[i] = (*arr)[i - 1];
    }

    /* Insertamos el valor*/
    (*arr)[left] = valor;
    (*size)++;
    return left;
}

int estaEnArray(int *arr, int size, int valor) {
    int left = 0, right = size - 1, mid;

    while (left <= right) {
        mid = left + (right - left) / 2;
        if (arr[mid] == valor)
            return mid;     
        else if (arr[mid] < valor)
            left = mid + 1;
        else
            right = mid - 1;
    }

    return -1; 
}


tabla *create_table(char* nom){

  tabla* T = malloc(sizeof(tabla));
    if (!T) return 0;

  T->nombre = strdup(nom);

  if (!T->nombre) {
        free(T);
        return 0;
  }
    
  T->simbolos = NULL;

 
  T->hash_symbols = NULL;

  T->hash_ptr = NULL;

 
  T->tamano_hash = 0;
  T->tamano = 0;
    return T;

}



simbolo* add_var(tabla *T,  token Id,token var){

 int hash ,idx,pos;

  simbolo** temp;
  simbolo* aux;
  simbolo* last;
  simbolo** temp_2;

  

  aux = malloc(sizeof(simbolo));
  if(!aux){
    return NULL;

  }
  aux->lexema =strdup(Id.id.cadena);
    if(!aux->lexema) {free(aux);return NULL;}

  
  

  aux->tipo = var.id.palabra_Res;
  aux->siguiente = NULL;
  aux->num_param = 0;       
  aux->tipo_param = NULL;
  aux->tipo_dev = VD;      
  aux->puntero_tabla = NULL; 

  temp = realloc(T->simbolos, (T->tamano + 1) * sizeof(simbolo*));
     if(!temp){
      free(aux->lexema);
    free(aux);
    return NULL;}


  T -> simbolos = temp;
  T->simbolos[(T -> tamano) ] = aux;
  T -> tamano ++;

  hash = Id.atrib.valor;
  idx = estaEnArray(T->hash_ptr, T->tamano_hash, hash);

 
  if(idx > -1){
 
        
        last = T->hash_symbols[idx];
        while (last->siguiente != NULL) last = last->siguiente;
        last->siguiente = aux;
     } 


    
  else {
       
        /* Nuevo hash: insertarlo en orden*/
        pos = insertarOrdenado(&(T->hash_ptr), &(T->tamano_hash), hash);

        /*Reasignar hash_symbols para mantener sincronía con hash_ptr*/
        
        temp_2 = realloc(T->hash_symbols, (T->tamano_hash) * sizeof(simbolo*));
        if (!temp_2) {
            free(aux->lexema);
            free(aux);
            return NULL;
        }
        T->hash_symbols = temp_2;

        /* Desplazar elementos hacia la derecha */
        for ( int i = T->tamano_hash -1; i > pos; i--) {
            (T->hash_symbols)[i] = (T->hash_symbols)[i - 1];
        }

        /* Insertar en la posición correcta */
        T->hash_symbols[pos] = aux;
    
    } 

  return  T->simbolos[(T -> tamano -1)];

 
  

 
}



 simbolo* add_func(tabla *T, token Id, token var) {

  int hash,idx,pos;
  simbolo** temp;
  simbolo* aux;
  simbolo** temp_2;
  simbolo* last;



 

    
    aux = malloc(sizeof(simbolo));
     if(!aux){
      return NULL;

    }

    aux->lexema = strdup(Id.id.cadena);
    if (!aux->lexema) { free(aux); return NULL; }

    aux->tipo = FUNCT;
    aux->siguiente = NULL;
    aux->num_param = 0;      
    aux->tipo_param = NULL;
    aux->tipo_dev = var.id.palabra_Res;       
    aux->puntero_tabla = create_table(Id.id.cadena); 


    if (!aux->puntero_tabla) {
        free(aux->lexema);
        free(aux);
        return NULL;
    }
  temp = realloc(T->simbolos, (T->tamano + 1) * sizeof(simbolo*));

  if(!temp){ return NULL;}
  T->simbolos = temp;
  T->simbolos[(T -> tamano) ] = aux;
  T -> tamano ++;

     hash = Id.atrib.valor;
     idx = estaEnArray(T->hash_ptr, T->tamano_hash, hash);

    if(idx > -1){
        if (!T->hash_symbols[idx]) {
            T->hash_symbols[idx] = aux;
        } else {
           
            last = T->hash_symbols[idx];
            while(last->siguiente) last = last->siguiente;
            last->siguiente = aux;
        }
    } else {
        pos = insertarOrdenado(&(T->hash_ptr), &(T->tamano_hash), hash);
        
        temp_2 = realloc(T->hash_symbols, T->tamano_hash * sizeof(simbolo*));
        if (!temp_2) {
            free(aux->lexema);
            free(aux->puntero_tabla);
            free(aux);
            return 0;
        }
        T->hash_symbols = temp_2;

        /* Desplazar elementos hacia la derecha */
        for ( int i = T->tamano_hash -1; i > pos; i--) {
            (T->hash_symbols)[i] = (T->hash_symbols)[i - 1];
        }

        /* Insertar en la posición correcta */
        T->hash_symbols[pos] = aux;
    }

  return  T->simbolos[(T -> tamano) -1 ] ;
}


void formatear_tabla2(tabla *T) {

  char* codigos_tokens[] = {
    "not",
    "parini",
    "parfin",
    "sum",
    "autincr",
    "coma",
    "pcoma",
    "eq",
    "compeq",
    "bool",
    "do",
    "float",
    "funct",
    "if",
    "int",
    "let",
    "rd",
    "ret",
    "str",
    "vd",
    "while",
    "wr",
    "comini",
    "comfin"
};



    if (!T) return;

    int i, j;
    simbolo *s;

    printf("%-10s %-10s %-10s %-20s %-20s %-10s %-10s\n",
           "Lexema", "Tipo", "NúmParám", "TipoParam",  "TipoDev", "Etiq", "siguiente");
    printf("-----------------------------------------------------------------------------------------------------------\n");

    for (i = 0; i < T->tamano; i++) {
        s = T->simbolos[i];

        // Tipo como cadena
        char *tipo_str;
        switch (s->tipo) {
            case INT_T: tipo_str = "entero"; break;
            case FLOAT_T: tipo_str = "real"; break;
            case STR_T: tipo_str = "cadena"; break;
            case FUNCT: tipo_str = "función"; break;
            default: tipo_str = "otro"; break;
        }

        // Etiqueta para funciones
        char etiq[50] = "";
        if (s->tipo == FUNCT)
            snprintf(etiq, sizeof(etiq), "Et%d_%s", i+1, s->lexema);

        // Parámetros
        char tipo_param_str[100] = "";
        for (j = 0; j < s->num_param; j++) {
            if (j > 0) {
                strcat(tipo_param_str, ",");
            }
            switch (s->tipo_param[j]) {
                case INT_T: strcat(tipo_param_str, "entero"); break;
                case FLOAT_T: strcat(tipo_param_str, "real"); break;
                case STR_T: strcat(tipo_param_str, "cadena"); break;
                default: strcat(tipo_param_str, "otro"); break;
            }
        }

        // Siguiente en la colisión de hash
        char *sig_lexema = (s->siguiente) ? s->siguiente->lexema : "NULL";

        printf("%-10s %-10s %-10d %-20s %-20s %-10s %-10s\n",
               s->lexema,
               tipo_str,
               s->num_param,
               tipo_param_str,
               
               codigos_tokens[ s->tipo_dev],           // TipoDev (puedes reemplazar con s->tipo_dev si quieres)
               etiq,
               sig_lexema
        );

        // Imprimir tabla local de funciones
       
    }
     for (i = 0; i < T->tamano; i++) {
        s = T->simbolos[i];

            if (s->tipo == FUNCT && s->puntero_tabla) {
            printf("\n  Tabla local de %s:\n", s->lexema);
            formatear_tabla2(s->puntero_tabla);
        }}
    printf("\n");
}

tabla* procesar_tokens(token* test_tokens, int num_tokens){

    // Variables locales
    tabla* pila_tabla[2];
    simbolo* pila_simbolo[2];
    int pila_tabla_top;
    pal_res* tipos_parametros;
    token tk_type;
    token tk_id;
    int num_param;
    tabla* global;
    
    // Inicialización
    global = create_table("t_global");
    pila_tabla[0] = global;
    pila_tabla_top = 0;
    tipos_parametros = NULL;
    num_param = 0;

    int i = 0;
    
    // Procesar tokens manualmente según la lógica esperada
    while (i < num_tokens) {
        
        // Detectar función
        if (es_token_pr(&test_tokens[i]) && 
            test_tokens[i].id.palabra_Res == FUNCT) {
            i++; // Saltar FUNCT
            


            // Obtener tipo de retorno
            tk_type = test_tokens[i];
            i++; // Saltar tipo
            
            // Obtener nombre de función
            tk_id = test_tokens[i];
            i++; // Saltar nombre
            
            // Agregar función a tabla global
            simbolo* func_sym = add_func(pila_tabla[pila_tabla_top], tk_id, tk_type);
            pila_simbolo[pila_tabla_top] = func_sym;
            
            // Cambiar a tabla local
            pila_tabla_top++;
            pila_tabla[pila_tabla_top] = func_sym->puntero_tabla;
            
            // Saltar PARINI
            i++;
            
            // Procesar parámetros
            num_param = 0;
            tipos_parametros = NULL;
            
            while (!(es_token_pr(&test_tokens[i]) && 
                     test_tokens[i].id.palabra_Res == PARFIN)) {
                if (test_tokens[i].id.palabra_Res == INT_T || 
                    test_tokens[i].id.palabra_Res == FLOAT_T ||
                    test_tokens[i].id.palabra_Res == BOOL ||
                    test_tokens[i].id.palabra_Res == STR_T) {
                    
                    tk_type = test_tokens[i];
                    i++; // Saltar tipo
                    
                    tk_id = test_tokens[i];
                    i++; // Saltar nombre
                    
                    // Agregar parámetro
                    num_param++;
                    tipos_parametros = realloc(tipos_parametros, num_param * sizeof(pal_res));
                    tipos_parametros[num_param - 1] = tk_type.id.palabra_Res;
                    
                    add_var(pila_tabla[pila_tabla_top], tk_id, tk_type);
                    
                    // Saltar COMA si existe
                    if (test_tokens[i].id.palabra_Res == COMA) {
                        i++;
                    }
                } else {
                    i++;
                }
            }
            
            // Actualizar información de parámetros
            func_sym->tipo_param = tipos_parametros;
            func_sym->num_param = num_param;
            
            // Saltar PARFIN
            i++;
            
            // Saltar COMINI
            i++;
            
            // Procesar cuerpo de la función
            while (!(es_token_pr(&test_tokens[i]) && 
                     test_tokens[i].id.palabra_Res == COMFIN)) {
                if (es_token_pr(&test_tokens[i]) && 
                    test_tokens[i].id.palabra_Res == LET) {
                    i++; // Saltar LET
                    
                    tk_type = test_tokens[i];
                    i++; // Saltar tipo
                    
                    tk_id = test_tokens[i];
                    i++; // Saltar nombre
                    
                    add_var(pila_tabla[pila_tabla_top], tk_id, tk_type);
                    
                    // Saltar PCOMA
                    if (es_token_pr(&test_tokens[i]) && 
                        test_tokens[i].id.palabra_Res == PCOMA) {
                        i++;
                    }
                } else {
                    i++;
                }
            }
            
            // Saltar COMFIN y volver a tabla global
            i++;
            pila_tabla_top--;
            
        }
        // Detectar variable global
        else if (es_token_pr(&test_tokens[i]) && 
                 test_tokens[i].id.palabra_Res == LET) {
            i++; // Saltar LET
            
            tk_type = test_tokens[i];
            i++; // Saltar tipo
            
            tk_id = test_tokens[i];
            i++; // Saltar nombre
            
            add_var(pila_tabla[pila_tabla_top], tk_id, tk_type);
            
            // Saltar PCOMA
            if (es_token_pr(&test_tokens[i]) && 
                test_tokens[i].id.palabra_Res == PCOMA) {
                i++;
            }
        }
        else {
            i++;
        }
    }
    
    return global;
}

/*int main(){
    token test_tokens[] = {
        // Variables globales
        // let int contador;
        {.type = TYPEINT, .id.palabra_Res = LET, .atrib.valor = LET},
        {.type = TYPEINT, .id.palabra_Res = INT_T, .atrib.valor = INT_T},
        {.type = TYPESTR, .id.cadena = "contador", .atrib.valor = 100},
        {.type = TYPEINT, .id.palabra_Res = PCOMA, .atrib.valor = PCOMA},
        
        // let float pi;
        {.type = TYPEINT, .id.palabra_Res = LET, .atrib.valor = LET},
        {.type = TYPEINT, .id.palabra_Res = FLOAT_T, .atrib.valor = FLOAT_T},
        {.type = TYPESTR, .id.cadena = "pi", .atrib.valor = 200},
        {.type = TYPEINT, .id.palabra_Res = PCOMA, .atrib.valor = PCOMA},
        
        // let str mensaje;
        {.type = TYPEINT, .id.palabra_Res = LET, .atrib.valor = LET},
        {.type = TYPEINT, .id.palabra_Res = STR_T, .atrib.valor = STR_T},
        {.type = TYPESTR, .id.cadena = "mensaje", .atrib.valor = 300},
        {.type = TYPEINT, .id.palabra_Res = PCOMA, .atrib.valor = PCOMA},
        
        // let bool activo;
        {.type = TYPEINT, .id.palabra_Res = LET, .atrib.valor = LET},
        {.type = TYPEINT, .id.palabra_Res = BOOL, .atrib.valor = BOOL},
        {.type = TYPESTR, .id.cadena = "activo", .atrib.valor = 400},
        {.type = TYPEINT, .id.palabra_Res = PCOMA, .atrib.valor = PCOMA},
        
        // Colisiones de hash - variables con mismo hash
        // let int var1;
        {.type = TYPEINT, .id.palabra_Res = LET, .atrib.valor = LET},
        {.type = TYPEINT, .id.palabra_Res = INT_T, .atrib.valor = INT_T},
        {.type = TYPESTR, .id.cadena = "var1", .atrib.valor = 50},
        {.type = TYPEINT, .id.palabra_Res = PCOMA, .atrib.valor = PCOMA},
        
        // let float var2; (mismo hash que var1)
        {.type = TYPEINT, .id.palabra_Res = LET, .atrib.valor = LET},
        {.type = TYPEINT, .id.palabra_Res = FLOAT_T, .atrib.valor = FLOAT_T},
        {.type = TYPESTR, .id.cadena = "var2", .atrib.valor = 50},
        {.type = TYPEINT, .id.palabra_Res = PCOMA, .atrib.valor = PCOMA},
        
        // let str var3; (mismo hash que var1 y var2)
        {.type = TYPEINT, .id.palabra_Res = LET, .atrib.valor = LET},
        {.type = TYPEINT, .id.palabra_Res = STR_T, .atrib.valor = STR_T},
        {.type = TYPESTR, .id.cadena = "var3", .atrib.valor = 50},
        {.type = TYPEINT, .id.palabra_Res = PCOMA, .atrib.valor = PCOMA},
        
        // function int suma(int a, int b) {
        {.type = TYPEINT, .id.palabra_Res = FUNCT, .atrib.valor = FUNCT},
        {.type = TYPEINT, .id.palabra_Res = INT_T, .atrib.valor = INT_T},
        {.type = TYPESTR, .id.cadena = "suma", .atrib.valor = 1000},
        {.type = TYPEINT, .id.palabra_Res = PARINI, .atrib.valor = PARINI},
        {.type = TYPEINT, .id.palabra_Res = INT_T, .atrib.valor = INT_T},
        {.type = TYPESTR, .id.cadena = "a", .atrib.valor = 1},
        {.type = TYPEINT, .id.palabra_Res = COMA, .atrib.valor = COMA},
        {.type = TYPEINT, .id.palabra_Res = INT_T, .atrib.valor = INT_T},
        {.type = TYPESTR, .id.cadena = "b", .atrib.valor = 2},
        {.type = TYPEINT, .id.palabra_Res = PARFIN, .atrib.valor = PARFIN},
        {.type = TYPEINT, .id.palabra_Res = COMINI, .atrib.valor = COMINI},
        
        // let int resultado;
        {.type = TYPEINT, .id.palabra_Res = LET, .atrib.valor = LET},
        {.type = TYPEINT, .id.palabra_Res = INT_T, .atrib.valor = INT_T},
        {.type = TYPESTR, .id.cadena = "resultado", .atrib.valor = 10},
        {.type = TYPEINT, .id.palabra_Res = PCOMA, .atrib.valor = PCOMA},
        
        // let int temp;
        {.type = TYPEINT, .id.palabra_Res = LET, .atrib.valor = LET},
        {.type = TYPEINT, .id.palabra_Res = INT_T, .atrib.valor = INT_T},
        {.type = TYPESTR, .id.cadena = "temp", .atrib.valor = 20},
        {.type = TYPEINT, .id.palabra_Res = PCOMA, .atrib.valor = PCOMA},
        
        // }
        {.type = TYPEINT, .id.palabra_Res = COMFIN, .atrib.valor = COMFIN},
        
        // function float calcular(float x, float y, int precision) {
        {.type = TYPEINT, .id.palabra_Res = FUNCT, .atrib.valor = FUNCT},
        {.type = TYPEINT, .id.palabra_Res = FLOAT_T, .atrib.valor = FLOAT_T},
        {.type = TYPESTR, .id.cadena = "calcular", .atrib.valor = 2000},
        {.type = TYPEINT, .id.palabra_Res = PARINI, .atrib.valor = PARINI},
        {.type = TYPEINT, .id.palabra_Res = FLOAT_T, .atrib.valor = FLOAT_T},
        {.type = TYPESTR, .id.cadena = "x", .atrib.valor = 5},
        {.type = TYPEINT, .id.palabra_Res = COMA, .atrib.valor = COMA},
        {.type = TYPEINT, .id.palabra_Res = FLOAT_T, .atrib.valor = FLOAT_T},
        {.type = TYPESTR, .id.cadena = "y", .atrib.valor = 6},
        {.type = TYPEINT, .id.palabra_Res = COMA, .atrib.valor = COMA},
        {.type = TYPEINT, .id.palabra_Res = INT_T, .atrib.valor = INT_T},
        {.type = TYPESTR, .id.cadena = "precision", .atrib.valor = 7},
        {.type = TYPEINT, .id.palabra_Res = PARFIN, .atrib.valor = PARFIN},
        {.type = TYPEINT, .id.palabra_Res = COMINI, .atrib.valor = COMINI},
        
        // let float res;
        {.type = TYPEINT, .id.palabra_Res = LET, .atrib.valor = LET},
        {.type = TYPEINT, .id.palabra_Res = FLOAT_T, .atrib.valor = FLOAT_T},
        {.type = TYPESTR, .id.cadena = "res", .atrib.valor = 30},
        {.type = TYPEINT, .id.palabra_Res = PCOMA, .atrib.valor = PCOMA},
        
        // let float delta;
        {.type = TYPEINT, .id.palabra_Res = LET, .atrib.valor = LET},
        {.type = TYPEINT, .id.palabra_Res = FLOAT_T, .atrib.valor = FLOAT_T},
        {.type = TYPESTR, .id.cadena = "delta", .atrib.valor = 40},
        {.type = TYPEINT, .id.palabra_Res = PCOMA, .atrib.valor = PCOMA},
        
        // let int iteraciones;
        {.type = TYPEINT, .id.palabra_Res = LET, .atrib.valor = LET},
        {.type = TYPEINT, .id.palabra_Res = INT_T, .atrib.valor = INT_T},
        {.type = TYPESTR, .id.cadena = "iteraciones", .atrib.valor = 50},
        {.type = TYPEINT, .id.palabra_Res = PCOMA, .atrib.valor = PCOMA},
        
        // }
        {.type = TYPEINT, .id.palabra_Res = COMFIN, .atrib.valor = COMFIN},
        
        // function str formatear(str texto, bool mayusculas) {
        {.type = TYPEINT, .id.palabra_Res = FUNCT, .atrib.valor = FUNCT},
        {.type = TYPEINT, .id.palabra_Res = STR_T, .atrib.valor = STR_T},
        {.type = TYPESTR, .id.cadena = "formatear", .atrib.valor = 3000},
        {.type = TYPEINT, .id.palabra_Res = PARINI, .atrib.valor = PARINI},
        {.type = TYPEINT, .id.palabra_Res = STR_T, .atrib.valor = STR_T},
        {.type = TYPESTR, .id.cadena = "texto", .atrib.valor = 8},
        {.type = TYPEINT, .id.palabra_Res = COMA, .atrib.valor = COMA},
        {.type = TYPEINT, .id.palabra_Res = BOOL, .atrib.valor = BOOL},
        {.type = TYPESTR, .id.cadena = "mayusculas", .atrib.valor = 9},
        {.type = TYPEINT, .id.palabra_Res = PARFIN, .atrib.valor = PARFIN},
        {.type = TYPEINT, .id.palabra_Res = COMINI, .atrib.valor = COMINI},
        
        // let str salida;
        {.type = TYPEINT, .id.palabra_Res = LET, .atrib.valor = LET},
        {.type = TYPEINT, .id.palabra_Res = STR_T, .atrib.valor = STR_T},
        {.type = TYPESTR, .id.cadena = "salida", .atrib.valor = 60},
        {.type = TYPEINT, .id.palabra_Res = PCOMA, .atrib.valor = PCOMA},
        
        // let int longitud;
        {.type = TYPEINT, .id.palabra_Res = LET, .atrib.valor = LET},
        {.type = TYPEINT, .id.palabra_Res = INT_T, .atrib.valor = INT_T},
        {.type = TYPESTR, .id.cadena = "longitud", .atrib.valor = 70},
        {.type = TYPEINT, .id.palabra_Res = PCOMA, .atrib.valor = PCOMA},
        
        // }
        {.type = TYPEINT, .id.palabra_Res = COMFIN, .atrib.valor = COMFIN},
        
        // function bool validar(int valor, int min, int max) {
        {.type = TYPEINT, .id.palabra_Res = FUNCT, .atrib.valor = FUNCT},
        {.type = TYPEINT, .id.palabra_Res = BOOL, .atrib.valor = BOOL},
        {.type = TYPESTR, .id.cadena = "validar", .atrib.valor = 4000},
        {.type = TYPEINT, .id.palabra_Res = PARINI, .atrib.valor = PARINI},
        {.type = TYPEINT, .id.palabra_Res = INT_T, .atrib.valor = INT_T},
        {.type = TYPESTR, .id.cadena = "valor", .atrib.valor = 11},
        {.type = TYPEINT, .id.palabra_Res = COMA, .atrib.valor = COMA},
        {.type = TYPEINT, .id.palabra_Res = INT_T, .atrib.valor = INT_T},
        {.type = TYPESTR, .id.cadena = "min", .atrib.valor = 12},
        {.type = TYPEINT, .id.palabra_Res = COMA, .atrib.valor = COMA},
        {.type = TYPEINT, .id.palabra_Res = INT_T, .atrib.valor = INT_T},
        {.type = TYPESTR, .id.cadena = "max", .atrib.valor = 13},
        {.type = TYPEINT, .id.palabra_Res = PARFIN, .atrib.valor = PARFIN},
        {.type = TYPEINT, .id.palabra_Res = COMINI, .atrib.valor = COMINI},
        
        // let bool esValido;
        {.type = TYPEINT, .id.palabra_Res = LET, .atrib.valor = LET},
        {.type = TYPEINT, .id.palabra_Res = BOOL, .atrib.valor = BOOL},
        {.type = TYPESTR, .id.cadena = "esValido", .atrib.valor = 80},
        {.type = TYPEINT, .id.palabra_Res = PCOMA, .atrib.valor = PCOMA},
        
        // }
        {.type = TYPEINT, .id.palabra_Res = COMFIN, .atrib.valor = COMFIN},
        
        // function void imprimir(str msg) {
        {.type = TYPEINT, .id.palabra_Res = FUNCT, .atrib.valor = FUNCT},
        {.type = TYPEINT, .id.palabra_Res = VD, .atrib.valor = VD},
        {.type = TYPESTR, .id.cadena = "imprimir", .atrib.valor = 5000},
        {.type = TYPEINT, .id.palabra_Res = PARINI, .atrib.valor = PARINI},
        {.type = TYPEINT, .id.palabra_Res = STR_T, .atrib.valor = STR_T},
        {.type = TYPESTR, .id.cadena = "msg", .atrib.valor = 14},
        {.type = TYPEINT, .id.palabra_Res = PARFIN, .atrib.valor = PARFIN},
        {.type = TYPEINT, .id.palabra_Res = COMINI, .atrib.valor = COMINI},
        
        // let int i;
        {.type = TYPEINT, .id.palabra_Res = LET, .atrib.valor = LET},
        {.type = TYPEINT, .id.palabra_Res = INT_T, .atrib.valor = INT_T},
        {.type = TYPESTR, .id.cadena = "i", .atrib.valor = 90},
        {.type = TYPEINT, .id.palabra_Res = PCOMA, .atrib.valor = PCOMA},
        
        // }
        {.type = TYPEINT, .id.palabra_Res = COMFIN, .atrib.valor = COMFIN},
        
        // function void procesar() {
        {.type = TYPEINT, .id.palabra_Res = FUNCT, .atrib.valor = FUNCT},
        {.type = TYPEINT, .id.palabra_Res = VD, .atrib.valor = VD},
        {.type = TYPESTR, .id.cadena = "procesar", .atrib.valor = 6000},
        {.type = TYPEINT, .id.palabra_Res = PARINI, .atrib.valor = PARINI},
        {.type = TYPEINT, .id.palabra_Res = PARFIN, .atrib.valor = PARFIN},
        {.type = TYPEINT, .id.palabra_Res = COMINI, .atrib.valor = COMINI},
        
        // let int dato;
        {.type = TYPEINT, .id.palabra_Res = LET, .atrib.valor = LET},
        {.type = TYPEINT, .id.palabra_Res = INT_T, .atrib.valor = INT_T},
        {.type = TYPESTR, .id.cadena = "dato", .atrib.valor = 100},
        {.type = TYPEINT, .id.palabra_Res = PCOMA, .atrib.valor = PCOMA},
        
        // let float ratio;
        {.type = TYPEINT, .id.palabra_Res = LET, .atrib.valor = LET},
        {.type = TYPEINT, .id.palabra_Res = FLOAT_T, .atrib.valor = FLOAT_T},
        {.type = TYPESTR, .id.cadena = "ratio", .atrib.valor = 110},
        {.type = TYPEINT, .id.palabra_Res = PCOMA, .atrib.valor = PCOMA},
        
        // }
        {.type = TYPEINT, .id.palabra_Res = COMFIN, .atrib.valor = COMFIN}
    };
    int num_tokens = sizeof(test_tokens) / sizeof(token);
    
    // Procesar tokens
    tabla* mi_tabla = procesar_tokens(test_tokens, num_tokens);
    
    if (!mi_tabla) {
        fprintf(stderr, "Error: No se pudo crear la tabla de símbolos\n");
        return 1;
    }

    // Escribir resultado en archivo
    FILE* archivo = fopen("tablas.txt", "w");
    if (!archivo) {
        fprintf(stderr, "Error: No se pudo crear el archivo tablas.txt\n");
        return 1;
    }
    
    // Redirigir stdout temporalmente al archivo
    FILE* stdout_backup = stdout;
    stdout = archivo;
    
    fprintf(archivo, "=== TABLA DE SÍMBOLOS ===\n\n");
    formatear_tabla2(mi_tabla);
    
    // Restaurar stdout
    stdout = stdout_backup;
    fclose(archivo);
    
    printf("Tabla de símbolos generada en 'tablas.txt'\n");
    
    return 0;
}*/

int main(int argc, char const *argv[]){

       if(argc!=2){
        fprintf(stderr,"USAGE: $%s [IN_FILE]\n",argv[0]);
        exit(-1);
    }

    FILE* fp=fopen(argv[1],"r");
    if(!fp){
        fprintf(stderr,"Error al abrir FILE:%s\n",argv[1]);
        exit(-1);   
    }

    tokenptr* toks = procesar_fichero(fp);

    fclose(fp);

   tabla* global =procesar_tokens(toks->ptr,toks->size);

   printf("-----------------------TABLAS-------------------\n\n\n");

   formatear_tabla2(global);

  liberar_tabla(global);
  liberar_tokenptr(toks);
    
   printf("OK \n");
}
