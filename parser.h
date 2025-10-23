typedef union atributo{
    char* cadena;
    double valor;
}atributo;


typedef struct token{
    char* cod;
    atributo atrib;
}token;
enum opcform {INT,FLOAT,ID,C,PR};
  enum pal_res{NOT,PARINI,PARFIN,SUM,AUTINCR,COMA,PCOMA,EQ,COMPEQ,BOOL,DO,FLOAT,FUNCT,IF,INT,LET,RD,RET,STR,VD,WHILE,WR,COMINI,COMFIN };
char* formatear_token(token* t,int opc);