#include"token.h"
#include <stdio.h>
#include <stdlib.h>

typedef union atributo{
    char* cadena;
    double valor;
}atributo;


typedef struct token{
    char* cod;
    atributo atrib;
}token;

enum opc_form {INT,FLOAT,ID,C,PR}; //Valor, Cadena, Palabra reservada

/**Devuelve un string en formato token tipo:
 * <Código,Atributo>
 * 
 * opc: indica si el atributo es una palabra reservada, valor o lexema
 * 
 * IMPORTANTE: ESTA FUNCIÓN DEVUELVE MEMORIA ASIGNADA, LIBERAR TRAS USAR. 
 */
char* formatear_token(token* t,int opc){
    char* resultado =NULL;
    int size;
    switch (opc)
    {
    case INT:
        size = snprintf(NULL, 0, "<%s,%d>", t->cod, (int)t->atrib.valor) + 1;
        resultado = malloc(size);
        if(resultado == NULL){
            return NULL;
        }
        snprintf(resultado, size, "<%s,%d>", t->cod, (int)t->atrib.valor);
        return resultado;
        break;

    case FLOAT:
        size=snprintf(NULL, 0, "<%s,%g>", t->cod, t->atrib.valor) + 1;
        resultado=malloc(size);
        if(resultado==NULL){
            return NULL;
        }
        snprintf(resultado,size,"<%s,%g>",t->cod,t->atrib.valor);
        return resultado;
        break;
    
    case ID:
        size=snprintf(NULL, 0, "<%s,%d>", t->cod,(int)t->atrib.valor) + 1;
        resultado=malloc(size);
        if(resultado==NULL){
            return NULL;
        }
        snprintf(resultado,size,"<%s,%d>",t->cod,(int)t->atrib.valor);
        return resultado;
        break;

    case C:
        size = snprintf(NULL, 0, "<%s,%s>", t->cod, t->atrib.cadena) + 1;
        resultado = malloc(size);
        if (resultado == NULL) {
            return NULL;
        }
        snprintf(resultado, size, "<%s,%s>", t->cod, t->atrib.cadena);
        return resultado;
        break;

    case PR:
        size = snprintf(NULL, 0, "<%s,->", t->cod) + 1;
        resultado = malloc(size);
        if(resultado==NULL){
            return NULL;
        }
        snprintf(resultado,size,"<%s,->",t->cod);
        return resultado;
        break;
    }
    return NULL;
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
