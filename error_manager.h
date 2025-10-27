#ifndef ERROR_MANAGER_H
#define ERROR_MANAGER_H

typedef enum {
    ERR_FLOAT_MALFORMED,      // "123."
    ERR_INT_MALFORMED,        // "123a"
    ERR_IDENTIFIER_INVALID,   // "ab@cd"
    ERR_UNKNOWN_TOKEN,        // "#", "$"
    ERR_STRING_UNCLOSED,      // 'hola
    ERR_CHAR_INVALID,         // Carácter raro
    ERR_COMMENT_UNCLOSED,      // /* sin cerrar
    ERR_MEMORY                  // Error de memoria 
} LexicalErrorCode;


void manejar_error_lexico(LexicalErrorCode codigo, int linea, const char* lexema);

#endif
