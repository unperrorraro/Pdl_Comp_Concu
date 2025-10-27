
#include "estados.h"
#include <stdio.h>
#include <stdlib.h>



enum opc_form {INT,FLOAT,ID,C,PR}; //Valor, Cadena, Palabra reservada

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


  




/*int main(int argc, char const *argv[])
{   
    char* resultado;
    token* a;

    FILE* p = fopen(argv[1],"w");
    if(p==NULL){
        fprintf(stderr,"Error al abrir/crear el archivo\n");
        return -1;
    }

    a=malloc(sizeof(token));
    a->lexema="valor";
    a->atrib.valor=26;
    resultado=formatear_token(a,valor);
    fprintf(p,"%s\n",resultado);

    a->lexema="nombre";
    a->atrib.cadena="Andre García Martínez";
    resultado=formatear_token(a,cadena);
    fprintf(p,"%s\n",resultado);

    a->lexema="if";
    resultado=formatear_token(a,p_reserv);
    fprintf(p,"%s\n",resultado);

    free(resultado);
    free(a);
    return 0;
}*/