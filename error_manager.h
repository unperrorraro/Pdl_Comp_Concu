#ifndef ERROR_MANAGER_H
#define ERROR_MANAGER_H


typedef enum {
    ERR_FLOAT_MALFORMED,      // Error cuando el float está mal formado (ej: "123.")
    ERR_INT_MALFORMED,        // Error cuando el entero tiene caracteres inválidos (ej: "123a")
    ERR_IDENTIFIER_INVALID,   // Error cuando identificador tiene caracteres no permitidos
    ERR_UNKNOWN_TOKEN,        // Error cuando no se reconoce el token
    ERR_STRING_UNCLOSED,      // Error cuando cadena no se cierra (ej: 'hola)
    ERR_CHAR_INVALID          // Error cuando hay carácter no válido
} LexicalErrorCode;

// Estructura que representa un error léxico
typedef struct {
    int linea;                // Línea donde ocurrió el error
    LexicalErrorCode codigo_error; // Código del error
    char* lexema;             // El texto que causó el error (ej: "123.")
    char* mensaje_personalizado; // Mensaje descriptivo del error
} LexicalError;

// Estructura principal que gestiona todos los errores
typedef struct {
    LexicalError** errores;   // Array dinámico de punteros a errores
    int contador;             // Cuántos errores hay actualmente
    int capacidad;            // Capacidad actual del array     
    int linea_actual;         // Línea actual que se está procesando
} ErrorManager;

// Funciones de gestión
ErrorManager* crear_gestor_errores();
void liberar_gestor_errores(ErrorManager* gestor);
void imprimir_errores(ErrorManager* gestor);
int obtener_cantidad_errores(ErrorManager* gestor);

// Funciones específicas para cada tipo de error
void reportar_error_float(ErrorManager* gestor, int linea, const char* lexema);
void reportar_error_int(ErrorManager* gestor, int linea, const char* lexema);
void reportar_error_identificador(ErrorManager* gestor, int linea, const char* lexema);
void reportar_error_token_desconocido(ErrorManager* gestor, int linea, const char* lexema);
void reportar_error_string(ErrorManager* gestor, int linea, const char* lexema);
void reportar_error_caracter(ErrorManager* gestor, int linea, const char* lexema);

#endif