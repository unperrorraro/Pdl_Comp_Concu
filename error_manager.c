#include "error_manager.h"
#include <stdio.h>
#include <stdlib.h>

void manejar_error_lexico(LexicalErrorCode codigo, int linea, const char* lexema) {
    const char* mensaje;
    
    switch(codigo) {
        case ERR_FLOAT_MALFORMED:
            mensaje = "Número decimal mal formado: debe tener dígitos después del punto decimal";
            break;
        case ERR_INT_MALFORMED:
            mensaje = "Número entero contiene caracteres no válidos";
            break;
        case ERR_IDENTIFIER_INVALID:
            mensaje = "Identificador contiene caracteres no válidos. Solo letras, números y '_' permitidos";
            break;
        case ERR_UNKNOWN_TOKEN:
            mensaje = "Token no reconocido por el lenguaje";
            break;
        case ERR_STRING_UNCLOSED:
            mensaje = "Cadena no cerrada: falta comilla de cierre";
            break;
        case ERR_CHAR_INVALID:
            mensaje = "Carácter no válido en el código fuente";
            break;
        case ERR_COMMENT_UNCLOSED:
            mensaje = "Comentario no cerrado correctamente";
            break;
        default:
            mensaje = "Error léxico desconocido";
    }
    
    // Mostrar error y terminar
    fprintf(stderr, "ERROR LÉXICO (Línea %d): %s\n", linea, mensaje);
    if(lexema) {
        fprintf(stderr, "Texto problemático: '%s'\n", lexema);
    }
    
    exit(EXIT_FAILURE);
}
    free(gestor->errores);
    free(gestor);
}
