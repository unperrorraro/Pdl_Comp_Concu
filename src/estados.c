#include "estados.h"
#include "error_manager.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define OK 0
#define ERR -1

/**Parte de variables globales */
int valor;
char* cadena;
int decim; 
float valorf;
int cad_capacidad;
int cad_long; 
int hash_ID;
int linea_actual = 1;  // Contador de líneas para errores

const char* tokens[] = {
    [NOT_T]   = "!",
    [PARINI]  = "(",
    [PARFIN]  = ")",
    [SUM]     = "+",
    [AUTINCR] = "++",
    [COMA]    = ",",
    [PCOMA]   = ";",
    [EQ]      = "=",
    [COMPEQ]  = "==",
    [BOOL]    = "boolean",
    [DO_T]    = "do",
    [FLOAT_T] = "float",
    [FUNCT]   = "function",
    [IF_T]    = "if",
    [INT_T]   = "int",
    [LET]     = "let",
    [RD]      = "read",
    [RET]     = "return",
    [STR_T]   = "string",
    [VD]      = "void",
    [WHILE_T] = "while",
    [WR]      = "write",
    [COMINI]  = "{",
    [COMFIN]  = "}"
};

// CORRECCIÓN: Pasar por referencia
void aumentar_capacidad(char** string, int* capacidad){
    *capacidad += 64;
    char* temp = realloc(*string, *capacidad);
    if(!temp){
        manejar_error_lexico(ERR_MEMORY, linea_actual, *string);
    }
    *string = temp;
}

int _valor(char c){
    return c - 48;
}

char* char_to_str(char c) {
    char *result = malloc(2);
    if (result) {
        result[0] = c;
        result[1] = '\0';
    }
    return result;
}

// CORRECCIÓN: Crear tokens sin malloc adicional
token crear_token_pr(pal_res pr) {
    token t;
    t.type = TYPEINT;
    t.id.palabra_Res = pr;
    t.atrib.valor = 0;
    return t;
}

token crear_token_id(char* str, int hash) {
    token t;
    t.type = TYPESTR;
    t.id.cadena = strdup(str);
    if(!t.id.cadena) {
        manejar_error_lexico(ERR_MEMORY, linea_actual, str);
    }
    t.atrib.valor = hash;
    return t;
}

token crear_token_int(int val) {
    token t;
    t.type = TYPEINT;
    t.id.palabra_Res = INT_T;
    t.atrib.valor = val;
    return t;
}

token crear_token_float(float val) {
    token t;
    t.type = TYPEINT;
    t.id.palabra_Res = FLOAT_T;
    t.atrib.valor = val;
    return t;
}

token crear_token_string(char* str) {
    token t;
    t.type = TYPEINT;
    t.id.palabra_Res = STR_T;
    t.atrib.cadena = strdup(str);
    if(!t.atrib.cadena) {
        manejar_error_lexico(ERR_MEMORY, linea_actual, str);
    }
    return t;
}

int es_token_pr(token* t) {
    if (t->type == TYPEINT) {
        return t->atrib.valor == 0;
    }
    return 0;
}

int es_token_literal(token* t) {
    if (t->type == TYPEINT && t->atrib.valor != 0) {
        return (t->id.palabra_Res == INT_T || t->id.palabra_Res == FLOAT_T);
    }
    if (t->type == TYPESTR && t->id.palabra_Res == STR_T) {
        return 1;
    }
    return 0;
}

int es_token_id(token* t) {
    if (t->type == TYPESTR) {
        return t->id.palabra_Res != STR_T;
    }
    return 0;
}

int es_pal_reserv(char* cadena){
    int a = 0, b = 23;
    while (a <= b) {
        int mid = a + (b - a) / 2;
        int res = strcmp(cadena, tokens[mid]);
        if (res == 0)
            return mid;
        if (res > 0)
            a = mid + 1;
        else
            b = mid - 1;
    }
    return -1;
}

// CORRECCIÓN: add_token simplificado
void add_token(tokenptr* tokp, token t){
    token* temp = realloc(tokp->ptr, (tokp->size + 1) * sizeof(token));
    if(!temp){
        manejar_error_lexico(ERR_MEMORY, linea_actual, "añadir token");
    }
    tokp->ptr = temp;
    tokp->ptr[tokp->size] = t;
    tokp->size++;
}

int start(FILE* fp, tokenptr* tokp){
  char* forman_tok; 
    char c = getc(fp);
    
    // Contar líneas
    if(c == '\n') linea_actual++;
    
    if(isspace(c)){
        return OK;
    }
    else if(isdigit(c)){
        valor = _valor(c);
        return e_1(fp, tokp);
    }
    else if(c == '_' || isalpha(c)){
        cad_capacidad = 64;
        cadena = malloc(cad_capacidad);
        if(!cadena) {
            manejar_error_lexico(ERR_MEMORY, linea_actual, "asignar cadena");
        }
        cadena[0] = c;
        cad_long = 1;
        hash_ID = c;
        return e_5(fp, tokp);
    }
    
    char* single_char = char_to_str(c);
    int pr_idx = es_pal_reserv(single_char);
    free(single_char);
    
    if(pr_idx > -1){
        //printf("P.R: %c\n", c);
        token t = crear_token_pr((pal_res)pr_idx);
        add_token(tokp, t);
        printf("%s\n", forman_tok = formatear_token(&t));
        free(forman_tok);
        return OK;
    }
   
    switch (c) {
        case '\'':
            cad_capacidad = 64;
            cadena = malloc(cad_capacidad);
            if(!cadena) {
                manejar_error_lexico(ERR_MEMORY, linea_actual, "asignar cadena");
            }
            cadena[0] = c;
            cad_long = 1;
            return e_4(fp, tokp);
        case '/':
            return e_c1(fp);
        case '!':
            return e_6(fp, tokp);
        case '+':
            return e_7(fp, tokp);
        case '=':
            return e_8(fp, tokp);
        default:
            // CARÁCTER DESCONOCIDO - ERROR
            char lexema[2] = {c, '\0'};
            manejar_error_lexico(ERR_UNKNOWN_TOKEN, linea_actual, lexema);
            return ERR;
    }
}

int e_1(FILE* fp, tokenptr* tokp){
    char c = getc(fp);
    if(c == '\n') linea_actual++;
    
    if(isdigit(c)){
        valor = valor * 10 + _valor(c);
        return e_1(fp, tokp);
    }
    else if(c == '.'){
        decim = 1;
        return e_2(fp, tokp);
    }
    else{
        ungetc(c, fp);
        // Verificar si hay caracteres inválidos después del número
   
        return e_11(tokp);
    }
}

int e_2(FILE* fp, tokenptr* tokp){
    char c = getc(fp);
    if(c == '\n') linea_actual++;
    
    if(isdigit(c)){
        decim *= 10;
        valor = valor * 10 + _valor(c);
        return e_3(fp, tokp);
    }
    else{
        // ERROR: float mal formado "123."
        char lexema[50];
        snprintf(lexema, 50, "%d.", valor);
        manejar_error_lexico(ERR_FLOAT_MALFORMED, linea_actual, lexema);
        return ERR;
    }
}

int e_3(FILE* fp, tokenptr* tokp){
    char c = getc(fp);
    if(c == '\n') linea_actual++;
    
    if(isdigit(c)){
        decim *= 10;
        valor = valor * 10 + _valor(c);
        return e_3(fp, tokp);
    }
    else{
        ungetc(c, fp);
        // Verificar si hay caracteres inválidos después del float
      
        return e_12(tokp);
    }
}

int e_4(FILE* fp, tokenptr* tokp){
    char c = getc(fp);
    if(c == '\n') linea_actual++;
    
    if(cad_long >= cad_capacidad - 1){
        aumentar_capacidad(&cadena, &cad_capacidad);
    }
    
    if(c == '\''){
        cadena[cad_long] = c;
        cad_long++;
        return e_13(tokp);
    }
    else if(c == EOF){
        // ERROR: cadena no cerrada
        manejar_error_lexico(ERR_STRING_UNCLOSED, linea_actual, cadena);
        return ERR;
    }
    else{
        cadena[cad_long] = c;
        cad_long++;
        return e_4(fp, tokp);
    }
}

int e_5(FILE* fp, tokenptr* tokp){
    char c = getc(fp);
    if(c == '\n') linea_actual++;
    
    if(cad_long >= cad_capacidad - 1){
        aumentar_capacidad(&cadena, &cad_capacidad);
    }
    
    if(c == '_' || isalnum(c)){
        cadena[cad_long] = c;
        cad_long++;
        hash_ID = hash_ID * 2 + c;
        return e_5(fp, tokp);
    }
    else{
        ungetc(c, fp);
        cadena[cad_long] = '\0';
        
        // Verificar si el identificador es válido
        if(isdigit(cadena[0])) {
            // ERROR: identificador empieza con dígito
            manejar_error_lexico(ERR_IDENTIFIER_INVALID, linea_actual, cadena);
        }
        
        int pr_idx = es_pal_reserv(cadena);
        if(pr_idx >= 0){
            return e_14(tokp);
        }
        else{
            return e_14_id(tokp);
        }
    }
}

int e_6(FILE* fp, tokenptr* tokp){
    char c = getc(fp);
    if(c == '\n') linea_actual++;
    
    if(c == '='){
        return e_16(tokp);
    }
    else{
        ungetc(c, fp);
        return e_15(tokp);
    }
}

int e_7(FILE* fp, tokenptr* tokp){
    char c = getc(fp);
    if(c == '\n') linea_actual++;
    
    if(c == '+'){
        return e_18(tokp);
    }
    else{
        ungetc(c, fp);
        return e_17(tokp);
    }
}

int e_8(FILE* fp, tokenptr* tokp){
    char c = getc(fp);
    if(c == '\n') linea_actual++;
    
    if(c == '='){
        return e_20(tokp);
    }
    else{
        ungetc(c, fp);
        return e_19(tokp);
    }
}

int e_11(tokenptr* tokp){
   // printf("int: %d\n", valor);
    char* forman_tok;
    token t = crear_token_int(valor);
    add_token(tokp, t);
    forman_tok = formatear_token(&t);
    printf("%s", forman_tok );
    free(forman_tok); 

    return OK;
}

int e_12(tokenptr* tokp){
    char* forman_tok;
    valorf = (float)valor / decim;
   // printf("float: %g\n", valorf);
    token t = crear_token_float(valorf);
    add_token(tokp, t);
       forman_tok = formatear_token(&t); 
  printf("%s", forman_tok );
    free(forman_tok); 

    return OK;
}

int e_13(tokenptr* tokp){
    char* forman_tok;
    cadena[cad_long] = '\0';
   // printf("string: %s\n", cadena);
    token t = crear_token_string(cadena);
    forman_tok = formatear_token(&t); 
    add_token(tokp, t);
    printf("%s", forman_tok );
    free(cadena);
    cadena = NULL;
    //free(forman_tok); 
    return OK;
}

int e_14(tokenptr* tokp){
    char* forman_tok;
   // printf("PR: %s\n", cadena);
    int pr_index = es_pal_reserv(cadena);
    if(pr_index >= 0) {
        token t = crear_token_pr((pal_res)pr_index);
        add_token(tokp, t);
       forman_tok = formatear_token(&t); 
      printf("%s\n", forman_tok );
    }
   
    free(cadena);
    cadena = NULL;
    free(forman_tok); 
    return OK;
}

int e_14_id(tokenptr* tokp){
    char* forman_tok;
   // printf("ID: %s con valor:%d\n", cadena, hash_ID);
    token t = crear_token_id(cadena, hash_ID);
    add_token(tokp, t);
       forman_tok = formatear_token(&t); 
      printf("%s\n", forman_tok );
    free(cadena);
    cadena = NULL;
    free(forman_tok); 
    return OK;
}

int e_15(tokenptr* tokp){
    char* forman_tok;
 //   printf("PR: !\n");
    token t = crear_token_pr(NOT_T);
    add_token(tokp, t);
       forman_tok = formatear_token(&t); 
      printf("%s\n", forman_tok );
    free(forman_tok); 
    return OK;
}

int e_16(tokenptr* tokp){
    char* forman_tok;
   // printf("PR: !=\n");
    token t = crear_token_pr(COMPEQ);
    add_token(tokp, t);
       forman_tok = formatear_token(&t); 
      printf("%s\n", forman_tok );
    free(forman_tok); 
    return OK;
}

int e_17(tokenptr* tokp){
    char* forman_tok;
  //  printf("PR: +\n");
    token t = crear_token_pr(SUM);
    add_token(tokp, t);
       forman_tok = formatear_token(&t); 
      printf("%s\n", forman_tok );
    free(forman_tok); 
    return OK;
}

int e_18(tokenptr* tokp){
    char* forman_tok;
   // printf("PR: ++\n");
    token t = crear_token_pr(AUTINCR);
    add_token(tokp, t);
       forman_tok = formatear_token(&t); 
      printf("%s\n", forman_tok );
    free(forman_tok); 
    return OK;
}

int e_19(tokenptr* tokp){
  //  printf("PR: =\n");
    char* forman_tok;
    token t = crear_token_pr(EQ);
    add_token(tokp, t);
       forman_tok = formatear_token(&t); 
      printf("%s\n", forman_tok );
    free(forman_tok); 
    return OK;
}

int e_20(tokenptr* tokp){
    char* forman_tok;
  //  printf("PR: ==\n");
    token t = crear_token_pr(COMPEQ);
    add_token(tokp, t);
       forman_tok = formatear_token(&t); 
      printf("%s\n", forman_tok );

    free(forman_tok); 
    return OK;
}

int e_c1(FILE* fp){
    char c = getc(fp);
    if(c == '\n') linea_actual++;
    
    if(c == '*'){
        return e_c2(fp);
    }
    else{
        ungetc(c, fp);
        char lexema[2] = "/";
        manejar_error_lexico(ERR_UNKNOWN_TOKEN, linea_actual, lexema);
        return ERR;
    }
}

int e_c2(FILE* fp){
    char c = getc(fp);
    if(c == '\n') linea_actual++;
    
    if(c == '*'){
        return e_c3(fp);
    }
    else if(c == EOF){
        // ERROR: comentario no cerrado
        manejar_error_lexico(ERR_COMMENT_UNCLOSED, linea_actual, "/*");
        return ERR;
    }
    else{
        return e_c2(fp);
    }
}

int e_c3(FILE* fp){
    char c = getc(fp);
    if(c == '\n') linea_actual++;
    
    if(c == '/'){
        return e_cFIN();
    }
    else if(c == EOF){
        // ERROR: comentario no cerrado
        manejar_error_lexico(ERR_COMMENT_UNCLOSED, linea_actual, "/*");
        return ERR;
    }
    else{
        return e_c2(fp);
    }
}

int e_cFIN(){
    printf("Comentario leído\n");
    return OK;
}

tokenptr* procesar_fichero(FILE* fp){
    tokenptr* tokens = malloc(sizeof(tokenptr));
    if(!tokens) {
        manejar_error_lexico(ERR_MEMORY, linea_actual, "crear tokenptr");
    }
    
    tokens->ptr = NULL;
    tokens->size = 0;

    char next_c;
    while((next_c = getc(fp)) != EOF){
        ungetc(next_c, fp);
        if(start(fp, tokens) == ERR) {
            // Si start retorna ERR, ya se habrá mostrado el error
            break;
        }
    }
    
    printf("\n=== Total de tokens: %d ===\n", tokens->size);
    return tokens;
}
/*int main(int argc, char const *argv[])


{
        tokenptr* tokens= malloc(sizeof(tokenptr));
        if(!tokens){return -1;}
    tokens->ptr = NULL;
    tokens->size = 0;


    
    if(argc!=3){
        fprintf(stderr,"USAGE: $%s [IN_FILE] [OUT_FILE]\n",argv[0]);
        exit(ERR);
    }

    FILE* fp=fopen(argv[1],"r");
    if(!fp){
        fprintf(stderr,"Error al abrir FILE:%s\n",argv[1]);
        exit(ERR);   
    }
    
    char next_c;
    while((next_c=getc(fp))!=EOF){
        ungetc(next_c,fp);
        start(fp,tokens);
    }
    
    fclose(fp);
    
    // Mostrar resumen
    printf("\n=== Total de tokens: %d ===\n",tokens->size);
    
    // Liberar memoria
    for(int i = 0; i < tokens->size; i++) {
        if(tokens->ptr[i].type == TYPESTR && tokens->ptr[i].id.cadena) {
            free(tokens->ptr[i].id.cadena);
        }
    }
    
    return 0;
}*/
