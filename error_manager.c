// error_manager.c
#include "error_manager.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define CAPACIDAD_INICIAL 10

ErrorManager* crear_gestor_errores() {
    ErrorManager* gestor = malloc(sizeof(ErrorManager));
    gestor->errores = malloc(sizeof(LexicalError*) * CAPACIDAD_INICIAL);
    gestor->contador = 0;
    gestor->capacidad = CAPACIDAD_INICIAL;
    gestor->linea_actual = 1;
    return gestor;
}

// Función auxiliar para agregar errores
void agregar_error(ErrorManager* gestor, LexicalErrorCode codigo, int linea, const char* lexema, const char* mensaje) {
    if (gestor->contador >= gestor->capacidad) {
        gestor->capacidad *= 2;
        gestor->errores = realloc(gestor->errores, sizeof(LexicalError*) * gestor->capacidad);
    }
    
    LexicalError* error = malloc(sizeof(LexicalError));
    error->linea = linea;
    error->codigo_error = codigo;
    error->lexema = lexema ? strdup(lexema) : strdup("");
    error->mensaje_personalizado = strdup(mensaje);
    
    gestor->errores[gestor->contador++] = error;
}

void reportar_error_float(ErrorManager* gestor, int linea, const char* lexema) {
    agregar_error(gestor, ERR_FLOAT_MALFORMED, linea, lexema, 
              "Número decimal mal formado: debe tener dígitos después del punto decimal");
}

void reportar_error_int(ErrorManager* gestor, int linea, const char* lexema) {
    agregar_error(gestor, ERR_INT_MALFORMED, linea, lexema, 
              "Número entero contiene caracteres no válidos");
}

void reportar_error_identificador(ErrorManager* gestor, int linea, const char* lexema) {
    agregar_error(gestor, ERR_IDENTIFIER_INVALID, linea, lexema, 
              "Identificador contiene caracteres no válidos. Solo letras, números y '_' permitidos");
}

void reportar_error_token_desconocido(ErrorManager* gestor, int linea, const char* lexema) {
    agregar_error(gestor, ERR_UNKNOWN_TOKEN, linea, lexema, 
              "Token no reconocido por el lenguaje");
}

void reportar_error_string(ErrorManager* gestor, int linea, const char* lexema) {
    agregar_error(gestor, ERR_STRING_UNCLOSED, linea, lexema, 
              "Cadena no cerrada: falta comilla de cierre");
}

void reportar_error_caracter(ErrorManager* gestor, int linea, const char* lexema) {
    agregar_error(gestor, ERR_CHAR_INVALID, linea, lexema, 
              "Carácter no válido en el código fuente");
}

// Función para imprimir todos los errores
void imprimir_errores(ErrorManager* gestor) {
    printf("\n=== ERRORES LÉXICOS ENCONTRADOS ===\n");
    for (int i = 0; i < gestor->contador; i++) {
        LexicalError* error = gestor->errores[i];
        printf("Línea %d: %s [%s]\n", 
               error->linea, 
               error->mensaje_personalizado, 
               error->lexema);
    }
    printf("Total de errores: %d\n", gestor->contador);
}

// Función para obtener la cantidad de errores
int obtener_cantidad_errores(ErrorManager* gestor) {
    return gestor->contador;
}

// Función para liberar memoria
void liberar_gestor_errores(ErrorManager* gestor) {
    for (int i = 0; i < gestor->contador; i++) {
        free(gestor->errores[i]->lexema);
        free(gestor->errores[i]->mensaje_personalizado);
        free(gestor->errores[i]);
    }
    free(gestor->errores);
    free(gestor);
}
