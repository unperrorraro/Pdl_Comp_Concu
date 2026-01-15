#include "error_manager.h"
#include <stdio.h>
#include <stdlib.h>

// Función auxiliar para obtener el mensaje de error léxico
static const char* get_mensaje_error_lexico(int codigo) {
    switch(codigo) {
        case ERR_LEX_FLOAT_MALFORMED:
            return "Número decimal mal formado: debe tener dígitos después del punto decimal";
        case ERR_LEX_INT_MALFORMED:
            return "Número entero contiene caracteres no válidos";
        case ERR_LEX_IDENTIFIER_INVALID:
            return "Identificador contiene caracteres no válidos. Solo letras, números y '_' permitidos";
        case ERR_LEX_UNKNOWN_TOKEN:
            return "Token no reconocido por el lenguaje";
        case ERR_LEX_STRING_UNCLOSED:
            return "Cadena no cerrada: falta comilla de cierre";
        case ERR_LEX_CHAR_INVALID:
            return "Carácter no válido en el código fuente";
        case ERR_LEX_COMMENT_UNCLOSED:
            return "Comentario no cerrado correctamente";
        case ERR_LEX_MEMORY:
            return "Error de memoria: no se pudo asignar memoria";
        default:
            return "Error léxico desconocido";
    }
}

// Función auxiliar para obtener el mensaje de error sintáctico
static const char* get_mensaje_error_sintactico(int codigo) {
    switch(codigo) {
        case ERR_SINT_MISSING_SEMICOLON:
            return "Falta punto y coma ';'";
        case ERR_SINT_MISSING_PAREN_OPEN:
            return "Falta paréntesis de apertura '('";
        case ERR_SINT_MISSING_PAREN_CLOSE:
            return "Falta paréntesis de cierre ')'";
        case ERR_SINT_MISSING_BRACE_OPEN:
            return "Falta llave de apertura '{'";
        case ERR_SINT_MISSING_BRACE_CLOSE:
            return "Falta llave de cierre '}'";
        case ERR_SINT_MISSING_TYPE:
            return "Falta especificador de tipo";
        case ERR_SINT_MISSING_IDENTIFIER:
            return "Falta identificador";
        case ERR_SINT_UNEXPECTED_TOKEN:
            return "Token inesperado";
        case ERR_SINT_INVALID_EXPRESSION:
            return "Expresión mal formada";
        case ERR_SINT_MISSING_COMMA:
            return "Falta coma ',' entre elementos";
        case ERR_SINT_INVALID_PARAMETER:
            return "Parámetro inválido en declaración de función";
        case ERR_SINT_INVALID_STATEMENT:
            return "Sentencia inválida";
        case ERR_SINT_RETURN_OUTSIDE_FUNCTION:
            return "Sentencia 'return' fuera de función";
        default:
            return "Error sintáctico desconocido";
    }
}

// Función auxiliar para obtener el mensaje de error semántico
static const char* get_mensaje_error_semantico(int codigo) {
    switch(codigo) {
        case ERR_SEM_UNDECLARED_VARIABLE:
            return "Variable no declarada";
        case ERR_SEM_REDECLARED_VARIABLE:
            return "Variable ya declarada en este ámbito";
        case ERR_SEM_TYPE_MISMATCH:
            return "Tipos incompatibles en la operación";
        case ERR_SEM_INVALID_OPERATION:
            return "Operación no válida para este tipo";
        case ERR_SEM_UNDECLARED_FUNCTION:
            return "Función no declarada";
        case ERR_SEM_WRONG_ARG_COUNT:
            return "Número incorrecto de argumentos en llamada a función";
        case ERR_SEM_WRONG_ARG_TYPE:
            return "Tipo de argumento incorrecto en llamada a función";
        case ERR_SEM_VOID_VARIABLE:
            return "No se puede declarar variable de tipo void";
        case ERR_SEM_RETURN_TYPE_MISMATCH:
            return "Tipo de retorno no coincide con la declaración de función";
        default:
            return "Error semántico desconocido";
    }
}

// Función auxiliar para obtener el mensaje de error de generación de código
static const char* get_mensaje_error_generacion(int codigo) {
    switch(codigo) {
        case ERR_GEN_SYMBOL_NOT_FOUND:
            return "Símbolo no encontrado en tabla";
        case ERR_GEN_INVALID_ADDRESS:
            return "Dirección de memoria inválida";
        case ERR_GEN_STACK_OVERFLOW:
            return "Desbordamiento de pila";
        case ERR_GEN_LABEL_NOT_FOUND:
            return "Etiqueta no encontrada";
        case ERR_GEN_OUTPUT_FILE_ERROR:
            return "Error al escribir archivo de salida";
        default:
            return "Error de generación de código desconocido";
    }
}

// Función principal de reporte de errores
void report_error(TipoError tipo, int codigo, int linea, const char* contexto) {
    const char* tipo_str;
    const char* mensaje;
    
    // Determinar el tipo de error y obtener el mensaje
    switch(tipo) {
        case ERROR_LEXICO:
            tipo_str = "ERROR LÉXICO";
            mensaje = get_mensaje_error_lexico(codigo);
            break;
        case ERROR_SINTACTICO:
            tipo_str = "ERROR SINTÁCTICO";
            mensaje = get_mensaje_error_sintactico(codigo);
            break;
        case ERROR_SEMANTICO:
            tipo_str = "ERROR SEMÁNTICO";
            mensaje = get_mensaje_error_semantico(codigo);
            break;
        case ERROR_GENERACION_CODIGO:
            tipo_str = "ERROR DE GENERACIÓN";
            mensaje = get_mensaje_error_generacion(codigo);
            break;
        default:
            tipo_str = "ERROR DESCONOCIDO";
            mensaje = "Tipo de error no reconocido";
    }
    
    // Imprimir el error en formato estándar
    fprintf(stderr, "%s [Código %d] (Línea %d): %s", 
            tipo_str, codigo, linea, mensaje);
    
    // Si hay contexto adicional, imprimirlo
    if (contexto != NULL && contexto[0] != '\0') {
        fprintf(stderr, " - '%s'", contexto);
    }
    
    fprintf(stderr, "\n");
    
    // Solo salir del programa en errores léxicos (comportamiento actual)
    // Para otros errores, permitir continuar para reportar múltiples errores
    if (tipo == ERROR_LEXICO) {
        exit(EXIT_FAILURE);
    }
}
