typedef union atributo{
    char* cadena;
    double valor;
}atributo;


typedef struct token{
    char* cod;
    atributo atrib;
}token;
enum opcform {INT,FLOAT,ID,C,PR,VOID};
char* formatear_token(token* t,int opc);