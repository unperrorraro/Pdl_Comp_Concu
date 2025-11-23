
#include "estados.h"
#include <stdio.h>
#include <stdlib.h>



enum opc_form {INT,FLOAT,ID,C,PR}; //Valor, Cadena, Palabra reservada

void liberar_token(token* t) {
    if (!t) return;
    
    // Si el token es de tipo TYPESTR, puede tener memoria dinámica
    if (t->type == TYPESTR) {
        // Liberar id.cadena (identificadores)
        if (t->id.cadena) {
            free(t->id.cadena);
            t->id.cadena = NULL;
        }
    }
    
    // Si el token es de tipo STR_T (literal string), liberar atrib.cadena
    if (t->type == TYPEINT && t->id.palabra_Res == STR_T) {
        if (t->atrib.cadena) {
            free(t->atrib.cadena);
            t->atrib.cadena = NULL;
        }
    }
}

/**
 * Libera toda la memoria de un tokenptr (array de tokens)
 * 
 * @param tokp Puntero al tokenptr a liberar
 */
void liberar_tokenptr(tokenptr* tokp) {
    if (!tokp) return;
    
    int i;
    
    // Liberar cada token del array
    if (tokp->ptr) {
        for (i = 0; i < tokp->size; i++) {
            liberar_token(&tokp->ptr[i]);
        }
        
        // Liberar el array de tokens
        free(tokp->ptr);
        tokp->ptr = NULL;
    }
    
    // Resetear el tamaño
    tokp->size = 0;
    
    // Finalmente liberar la estructura tokenptr
    free(tokp);
}


/**Devuelve un string en formato token tipo:
 * <Código,Atributo>
 * 
 * opc: indica si el atributo es una palabra reservada, valor o lexema
 * 
 * IMPORTANTE: ESTA FUNCIÓN DEVUELVE MEMORIA ASIGNADA, LIBERAR TRAS USAR. 
 */


char* formatear_token(token* t){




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

  char* resultado =NULL;
    int size;

if (es_token_pr(t)) {

       size = snprintf(NULL, 0, "<%s,->", codigos_tokens[t->id.palabra_Res]) + 1;
        resultado = malloc(size);
        if(resultado==NULL){
            return NULL;
        }
        snprintf(resultado,size,"<%s,->",codigos_tokens[t->id.palabra_Res]);
        return resultado;
        

}
else if (es_token_id(t)) {

    size=snprintf(NULL, 0, "<%s,%d>", t->id.cadena,(int)t->atrib.valor) + 1;
        resultado=malloc(size);
        if(resultado==NULL){
            return NULL;
        }
        snprintf(resultado,size,"<%s,%d>",t->id.cadena,(int)t->atrib.valor);
        return resultado;

}
else if (es_token_literal(t)) {

     switch (t->id.palabra_Res)
     {
      case INT_T:
        size = snprintf(NULL, 0, "<%s,%d>", codigos_tokens[t->id.palabra_Res], (int)t->atrib.valor) + 1;
        resultado = malloc(size);
        if(resultado == NULL){
            return NULL;
        }
        snprintf(resultado, size, "<%s,%d>", codigos_tokens[t->id.palabra_Res], (int)t->atrib.valor);
        return resultado;
        break;

    case FLOAT_T:
        size=snprintf(NULL, 0, "<%s,%g>", codigos_tokens[t->id.palabra_Res], t->atrib.valor) + 1;
        resultado=malloc(size);
        if(resultado==NULL){
            return NULL;
        }
        snprintf(resultado,size,"<%s,%g>",codigos_tokens[t->id.palabra_Res],t->atrib.valor);
        return resultado;
        break;

    case STR_T:
        size = snprintf(NULL, 0, "<%s,%s>", codigos_tokens[t->id.palabra_Res], t->atrib.cadena) + 1;
        resultado = malloc(size);
        if (resultado == NULL) {
            return NULL;
        }
        snprintf(resultado, size, "<%s,%s>", codigos_tokens[t->id.palabra_Res], t->atrib.cadena);
        return resultado;
        break;

   default:

   return NULL;
   break;
}
}
}


  





