
typedef enum {
    NOT_T, PARINI, PARFIN, SUM, AUTINCR, COMA, PCOMA, EQ, COMPEQ,
    BOOL, DO_T, FLOAT_T, FUNCT, IF_T, INT_T, LET, RD, RET, STR_T,
    VD, WHILE_T, WR, COMINI, COMFIN
} pal_res;


typedef union atributo{
    char* cadena;
    double valor;
} atributo;

typedef union ident{
    char* cadena;
    pal_res palabra_Res;
}ident;

typedef  enum typeID {TYPEINT,TYPESTR}typeID;

typedef struct token{
    typeID type;
    ident id;
    atributo atrib;
}token;

typedef struct tokenptr{
    token* ptr;
    int size;
}tokenptr;
void liberar_token(token* t);
void liberar_tokenptr(tokenptr* tokp);

int isId_tok(token T);
char* formatear_token(token* t);
