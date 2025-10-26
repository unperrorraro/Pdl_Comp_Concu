#include "estados.h"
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
        fprintf(stderr,"Error al asignar memoria a la cadena temp (realloc)\n");
        free(*string);
        exit(ERR);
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
        fprintf(stderr, "Error al duplicar cadena\n");
        exit(ERR);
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
        fprintf(stderr, "Error al duplicar cadena\n");
        exit(ERR);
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
        perror("ERROR DE REALOC");
        exit(ERR);
    }
    tokp->ptr = temp;
    tokp->ptr[tokp->size] = t;
    tokp->size++;
}

int start(FILE* fp, tokenptr* tokp){
    char c = getc(fp);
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
            fprintf(stderr, "Error al asignar memoria\n");
            exit(ERR);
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
        printf("P.R: %c\n", c);
        token t = crear_token_pr((pal_res)pr_idx);
        add_token(tokp, t);
        return OK;
    }
   
    switch (c) {
        case '\'':
            cad_capacidad = 64;
            cadena = malloc(cad_capacidad);
            if(!cadena) {
                fprintf(stderr, "Error al asignar memoria\n");
                exit(ERR);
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
            fprintf(stderr, "Caracter no reconocido: %c\n", c);
            return ERR;
    }
}

int e_1(FILE* fp, tokenptr* tokp){
    char c = getc(fp);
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
        return e_11(tokp);
    }
}

int e_2(FILE* fp, tokenptr* tokp){
    char c = getc(fp);
    if(isdigit(c)){
        decim *= 10;
        valor = valor * 10 + _valor(c);
        return e_3(fp, tokp);
    }
    else{
        ungetc(c, fp);
        return ERR;
    }
}

int e_3(FILE* fp, tokenptr* tokp){
    char c = getc(fp);
    if(isdigit(c)){
        decim *= 10;
        valor = valor * 10 + _valor(c);
        return e_3(fp, tokp);
    }
    else{
        ungetc(c, fp);
        return e_12(tokp);
    }
}

int e_4(FILE* fp, tokenptr* tokp){
    char c = getc(fp);
    if(cad_long >= cad_capacidad - 1){
        aumentar_capacidad(&cadena, &cad_capacidad);  // CORRECCIÓN
    }
    if(c == '\''){
        cadena[cad_long] = c;
        cad_long++;
        return e_13(tokp);
    }
    else{
        cadena[cad_long] = c;
        cad_long++;
        return e_4(fp, tokp);
    }
}

int e_5(FILE* fp, tokenptr* tokp){
    char c = getc(fp);
    if(cad_long >= cad_capacidad - 1){
        aumentar_capacidad(&cadena, &cad_capacidad);  // CORRECCIÓN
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
    if(c == '='){
        return e_20(tokp);
    }
    else{
        ungetc(c, fp);
        return e_19(tokp);
    }
}

int e_11(tokenptr* tokp){
    printf("int: %d\n", valor);
    token t = crear_token_int(valor);  // CORRECCIÓN: sin malloc
    add_token(tokp, t);
    return OK;
}

int e_12(tokenptr* tokp){
    valorf = (float)valor / decim;
    printf("float: %g\n", valorf);
    token t = crear_token_float(valorf);
    add_token(tokp, t);
    return OK;
}

int e_13(tokenptr* tokp){
    cadena[cad_long] = '\0';
    printf("string: %s\n", cadena);
    token t = crear_token_string(cadena);
    add_token(tokp, t);
    free(cadena);  // CORRECCIÓN: liberar después de duplicar
    cadena = NULL;
    return OK;
}

int e_14(tokenptr* tokp){
    printf("PR: %s\n", cadena);
    int pr_index = es_pal_reserv(cadena);
    if(pr_index >= 0) {
        token t = crear_token_pr((pal_res)pr_index);
        add_token(tokp, t);
    }
    free(cadena);
    cadena = NULL;
    return OK;
}

int e_14_id(tokenptr* tokp){
    printf("ID: %s con valor:%d\n", cadena, hash_ID);
    token t = crear_token_id(cadena, hash_ID);
    add_token(tokp, t);
    free(cadena);
    cadena = NULL;
    return OK;
}

int e_15(tokenptr* tokp){
    printf("PR: !\n");
    token t = crear_token_pr(NOT_T);
    add_token(tokp, t);
    return OK;
}

int e_16(tokenptr* tokp){
    printf("PR: !=\n");
    return OK;
}

int e_17(tokenptr* tokp){
    printf("PR: +\n");
    token t = crear_token_pr(SUM);
    add_token(tokp, t);
    return OK;
}

int e_18(tokenptr* tokp){
    printf("PR: ++\n");
    token t = crear_token_pr(AUTINCR);
    add_token(tokp, t);
    return OK;
}

int e_19(tokenptr* tokp){
    printf("PR: =\n");
    token t = crear_token_pr(EQ);
    add_token(tokp, t);
    return OK;
}

int e_20(tokenptr* tokp){
    printf("PR: ==\n");
    token t = crear_token_pr(COMPEQ);
    add_token(tokp, t);
    return OK;
}

int e_c1(FILE* fp){
    char c = getc(fp);
    if(c == '*'){
        return e_c2(fp);
    }
    else{
        ungetc(c, fp);
        printf("err\n");
        return ERR;
    }
}

int e_c2(FILE* fp){
    char c = getc(fp);
    if(c == '*'){
        return e_c3(fp);
    }
    else{
        return e_c2(fp);
    }
}

int e_c3(FILE* fp){
    char c = getc(fp);
    if(c == '/'){
        return e_cFIN();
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
    if(!tokens) return NULL;
    
    tokens->ptr = NULL;
    tokens->size = 0;

    char next_c;
    while((next_c = getc(fp)) != EOF){
        ungetc(next_c, fp);
        if(start(fp, tokens) == ERR) {
            fprintf(stderr, "Error procesando token\n");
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