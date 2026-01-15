#ifndef ERROR_MANAGER_H
#define ERROR_MANAGER_H

// Tipo de error
typedef enum {
    ERROR_LEXICO,
    ERROR_SINTACTICO,
    ERROR_SEMANTICO,
    ERROR_GENERACION_CODIGO
} TipoError;

// Códigos de error léxico (100-199)
#define ERR_LEX_FLOAT_MALFORMED           100
#define ERR_LEX_INT_MALFORMED             101
#define ERR_LEX_IDENTIFIER_INVALID        102
#define ERR_LEX_UNKNOWN_TOKEN             103
#define ERR_LEX_STRING_UNCLOSED           104
#define ERR_LEX_CHAR_INVALID              105
#define ERR_LEX_COMMENT_UNCLOSED          106
#define ERR_LEX_MEMORY                    107

// Códigos de error sintáctico (200-299)
#define ERR_SINT_MISSING_SEMICOLON        200
#define ERR_SINT_MISSING_PAREN_OPEN       201
#define ERR_SINT_MISSING_PAREN_CLOSE      202
#define ERR_SINT_MISSING_BRACE_OPEN       203
#define ERR_SINT_MISSING_BRACE_CLOSE      204
#define ERR_SINT_MISSING_TYPE             205
#define ERR_SINT_MISSING_IDENTIFIER       206
#define ERR_SINT_UNEXPECTED_TOKEN         207
#define ERR_SINT_INVALID_EXPRESSION       208
#define ERR_SINT_MISSING_COMMA            209
#define ERR_SINT_INVALID_PARAMETER        210
#define ERR_SINT_INVALID_STATEMENT        211
#define ERR_SINT_RETURN_OUTSIDE_FUNCTION  212

// Códigos de error semántico (300-399)
#define ERR_SEM_UNDECLARED_VARIABLE       300
#define ERR_SEM_REDECLARED_VARIABLE       301
#define ERR_SEM_TYPE_MISMATCH             302
#define ERR_SEM_INVALID_OPERATION         303
#define ERR_SEM_UNDECLARED_FUNCTION       304
#define ERR_SEM_WRONG_ARG_COUNT           305
#define ERR_SEM_WRONG_ARG_TYPE            306
#define ERR_SEM_VOID_VARIABLE             307
#define ERR_SEM_RETURN_TYPE_MISMATCH      308

// Códigos de error de generación de código (400-499)
#define ERR_GEN_SYMBOL_NOT_FOUND          400
#define ERR_GEN_INVALID_ADDRESS           401
#define ERR_GEN_STACK_OVERFLOW            402
#define ERR_GEN_LABEL_NOT_FOUND           403
#define ERR_GEN_OUTPUT_FILE_ERROR         404

// Función principal de reporte de errores
void report_error(TipoError tipo, int codigo, int linea, const char* contexto);

#endif
