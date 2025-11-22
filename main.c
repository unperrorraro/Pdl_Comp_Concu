#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "estados.h"
#include "token.h"
#include "parser.h"
#include "tabla.h"

void print_usage(const char* program_name) {
    printf("Uso: %s <archivo_fuente> [opciones]\n", program_name);
    printf("Opciones:\n");
    printf("  --trace <archivo>     Generar archivo de traza de parse\n");
    printf("  --ast <archivo>       Generar árbol sintáctico (formato DOT)\n");
    printf("  --output <archivo>    Especificar archivo de salida\n");
    printf("  --help                Mostrar esta ayuda\n");
}

// Función para verificar si Graphviz está instalado
int check_graphviz_installed() {
    return system("dot -V > /dev/null 2>&1") == 0;
}

// Función para convertir DOT a PNG
void convert_dot_to_png(const char* dot_file, const char* png_file) {
    char command[512];
    snprintf(command, sizeof(command), "dot -Tpng \"%s\" -o \"%s\"", dot_file, png_file);
    
    printf("Convirtiendo %s a %s...\n", dot_file, png_file);
    int result = system(command);
    
    if (result == 0) {
        printf("✅ Conversión exitosa: %s\n", png_file);
    } else {
        printf("❌ Error en la conversión. ¿Tienes Graphviz instalado?\n");
        printf("   Instala con: sudo apt-get install graphviz\n");
    }
}

// Función para crear casos de prueba automáticamente
void create_test_files() {
    printf("Creando archivos de prueba...\n");
    
    // CASOS CORRECTOS (deben funcionar)
    
    // Caso 1: Correcto - Variable simple
    FILE* f1 = fopen("test1_correcto_mini.txt", "w");
    if (f1) {
        fprintf(f1, "let int x;\n");
        fclose(f1);
        printf("✅ Creado: test1_correcto_mini.txt\n");
    }
    
    // Caso 2: Correcto - Función simple
    FILE* f2 = fopen("test2_correcto_mini.txt", "w");
    if (f2) {
        fprintf(f2, "function int suma() {\n");
        fprintf(f2, "    return 5;\n");
        fprintf(f2, "}\n");
        fclose(f2);
        printf("✅ Creado: test2_correcto_mini.txt\n");
    }
    
    // Caso 3: Correcto - Múltiples declaraciones
    FILE* f3 = fopen("test3_correcto_mini.txt", "w");
    if (f3) {
        fprintf(f3, "let int a;\n");
        fprintf(f3, "let int b;\n");
        fprintf(f3, "function int main() {\n");
        fprintf(f3, "    return a + b;\n");
        fprintf(f3, "}\n");
        fclose(f3);
        printf("✅ Creado: test3_correcto_mini.txt\n");
    }
    
    // Caso 4: Correcto - If simple
    FILE* f4 = fopen("test4_correcto_mini.txt", "w");
    if (f4) {
        fprintf(f4, "function void test() {\n");
        fprintf(f4, "    if (1) {\n");
        fprintf(f4, "        return;\n");
        fprintf(f4, "    }\n");
        fprintf(f4, "}\n");
        fclose(f4);
        printf("✅ Creado: test4_correcto_mini.txt\n");
    }
    
    // CASOS CON ERRORES (deben fallar)
    
    // Caso 1: Error - Falta punto y coma
    FILE* f5 = fopen("test1_error_mini.txt", "w");
    if (f5) {
        fprintf(f5, "let int x  // Falta ;\n");
        fclose(f5);
        printf("✅ Creado: test1_error_mini.txt\n");
    }
    
    // Caso 2: Error - Paréntesis mal
    FILE* f6 = fopen("test2_error_mini.txt", "w");
    if (f6) {
        fprintf(f6, "function int suma( {  // Falta parámetros y )\n");
        fprintf(f6, "    return 5;\n");
        fprintf(f6, "}\n");
        fclose(f6);
        printf("✅ Creado: test2_error_mini.txt\n");
    }
    
    // Caso 3: Error - Expresión incompleta
    FILE* f7 = fopen("test3_error_mini.txt", "w");
    if (f7) {
        fprintf(f7, "let int a;\n");
        fprintf(f7, "let int b;\n");
        fprintf(f7, "function int main() {\n");
        fprintf(f7, "    return a + ;  // Falta expresión después de +\n");
        fprintf(f7, "}\n");
        fclose(f7);
        printf("✅ Creado: test3_error_mini.txt\n");
    }
    
    // Caso 4: Error - Comparación incompleta
    FILE* f8 = fopen("test4_error_mini.txt", "w");
    if (f8) {
        fprintf(f8, "function void test() {\n");
        fprintf(f8, "    if (1 == ) {  // Falta expresión después de ==\n");
        fprintf(f8, "        return;\n");
        fprintf(f8, "    }\n");
        fprintf(f8, "}\n");
        fclose(f8);
        printf("✅ Creado: test4_error_mini.txt\n");
    }
    
   
}

int main(int argc, char const *argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return -1;
    }

    // Comando especial para crear tests
    if (strcmp(argv[1], "--create-tests") == 0) {
        create_test_files();
        return 0;
    }

    const char* input_file = argv[1];
    const char* trace_file = NULL;
    const char* ast_file = NULL;
    const char* output_file = NULL;
    
    // Procesar argumentos
    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "--trace") == 0 && i + 1 < argc) {
            trace_file = argv[++i];
        } else if (strcmp(argv[i], "--ast") == 0 && i + 1 < argc) {
            ast_file = argv[++i];
        } else if (strcmp(argv[i], "--output") == 0 && i + 1 < argc) {
            output_file = argv[++i];
        } else if (strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        }
    }

    printf("=== COMPILADOR - ANALIZADOR SINTÁCTICO ===\n");
    printf("Archivo fuente: %s\n", input_file);
    if (trace_file) printf("Archivo de traza: %s\n", trace_file);
    if (ast_file) printf("Archivo AST: %s\n", ast_file);
    printf("\n");

    // 1. ANÁLISIS LÉXICO
    printf("=== FASE 1: ANÁLISIS LÉXICO ===\n");
    FILE* fp = fopen(input_file, "r");
    if (!fp) {
        fprintf(stderr, "Error: No se pudo abrir el archivo '%s'\n", input_file);
        return -1;
    }

    tokenptr* toks = procesar_fichero(fp);
    fclose(fp);

    if (!toks || toks->size == 0) {
        printf("No se encontraron tokens en el archivo\n");
        return -1;
    }

    printf("✅ Tokens reconocidos: %d\n", toks->size);


    printf("\n--- PRIMEROS 100 TOKENS ---\n");
    int max_tokens = (toks->size > 100) ? 100 : toks->size;
    for (int i = 0; i < max_tokens; i++) {
        char* token_str = formatear_token(&toks->ptr[i]);
        printf("Token %d: %s\n", i, token_str);
        free(token_str);
    }
   
    
    // 2. ANÁLISIS SINTÁCTICO
    printf("\n=== FASE 2: ANÁLISIS SINTÁCTICO ===\n");
    tabla* symbol_table = NULL;
    SyntaxError* errors = NULL;
    int error_count = 0;

    int syntax_result = parse_program(toks, &symbol_table, &errors, &error_count, trace_file);

    // 3. GENERAR ÁRBOL SINTÁCTICO (VASt) si se solicita y no hay errores
    if (ast_file && syntax_result == SYNTAX_OK) {
        printf("\n=== GENERANDO ÁRBOL SINTÁCTICO (VASt) ===\n");
        save_ast_to_file(ast_file);
        
        // Convertir automáticamente a PNG si Graphviz está disponible
        if (check_graphviz_installed()) {
            char png_file[256];
            snprintf(png_file, sizeof(png_file), "%s.png", ast_file);
            convert_dot_to_png(ast_file, png_file);
        } else {
            printf("ℹ️  Graphviz no está instalado. Para visualizar el árbol:\n");
            printf("   Instala: sudo apt-get install graphviz\n");
            printf("   Luego: dot -Tpng %s -o %s.png\n", ast_file, ast_file);
        }
    }

    // 4. MOSTRAR RESULTADOS
    printf("\n=== RESULTADOS DEL ANÁLISIS ===\n");
    
    if (syntax_result == SYNTAX_OK) {
        printf("✅ ANÁLISIS SINTÁCTICO: CORRECTO\n");
        
        // Mostrar tabla de símbolos
        if (symbol_table) {
            printf("\n--- TABLA DE SÍMBOLOS ---\n");
            formatear_tabla2(symbol_table);
        }
        
        // Mostrar archivos generados
        printf("\n--- ARCHIVOS GENERADOS ---\n");
        if (trace_file) {
            printf("• Traza de parse: %s\n", trace_file);
        }
        if (ast_file) {
            printf("• Árbol sintáctico: %s\n", ast_file);
            if (check_graphviz_installed()) {
                printf("• Imagen del árbol: %s.png\n", ast_file);
            }
        }
    } else {
        printf("❌ ANÁLISIS SINTÁCTICO: CON ERRORES\n");
        printf("Errores detectados: %d\n", error_count);
        
        // Mostrar resumen de errores
        printf("\n--- DETALLE DE ERRORES ---\n");
        for (int i = 0; i < error_count; i++) {
            printf("Error %d (Línea %d): %s\n", 
                   i + 1, errors[i].line_number, errors[i].message);
            if (errors[i].unexpected_token[0] != '\0') {
                printf("   Token: %s\n", errors[i].unexpected_token);
            }
        }
        
        // Mostrar archivos generados (aunque haya errores)
        if (trace_file) {
            printf("\n• Traza de parse (parcial): %s\n", trace_file);
        }
    }

    // 5. ESTADÍSTICAS FINALES
    printf("\n=== ESTADÍSTICAS ===\n");
    printf("Total de tokens: %d\n", toks->size);
    printf("Errores sintácticos: %d\n", error_count);
    printf("Símbolos en tabla: %d\n", symbol_table ? symbol_table->tamano : 0);
    
    if (syntax_result == SYNTAX_OK) {
        printf("Estado: ✅ CORRECTO\n");
    } else {
        printf("Estado: ❌ CON ERRORES\n");
    }

    // 6. LIMPIAR MEMORIA
    if (symbol_table) liberar_tabla(symbol_table);
    if (toks) liberar_tokenptr(toks);
    if (errors) free(errors);

    printf("\n=== PROCESO COMPLETADO ===\n");
    return syntax_result;
}