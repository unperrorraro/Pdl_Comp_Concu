#define _POSIX_C_SOURCE 200809L
#include "parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Variables globales del parser
tokenptr* parser_tokens = NULL;
int current_token_index = 0;
int current_line = 1;
tabla* current_symbol_table = NULL;
SyntaxError* syntax_errors = NULL;
int syntax_error_count = 0;

// Variables para VASt
#define MAX_VAST_NODES 1000
typedef struct {
    char type[64];
    char value[128];
    int line;
    int parent_index;
} VastNode;

VastNode vast_nodes[MAX_VAST_NODES];
int vast_node_count = 0;
int vast_current_parent = -1;

// Inicializar generador VASt
void init_vast_generator() {
    vast_node_count = 0;
    vast_current_parent = -1;
}

// Añadir nodo VASt
void vast_add_node(const char* node_type, const char* value, int line) {
    if (vast_node_count < MAX_VAST_NODES) {
        strncpy(vast_nodes[vast_node_count].type, node_type, 63);
        if (value) {
            strncpy(vast_nodes[vast_node_count].value, value, 127);
        } else {
            vast_nodes[vast_node_count].value[0] = '\0';
        }
        vast_nodes[vast_node_count].line = line;
        vast_nodes[vast_node_count].parent_index = vast_current_parent;
        vast_node_count++;
    }
}

void vast_start_children(const char* parent_type) {
    for (int i = vast_node_count - 1; i >= 0; i--) {
        if (strcmp(vast_nodes[i].type, parent_type) == 0) {
            vast_current_parent = i;
            break;
        }
    }
}

void vast_end_children() {
    vast_current_parent = -1;
}

// Guardar AST en formato DOT
void save_ast_to_file(const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Error: No se pudo crear archivo AST %s\n", filename);
        return;
    }
    
    fprintf(file, "digraph AST {\n");
    fprintf(file, "  node [shape=box, fontname=\"Arial\"];\n");
    fprintf(file, "  rankdir=TB;\n\n");
    
    // Generar nodos
    for (int i = 0; i < vast_node_count; i++) {
        char label[256];
        if (vast_nodes[i].value[0] != '\0') {
            snprintf(label, sizeof(label), "%s\\n%s", vast_nodes[i].type, vast_nodes[i].value);
        } else {
            snprintf(label, sizeof(label), "%s", vast_nodes[i].type);
        }
        fprintf(file, "  node%d [label=\"%s\"];\n", i, label);
    }
    
    fprintf(file, "\n");
    
    // Generar conexiones
    for (int i = 0; i < vast_node_count; i++) {
        if (vast_nodes[i].parent_index != -1) {
            fprintf(file, "  node%d -> node%d;\n", vast_nodes[i].parent_index, i);
        }
    }
    
    fprintf(file, "}\n");
    fclose(file);
    printf("Árbol AST guardado en: %s\n", filename);
}

// Inicializar el parser
void init_parser(tokenptr* tokens) {
    parser_tokens = tokens;
    current_token_index = 0;
    current_line = 1;
    current_symbol_table = create_table("global");
    syntax_errors = NULL;
    syntax_error_count = 0;
    init_vast_generator();
}

// Obtener token actual
token* get_current_token() {
    if (!parser_tokens || current_token_index >= parser_tokens->size) {
        return NULL;
    }
    return &parser_tokens->ptr[current_token_index];
}

// Ver siguiente token sin consumirlo
token* peek_next_token() {
    if (!parser_tokens || current_token_index + 1 >= parser_tokens->size) {
        return NULL;
    }
    return &parser_tokens->ptr[current_token_index + 1];
}

// Verificar y consumir token esperado
int match(pal_res expected) {
    token* current = get_current_token();
    
    if (current && es_token_pr(current) && current->id.palabra_Res == expected) {
        current_token_index++;
        return 1;
    }
    return 0;
}

// Manejo de errores sintácticos
void report_syntax_error(SyntaxErrorType error_type, const char* message, token* t) {
    syntax_errors = realloc(syntax_errors, (syntax_error_count + 1) * sizeof(SyntaxError));
    SyntaxError* error = &syntax_errors[syntax_error_count];
    
    error->line_number = current_line;
    error->type = error_type;
    strncpy(error->message, message, 255);
    
    if (t) {
        char* token_str = formatear_token(t);
        strncpy(error->unexpected_token, token_str, 63);
        free(token_str);
    } else {
        error->unexpected_token[0] = '\0';
    }
    
    syntax_error_count++;
    
    fprintf(stderr, "ERROR SINTÁCTICO (Línea %d): %s\n", error->line_number, message);
    if (t && error->unexpected_token[0] != '\0') {
        fprintf(stderr, "  Token inesperado: %s\n", error->unexpected_token);
    }
}

// PROGRAMA → DECLARATION-LIST
int program() {
    printf("Analizando: program -> declaration_list\n");
    trace_production(1); // Programa -> DeclaracionLista
    vast_add_node("Program", NULL, current_line);
    vast_start_children("Program");
    
    int result = declaration_list();
    
    vast_end_children();
    return result;
}

// DECLARATION-LIST → DECLARATION DECLARATION-LIST | ε
int declaration_list() {
    printf("Analizando: declaration_list\n");
    
    token* current = get_current_token();
    if (current && 
        ((es_token_pr(current) && current->id.palabra_Res == LET) ||
         (es_token_pr(current) && current->id.palabra_Res == FUNCT))) {
        
        trace_production(2); // DeclaracionLista -> Declaracion DeclaracionLista
        
        if (declaration() == SYNTAX_ERROR) {
            return SYNTAX_ERROR;
        }
        if (declaration_list() == SYNTAX_ERROR) {
            return SYNTAX_ERROR;
        }
    } else {
        trace_production(3); // DeclaracionLista -> Lambda
    }
    
    return SYNTAX_OK;
}

// DECLARATION → VAR-DECLARATION | FUN-DECLARATION
int declaration() {
    printf("Analizando: declaration\n");
    
    token* current = get_current_token();
    if (!current) {
        report_syntax_error(ERR_UNEXPECTED_TOKEN, "Se esperaba declaración", NULL);
        return SYNTAX_ERROR;
    }
    
    if (es_token_pr(current) && current->id.palabra_Res == LET) {
        trace_production(4); // Declaracion -> VarDeclaracion
        return var_declaration();
    }
    else if (es_token_pr(current) && current->id.palabra_Res == FUNCT) {
        trace_production(5); // Declaracion -> FunDeclaracion
        return fun_declaration();
    }
    else {
        report_syntax_error(ERR_UNEXPECTED_TOKEN, "Se esperaba 'let' o 'function'", current);
        return SYNTAX_ERROR;
    }
}

// VAR-DECLARATION → LET TYPE-SPECIFIER ID ;
int var_declaration() {
    printf("Analizando: var_declaration\n");
    trace_production(6); // VarDeclaracion -> let Tipo ID ;
    vast_add_node("VarDeclaration", NULL, current_line);
    
    // LET
    if (!match(LET)) {
        report_syntax_error(ERR_UNEXPECTED_TOKEN, "Se esperaba 'let'", get_current_token());
        return SYNTAX_ERROR;
    }
    
    // TYPE-SPECIFIER
    token type_token;
    vast_add_node("Type", NULL, current_line);
    vast_start_children("Type");
    if (type_specifier(&type_token) == SYNTAX_ERROR) {
        vast_end_children();
        return SYNTAX_ERROR;
    }
    vast_end_children();
    
    // ID
    token* id_token = get_current_token();
    if (!id_token || !es_token_id(id_token)) {
        report_syntax_error(ERR_MISSING_IDENTIFIER, "Se esperaba un identificador", id_token);
        return SYNTAX_ERROR;
    }
    
    char* id_str = formatear_token(id_token);
    vast_add_node("Identifier", id_str, current_line);
    free(id_str);
    
    current_token_index++;
    
    // ;
    if (!match(PCOMA)) {
        report_syntax_error(ERR_MISSING_SEMICOLON, "Se esperaba ';'", get_current_token());
        return SYNTAX_ERROR;
    }
    
    return SYNTAX_OK;
}

// FUN-DECLARATION → FUNCTION TYPE-SPECIFIER ID ( PARAMS ) COMPOUND-STMT
int fun_declaration() {
    printf("Analizando: fun_declaration\n");
    trace_production(7); // FunDeclaracion -> function Tipo ID ( Parametros ) SentenciaCompuesta
    vast_add_node("FunctionDeclaration", NULL, current_line);
    
    // FUNCTION
    if (!match(FUNCT)) {
        report_syntax_error(ERR_UNEXPECTED_TOKEN, "Se esperaba 'function'", get_current_token());
        return SYNTAX_ERROR;
    }
    
    // TYPE-SPECIFIER
    token type_token;
    vast_add_node("ReturnType", NULL, current_line);
    vast_start_children("ReturnType");
    if (type_specifier(&type_token) == SYNTAX_ERROR) {
        vast_end_children();
        return SYNTAX_ERROR;
    }
    vast_end_children();
    
    // ID
    token* id_token = get_current_token();
    if (!id_token || !es_token_id(id_token)) {
        report_syntax_error(ERR_MISSING_IDENTIFIER, "Se esperaba un identificador de función", id_token);
        return SYNTAX_ERROR;
    }
    
    char* id_str = formatear_token(id_token);
    vast_add_node("FunctionName", id_str, current_line);
    free(id_str);
    
    current_token_index++;
    
    // Añadir función a tabla de símbolos
    simbolo* func_sym = add_func(current_symbol_table, *id_token, type_token);
    tabla* saved_table = current_symbol_table;
    current_symbol_table = func_sym->puntero_tabla;
    
    // (
    if (!match(PARINI)) {
        report_syntax_error(ERR_MISSING_PAREN, "Se esperaba '('", get_current_token());
        current_symbol_table = saved_table;
        return SYNTAX_ERROR;
    }
    
    // PARAMS
    trace_production(13); // Parametros -> ListaParametros (asumimos esta)
    vast_add_node("Parameters", NULL, current_line);
    vast_start_children("Parameters");
    if (params() == SYNTAX_ERROR) {
        vast_end_children();
        current_symbol_table = saved_table;
        return SYNTAX_ERROR;
    }
    vast_end_children();
    
    // )
    if (!match(PARFIN)) {
        report_syntax_error(ERR_MISSING_PAREN, "Se esperaba ')'", get_current_token());
        current_symbol_table = saved_table;
        return SYNTAX_ERROR;
    }
    
    // COMPOUND-STMT
    if (compound_stmt() == SYNTAX_ERROR) {
        current_symbol_table = saved_table;
        return SYNTAX_ERROR;
    }
    
    current_symbol_table = saved_table;
    return SYNTAX_OK;
}

// TYPE-SPECIFIER → INT | FLOAT | BOOLEAN | STRING | VOID
int type_specifier(token* type_token) {
    printf("Analizando: type_specifier\n");
    
    token* current = get_current_token();
    if (!current || !es_token_pr(current)) {
        report_syntax_error(ERR_MISSING_TYPE, "Se esperaba un tipo de dato", current);
        return SYNTAX_ERROR;
    }
    
    pal_res type = current->id.palabra_Res;
    
    // Trazar según el tipo
    switch (type) {
        case INT_T: 
            trace_production(8); // Tipo -> int
            vast_add_node("TypeSpecifier", "int", current_line);
            break;
        case FLOAT_T: 
            trace_production(9); // Tipo -> float
            vast_add_node("TypeSpecifier", "float", current_line);
            break;
        case BOOL: 
            trace_production(10); // Tipo -> boolean
            vast_add_node("TypeSpecifier", "boolean", current_line);
            break;
        case STR_T: 
            trace_production(11); // Tipo -> string
            vast_add_node("TypeSpecifier", "string", current_line);
            break;
        case VD: 
            trace_production(12); // Tipo -> void
            vast_add_node("TypeSpecifier", "void", current_line);
            break;
        default:
            report_syntax_error(ERR_MISSING_TYPE, "Tipo de dato no válido", current);
            return SYNTAX_ERROR;
    }
    
    *type_token = *current;
    current_token_index++;
    return SYNTAX_OK;
}

// PARAMS → PARAM-LIST | VOID | ε
int params() {
    printf("Analizando: params\n");
    
    token* current = get_current_token();
    if (!current) {
        trace_production(15); // Parametros -> Lambda
        return SYNTAX_OK;
    }
    
    // Si encontramos inmediatamente ')', son parámetros vacíos
    if (es_token_pr(current) && current->id.palabra_Res == PARFIN) {
        trace_production(15); // Parametros -> Lambda
        return SYNTAX_OK;
    }
    
    // VOID
    if (es_token_pr(current) && current->id.palabra_Res == VD) {
        trace_production(14); // Parametros -> void
        vast_add_node("VoidParam", "void", current_line);
        current_token_index++;
        return SYNTAX_OK;
    }
    
    // PARAM-LIST
    trace_production(13); // Parametros -> ListaParametros
    return param_list();
}

// PARAM-LIST → PARAM | PARAM , PARAM-LIST
int param_list() {
    printf("Analizando: param_list\n");
    
    trace_production(16); // ListaParametros -> Parametro
    if (param() == SYNTAX_ERROR) {
        return SYNTAX_ERROR;
    }
    
    while (get_current_token() && es_token_pr(get_current_token()) && 
           get_current_token()->id.palabra_Res == COMA) {
        trace_production(17); // ListaParametros -> Parametro , ListaParametros
        match(COMA);
        if (param() == SYNTAX_ERROR) {
            return SYNTAX_ERROR;
        }
    }
    
    return SYNTAX_OK;
}

// PARAM → TYPE-SPECIFIER ID
int param() {
    printf("Analizando: param\n");
    trace_production(18); // Parametro -> Tipo ID
    vast_add_node("Parameter", NULL, current_line);
    
    // TYPE-SPECIFIER
    token type_token;
    vast_add_node("ParamType", NULL, current_line);
    vast_start_children("ParamType");
    if (type_specifier(&type_token) == SYNTAX_ERROR) {
        vast_end_children();
        return SYNTAX_ERROR;
    }
    vast_end_children();
    
    // ID
    token* id_token = get_current_token();
    if (!id_token || !es_token_id(id_token)) {
        report_syntax_error(ERR_MISSING_IDENTIFIER, "Se esperaba identificador de parámetro", id_token);
        return SYNTAX_ERROR;
    }
    
    char* id_str = formatear_token(id_token);
    vast_add_node("ParamName", id_str, current_line);
    free(id_str);
    
    // Añadir parámetro a tabla local
    add_var(current_symbol_table, *id_token, type_token);
    
    current_token_index++;
    return SYNTAX_OK;
}

// COMPOUND-STMT → { LOCAL-DECLARATIONS STATEMENT-LIST }
int compound_stmt() {
    printf("Analizando: compound_stmt\n");
    trace_production(19); // SentenciaCompuesta -> { DeclaracionesLocales ListaSentencias }
    vast_add_node("CompoundStatement", NULL, current_line);
    
    // {
    if (!match(COMINI)) {
        report_syntax_error(ERR_MISSING_BRACE, "Se esperaba '{'", get_current_token());
        return SYNTAX_ERROR;
    }
    
    // LOCAL-DECLARATIONS
    vast_add_node("LocalDeclarations", NULL, current_line);
    vast_start_children("LocalDeclarations");
    if (local_declarations() == SYNTAX_ERROR) {
        vast_end_children();
        return SYNTAX_ERROR;
    }
    vast_end_children();
    
    // STATEMENT-LIST
    vast_add_node("StatementList", NULL, current_line);
    vast_start_children("StatementList");
    if (statement_list() == SYNTAX_ERROR) {
        vast_end_children();
        return SYNTAX_ERROR;
    }
    vast_end_children();
    
    // }
    if (!match(COMFIN)) {
        report_syntax_error(ERR_MISSING_BRACE, "Se esperaba '}'", get_current_token());
        return SYNTAX_ERROR;
    }
    
    return SYNTAX_OK;
}

// LOCAL-DECLARATIONS → ε | VAR-DECLARATION LOCAL-DECLARATIONS
int local_declarations() {
    printf("Analizando: local_declarations\n");
    
    token* current = get_current_token();
    if (current && es_token_pr(current) && current->id.palabra_Res == LET) {
        trace_production(21); // DeclaracionesLocales -> VarDeclaracion DeclaracionesLocales
        if (var_declaration() == SYNTAX_ERROR) {
            return SYNTAX_ERROR;
        }
        if (local_declarations() == SYNTAX_ERROR) {
            return SYNTAX_ERROR;
        }
    } else {
        trace_production(20); // DeclaracionesLocales -> Lambda
    }
    
    return SYNTAX_OK;
}

// STATEMENT-LIST → ε | STATEMENT STATEMENT-LIST
int statement_list() {
    printf("Analizando: statement_list\n");
    
    token* current = get_current_token();
    if (current && current->id.palabra_Res != COMFIN) {
        trace_production(23); // ListaSentencias -> Sentencia ListaSentencias
        if (statement() == SYNTAX_ERROR) {
            return SYNTAX_ERROR;
        }
        if (statement_list() == SYNTAX_ERROR) {
            return SYNTAX_ERROR;
        }
    } else {
        trace_production(22); // ListaSentencias -> Lambda
    }
    
    return SYNTAX_OK;
}

// STATEMENT → EXPRESSION-STMT | COMPOUND-STMT | SELECTION-STMT | ITERATION-STMT | RETURN-STMT
int statement() {
    printf("Analizando: statement\n");
    
    token* current = get_current_token();
    if (!current) return SYNTAX_ERROR;
    
    if (es_token_pr(current) && current->id.palabra_Res == COMINI) {
        trace_production(25); // Sentencia -> SentenciaCompuesta
        return compound_stmt();
    }
    else if (es_token_pr(current) && current->id.palabra_Res == IF_T) {
        trace_production(26); // Sentencia -> SentenciaSeleccion
        return selection_stmt();
    }
    else if (es_token_pr(current) && current->id.palabra_Res == WHILE_T) {
        trace_production(27); // Sentencia -> SentenciaIteracion
        return iteration_stmt();
    }
    else if (es_token_pr(current) && current->id.palabra_Res == RET) {
        trace_production(28); // Sentencia -> SentenciaRetorno
        return return_stmt();
    }
    else {
        trace_production(24); // Sentencia -> ExpresionSentencia
        return expression_stmt();
    }
}

// EXPRESSION-STMT → EXPRESSION ; | ;
int expression_stmt() {
    printf("Analizando: expression_stmt\n");
    
    token* current = get_current_token();
    
    // ;
    if (es_token_pr(current) && current->id.palabra_Res == PCOMA) {
        trace_production(30); // ExpresionSentencia -> ;
        current_token_index++;
        return SYNTAX_OK;
    }
    // EXPRESSION ;
    else {
        trace_production(29); // ExpresionSentencia -> Expresion ;
        vast_add_node("ExpressionStatement", NULL, current_line);
        if (expression() == SYNTAX_ERROR) {
            return SYNTAX_ERROR;
        }
        if (!match(PCOMA)) {
            report_syntax_error(ERR_MISSING_SEMICOLON, "Se esperaba ';'", get_current_token());
            return SYNTAX_ERROR;
        }
    }
    
    return SYNTAX_OK;
}

// SELECTION-STMT → IF ( EXPRESSION ) STATEMENT | IF ( EXPRESSION ) STATEMENT ELSE STATEMENT
int selection_stmt() {
    printf("Analizando: selection_stmt\n");
    
    // Usar producción simple sin buscar else
    trace_production(31); // SentenciaSeleccion -> if ( Expresion ) Sentencia
    vast_add_node("IfStatement", NULL, current_line);
    
    // IF
    if (!match(IF_T)) {
        report_syntax_error(ERR_UNEXPECTED_TOKEN, "Se esperaba 'if'", get_current_token());
        return SYNTAX_ERROR;
    }
    
    // (
    if (!match(PARINI)) {
        report_syntax_error(ERR_MISSING_PAREN, "Se esperaba '('", get_current_token());
        return SYNTAX_ERROR;
    }
    
    // EXPRESSION
    vast_add_node("Condition", NULL, current_line);
    vast_start_children("Condition");
    if (expression() == SYNTAX_ERROR) {
        vast_end_children();
        return SYNTAX_ERROR;
    }
    vast_end_children();
    
    // )
    if (!match(PARFIN)) {
        report_syntax_error(ERR_MISSING_PAREN, "Se esperaba ')'", get_current_token());
        return SYNTAX_ERROR;
    }
    
    // STATEMENT
    vast_add_node("ThenBranch", NULL, current_line);
    vast_start_children("ThenBranch");
    if (statement() == SYNTAX_ERROR) {
        vast_end_children();
        return SYNTAX_ERROR;
    }
    vast_end_children();
    
    // ELSE STATEMENT (opcional) - manejo simple
    token* current = get_current_token();
    if (current && es_token_pr(current) && current->id.palabra_Res == ELSE_T) {
        trace_production(32); // Cambiar a producción con else
        current_token_index++;
        vast_add_node("ElseBranch", NULL, current_line);
        vast_start_children("ElseBranch");
        if (statement() == SYNTAX_ERROR) {
            vast_end_children();
            return SYNTAX_ERROR;
        }
        vast_end_children();
    }
    
    return SYNTAX_OK;
}

// ITERATION-STMT → WHILE ( EXPRESSION ) STATEMENT
int iteration_stmt() {
    printf("Analizando: iteration_stmt\n");
    trace_production(33); // SentenciaIteracion -> while ( Expresion ) Sentencia
    vast_add_node("WhileStatement", NULL, current_line);
    
    // WHILE
    if (!match(WHILE_T)) {
        report_syntax_error(ERR_UNEXPECTED_TOKEN, "Se esperaba 'while'", get_current_token());
        return SYNTAX_ERROR;
    }
    
    // (
    if (!match(PARINI)) {
        report_syntax_error(ERR_MISSING_PAREN, "Se esperaba '('", get_current_token());
        return SYNTAX_ERROR;
    }
    
    // EXPRESSION
    vast_add_node("Condition", NULL, current_line);
    vast_start_children("Condition");
    if (expression() == SYNTAX_ERROR) {
        vast_end_children();
        return SYNTAX_ERROR;
    }
    vast_end_children();
    
    // )
    if (!match(PARFIN)) {
        report_syntax_error(ERR_MISSING_PAREN, "Se esperaba ')'", get_current_token());
        return SYNTAX_ERROR;
    }
    
    // STATEMENT
    vast_add_node("Body", NULL, current_line);
    vast_start_children("Body");
    if (statement() == SYNTAX_ERROR) {
        vast_end_children();
        return SYNTAX_ERROR;
    }
    vast_end_children();
    
    return SYNTAX_OK;
}

// RETURN-STMT → RETURN ; | RETURN EXPRESSION ;
int return_stmt() {
    printf("Analizando: return_stmt\n");
    
    token* current = get_current_token();
    
    // Siempre empezar con producción simple
    trace_production(34); // SentenciaRetorno -> return ;
    vast_add_node("ReturnStatement", NULL, current_line);
    
    // RETURN
    if (!match(RET)) {
        report_syntax_error(ERR_UNEXPECTED_TOKEN, "Se esperaba 'return'", get_current_token());
        return SYNTAX_ERROR;
    }
    
    current = get_current_token();
    
    // Si hay expresión, cambiar a producción con expresión
    if (current && !(es_token_pr(current) && current->id.palabra_Res == PCOMA)) {
        trace_production(35); // Cambiar a SentenciaRetorno -> return Expresion ;
        vast_add_node("ReturnValue", NULL, current_line);
        vast_start_children("ReturnValue");
        if (expression() == SYNTAX_ERROR) {
            vast_end_children();
            return SYNTAX_ERROR;
        }
        vast_end_children();
    }
    
    // ;
    if (!match(PCOMA)) {
        report_syntax_error(ERR_MISSING_SEMICOLON, "Se esperaba ';'", get_current_token());
        return SYNTAX_ERROR;
    }
    
    return SYNTAX_OK;
}

// EXPRESSION → ID = EXPRESSION | SIMPLE-EXPRESSION
int expression() {
    printf("Analizando: expression\n");
    
    token* current = get_current_token();
    token* next = peek_next_token();
    
    // ID = EXPRESSION
    if (es_token_id(current) && next && es_token_pr(next) && next->id.palabra_Res == EQ) {
        trace_production(36); // Expresion -> ID = Expresion
        vast_add_node("Assignment", NULL, current_line);
        
        // ID
        char* id_str = formatear_token(current);
        vast_add_node("LeftHandSide", id_str, current_line);
        free(id_str);
        current_token_index++;
        
        // =
        current_token_index++;
        
        // EXPRESSION
        vast_add_node("RightHandSide", NULL, current_line);
        vast_start_children("RightHandSide");
        int result = expression();
        vast_end_children();
        return result;
    }
    // SIMPLE-EXPRESSION
    else {
        trace_production(37); // Expresion -> ExpresionSimple
        return simple_expression();
    }
}

// SIMPLE-EXPRESSION → ADDITIVE-EXPRESSION | ADDITIVE-EXPRESSION RELOP ADDITIVE-EXPRESSION
int simple_expression() {
    printf("Analizando: simple_expression\n");
    
    // Primera parte: ExpresionAditiva
    trace_production(38); // ExpresionSimple -> ExpresionAditiva
    if (additive_expression() == SYNTAX_ERROR) {
        return SYNTAX_ERROR;
    }
    
    token* current = get_current_token();
    
    // RELOP (== o !=)
    if (current && es_token_pr(current) && 
        (current->id.palabra_Res == COMPEQ || current->id.palabra_Res == NOTEQ)) {
        
        const char* op_str = (current->id.palabra_Res == COMPEQ) ? "==" : "!=";
        vast_add_node("BinaryOperation", op_str, current_line);
        
        // Trazar la producción correcta
        if (current->id.palabra_Res == COMPEQ) {
            trace_production(39); // ExpresionSimple -> ExpresionAditiva == ExpresionAditiva
        } else {
            trace_production(40); // ExpresionSimple -> ExpresionAditiva != ExpresionAditiva
        }
        
        current_token_index++;
        
        // Segunda parte: ExpresionAditiva
        if (additive_expression() == SYNTAX_ERROR) {
            return SYNTAX_ERROR;
        }
    }
    
    return SYNTAX_OK;
}

// ADDITIVE-EXPRESSION → TERM | ADDITIVE-EXPRESSION ADDOP TERM
int additive_expression() {
    printf("Analizando: additive_expression\n");
    
    // Primer término
    trace_production(41); // ExpresionAditiva -> Termino
    if (term() == SYNTAX_ERROR) {
        return SYNTAX_ERROR;
    }
    
    token* current = get_current_token();
    
    // ADDOP (+) repetido
    while (current && es_token_pr(current) && current->id.palabra_Res == SUM) {
        trace_production(42); // ExpresionAditiva -> ExpresionAditiva + Termino
        vast_add_node("BinaryOperation", "+", current_line);
        
        current_token_index++;
        if (term() == SYNTAX_ERROR) {
            return SYNTAX_ERROR;
        }
        current = get_current_token();
    }
    
    return SYNTAX_OK;
}

// TERM → FACTOR | TERM MULOP FACTOR
int term() {
    printf("Analizando: term\n");
    
    trace_production(43); // Termino -> Factor
    if (factor() == SYNTAX_ERROR) {
        return SYNTAX_ERROR;
    }
    
    return SYNTAX_OK;
}

// FACTOR → ( EXPRESSION ) | ID | ID ( ARGS ) | NUM | STRING
int factor() {
    printf("Analizando: factor\n");
    
    token* current = get_current_token();
    if (!current) {
        report_syntax_error(ERR_INVALID_EXPRESSION, "Se esperaba un factor", NULL);
        return SYNTAX_ERROR;
    }
    
    // ( EXPRESSION )
    if (es_token_pr(current) && current->id.palabra_Res == PARINI) {
        trace_production(44); // Factor -> ( Expresion )
        vast_add_node("Parenthesized", NULL, current_line);
        
        current_token_index++;
        
        vast_start_children("Parenthesized");
        if (expression() == SYNTAX_ERROR) {
            vast_end_children();
            return SYNTAX_ERROR;
        }
        vast_end_children();
        
        if (!match(PARFIN)) {
            report_syntax_error(ERR_MISSING_PAREN, "Se esperaba ')'", get_current_token());
            return SYNTAX_ERROR;
        }
    }
    // ID ( ARGS ) - llamada a función
    else if (es_token_id(current)) {
        token* next = peek_next_token();
        if (next && es_token_pr(next) && next->id.palabra_Res == PARINI) {
            trace_production(46); // Factor -> ID ( Argumentos )
            return call();
        }
        // ID simple
        else {
            trace_production(45); // Factor -> ID
            char* id_str = formatear_token(current);
            vast_add_node("Identifier", id_str, current_line);
            free(id_str);
            current_token_index++;
        }
    }
    // NUM (entero o float)
    else if (es_token_literal(current) && 
             (current->id.palabra_Res == INT_T || current->id.palabra_Res == FLOAT_T)) {
        trace_production(47); // Factor -> NUMERO
        char* num_str = formatear_token(current);
        vast_add_node("Number", num_str, current_line);
        free(num_str);
        current_token_index++;
    }
    // STRING
    else if (es_token_literal(current) && current->id.palabra_Res == STR_T) {
        trace_production(48); // Factor -> CADENA
        char* str_val = formatear_token(current);
        vast_add_node("String", str_val, current_line);
        free(str_val);
        current_token_index++;
    }
    else {
        report_syntax_error(ERR_INVALID_EXPRESSION, "Factor no válido", current);
        return SYNTAX_ERROR;
    }
    
    return SYNTAX_OK;
}

// CALL → ID ( ARGS )
int call() {
    printf("Analizando: call\n");
    trace_production(49); // Llamada -> ID ( Argumentos )
    vast_add_node("FunctionCall", NULL, current_line);
    
    // ID
    token* id_token = get_current_token();
    if (!id_token || !es_token_id(id_token)) {
        report_syntax_error(ERR_MISSING_IDENTIFIER, "Se esperaba un identificador", id_token);
        return SYNTAX_ERROR;
    }
    
    char* id_str = formatear_token(id_token);
    vast_add_node("FunctionName", id_str, current_line);
    free(id_str);
    
    current_token_index++;
    
    // (
    if (!match(PARINI)) {
        report_syntax_error(ERR_MISSING_PAREN, "Se esperaba '('", get_current_token());
        return SYNTAX_ERROR;
    }
    
    // ARGS
    vast_add_node("Arguments", NULL, current_line);
    vast_start_children("Arguments");
    
    token* current_after_paren = get_current_token();
    if (current_after_paren && es_token_pr(current_after_paren) && 
        current_after_paren->id.palabra_Res == PARFIN) {
        trace_production(51); // Argumentos -> Lambda
    } else {
        trace_production(50); // Argumentos -> ListaArgumentos
        if (arg_list() == SYNTAX_ERROR) {
            vast_end_children();
            return SYNTAX_ERROR;
        }
    }
    
    vast_end_children();
    
    // )
    if (!match(PARFIN)) {
        report_syntax_error(ERR_MISSING_PAREN, "Se esperaba ')'", get_current_token());
        return SYNTAX_ERROR;
    }
    
    return SYNTAX_OK;
}

// ARGS → ARG-LIST | ε
int args() {
    printf("Analizando: args\n");
    
    token* current = get_current_token();
    if (current && es_token_pr(current) && current->id.palabra_Res == PARFIN) {
        trace_production(51); // Argumentos -> Lambda
        return SYNTAX_OK; // ε
    }
    
    trace_production(50); // Argumentos -> ListaArgumentos
    return arg_list();
}

// ARG-LIST → EXPRESSION | EXPRESSION , ARG-LIST
int arg_list() {
    printf("Analizando: arg_list\n");
    
    trace_production(52); // ListaArgumentos -> Expresion
    if (expression() == SYNTAX_ERROR) {
        return SYNTAX_ERROR;
    }
    
    token* current = get_current_token();
    while (current && es_token_pr(current) && current->id.palabra_Res == COMA) {
        trace_production(53); // ListaArgumentos -> Expresion , ListaArgumentos
        match(COMA);
        if (expression() == SYNTAX_ERROR) {
            return SYNTAX_ERROR;
        }
        current = get_current_token();
    }
    
    return SYNTAX_OK;
}

// Función principal del parser
int parse_program(tokenptr* tokens, tabla** symbol_table, SyntaxError** errors, int* error_count, const char* trace_filename) {
    printf("=== INICIANDO ANÁLISIS SINTÁCTICO ===\n");
    
    // INICIALIZAR SISTEMA DE TRAZAS - ESTO ES CLAVE
    if (trace_filename) {
        printf("Inicializando sistema de trazas: %s\n", trace_filename);
        init_trace_system(trace_filename);
    }
    
    init_parser(tokens);
    
    if (program() == SYNTAX_ERROR) {
        printf("=== ANÁLISIS SINTÁCTICO: ERROR ===\n");
        *errors = syntax_errors;
        *error_count = syntax_error_count;
        if (trace_filename) {
            close_trace_system();
        }
        return SYNTAX_ERROR;
    }
    
    // Verificar que se consumieron todos los tokens
    if (current_token_index < tokens->size) {
        token* remaining = get_current_token();
        report_syntax_error(ERR_UNEXPECTED_TOKEN, "Tokens adicionales no esperados", remaining);
        printf("=== ANÁLISIS SINTÁCTICO: ERROR ===\n");
        *errors = syntax_errors;
        *error_count = syntax_error_count;
        if (trace_filename) {
            close_trace_system();
        }
        return SYNTAX_ERROR;
    }
    
    *symbol_table = current_symbol_table;
    *errors = syntax_errors;
    *error_count = syntax_error_count;
    
    // Finalizar sistema de trazas
    if (trace_filename) {
        close_trace_system();
    }
    
    printf("=== ANÁLISIS SINTÁCTICO: CORRECTO ===\n");
    printf("Total de tokens procesados: %d\n", current_token_index);
    
    return SYNTAX_OK;
}