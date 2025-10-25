#include "estados.h"
#include "token.h"

#define OK 0
#define ERR -1

/**Parte de variables globales */
int valor;char* cadena;int decim; float valorf;int cad_capacidad;int cad_long; int hash_ID;

/**Variable global para trabajar con FILE_IN y FILE_OUT */
FILE* f_IN; FILE* f_OUT;


char car_reserv[]={'(',')',',',';','{','}'};//6
char* palreserv[] = {
    "boolean", "do", "float", "function", "if", "int", 
    "let", "read", "return", "return", "string", "void", "while", "write"
};//14


void aumentar_capacidad(char* string){
     char* temp = realloc(string,cad_long+64);
    if(!temp){
        fprintf(stderr,"Error al asignar memoria a la cadena temp (realloc)");
        free(temp);
        exit(ERR);
    }
    string=temp;
}

/**Devuelve el valor numérico del caracter
 * (Solo aplica para dígitos d)
 */
int _valor(char c){
    return c-48;
}

/**Analiza si car es caracter reservado
 * 
 * return: 1 si TRUE, 0 si FALSE
 */
int es_car_reserv(char car){
    int a,b;
    a=0;b=5;
    while (a <= b) {
        int mid = a + (b - a) / 2;
        if (car == car_reserv[mid])
            return 1;
        if (car > car_reserv[mid])
            a = mid + 1;
        else
            b = mid - 1;
    }
    return 0;
}

/**Analiza si una cadena es palabra reservada
 * 
 * return: 1 si TRUE, 0 si FALSE
 */
int es_pal_reserv(char* cadena){
    int a,b;
    a=0;b=13;
    while (a <= b) {
        int mid = a + (b - a) / 2;
        int res = strcmp(cadena,palreserv[mid]);
        if (res == 0)
            return 1;
        if (res > 0)
            a = mid + 1;
        else
            b = mid - 1;
    }
    return 0;
}


int start(FILE* fp){
    char c = getc(fp);
    if(isspace(c)){
        return OK;
    }
    else if(isdigit(c)){
        valor=_valor(c);
        return e_1(fp);
    }
    else if(c=='\''){
        cad_capacidad=64;
        cadena = malloc(cad_capacidad);
        cadena[0]=c; /*AKA ' */
        cad_long=1;
        return e_4(fp);
    }
    else if(c=='_' || isalpha(c)){
        cad_capacidad=64;
        cadena = malloc(cad_capacidad);
        cadena[0]=c;
        cad_long=1;
        hash_ID=c;
        return e_5(fp);
    }
    else if(es_car_reserv(c)){
        printf("P.R: %c\n",c);
        token t;
        char c_c[] = {c,'\0'};
        t.cod=c_c;
        char* tkn=formatear_token(&t,PR);
        printf("%s\n",tkn);
        fprintf(f_OUT,"%s\n",tkn);
        free(tkn);
        return OK;
    }
    else if(c=='/'){
        return e_c1(fp);
    }
    switch (c)
    {
    case '!':
        return e_6(fp);
        break;
    
    case '+':
        return e_7(fp);
        break;

    case '=':
        return e_8(fp);
        break;

    default:
        break;
    }
    exit(ERR);
}


int e_1(FILE* fp){
    char c=getc(fp);
    if(isdigit(c)){
        valor=valor*10+_valor(c);
        return e_1(fp);
    }
    else if(c=='.'){
        decim=1;
        return e_2(fp);
    }
    else{
        ungetc(c,fp);
        return e_11(fp);
    }
    
    return OK;
}

int e_2(FILE* fp){
    char c= getc(fp);
    if(isdigit(c)){
        decim*=10;
        valor=valor*10+_valor(c);
        return e_3(fp);
    }
    else{
        ungetc(c,fp);
        return -1;
    }
}

int e_3(FILE* fp){
    char c = getc(fp);
    if(isdigit(c)){
        decim*=10;
        valor=valor*10+_valor(c);
        return e_3(fp);
    }
    else{
        ungetc(c,fp);
        return e_12(fp);
    }
}

int e_4(FILE* fp){
    char c = getc(fp);
    if(cad_long-1>=cad_capacidad){
       aumentar_capacidad(cadena);
    }
    if(c=='\''){
        cad_long++;
        return e_13(fp);
    }
    else{
        cadena[cad_long]=c;
        cad_long++;
        return e_4(fp);
    }
}

int e_5(FILE* fp){
    char c=getc(fp);
    if(cad_long-1>=cad_capacidad){
        aumentar_capacidad(cadena);
    }
    if(c=='_' || isalnum(c)){
        cadena[cad_long]=c;
        cad_long++;
        hash_ID=hash_ID*2+c;
        return e_5(fp);
    }
    else{
        ungetc(c,fp);
        cadena[cad_long]='\0';
        if(es_pal_reserv(cadena)){
            return e_14();
        }
        else{
            return e_14_id();
        }
    }
}

int e_6(FILE* fp){
    char c = getc(fp);
    if(c=='='){
        return e_16();
    }
    else{
        ungetc(c,fp);
        return e_15();
    }
}

int e_7(FILE* fp){
    char c = getc(fp);
    if(c=='+'){
        return e_18();
    }
    else{
        ungetc(c,fp);
        return e_17();
    }
}

int e_8(FILE* fp){
    char c = getc(fp);
    if(c=='='){
        return e_20();
    }
    else{
        ungetc(c,fp);
        return e_19();
    }
}

int e_11(){
    printf("int: %d\n",valor);
    token t;
    t.cod="intconst";
    t.atrib.valor=valor;
    char* tkn = formatear_token(&t,INT);
    fprintf(f_OUT,"%s\n",tkn);
    free(tkn);
    return OK;
}

int e_12(){
    valorf=(float)valor/decim;
    printf("float: %g\n",valorf);
    token t;
    t.cod="const";
    t.atrib.valor=valor;
    char* tkn = formatear_token(&t,FLOAT);
    fprintf(f_OUT,"%s\n",tkn);
    free(tkn);
    return OK;
}

int e_13(){
    cadena[cad_long-1]='\'';
    cadena[cad_long]='\0';
    printf("string: %s\n",cadena);
    token t;
    t.cod="cadn";
    t.atrib.cadena=cadena;
    char* tkn = formatear_token(&t,C);
    fprintf(f_OUT,"%s\n",tkn);
    free(cadena);
    free(tkn);
    return OK;
}

int e_14(){
    printf("PR: %s\n",cadena);
    token t;
    t.cod=cadena;
    char* tkn=formatear_token(&t,PR);
    printf("%s\n",tkn);
    fprintf(f_OUT,"%s\n",tkn);
    free(tkn);
    free(cadena);
    return OK;
}

int e_14_id(){
    printf("ID: %s con valor:%d\n",cadena,hash_ID);
    token t;
    t.cod=cadena;
    t.atrib.valor=hash_ID;
    char* tkn=formatear_token(&t,ID);
    fprintf(f_OUT,"%s\n",tkn);
    free(tkn);
    free(cadena);
    return OK;
}

int e_15(){
    printf("PR: !\n");
    token t;
    t.cod="!";
    char* tkn=formatear_token(&t,PR);
    fprintf(f_OUT,"%s\n",tkn);
    free(tkn);
    return OK;
}

int e_16(){
    printf("PR: !=\n");
    token t;
    t.cod="!=";
    char* tkn=formatear_token(&t,PR);
    fprintf(f_OUT,"%s\n",tkn);
    free(tkn);
    return OK;
}

int e_17(){
    printf("PR: +\n");
    token t;
    t.cod="+";
    char* tkn=formatear_token(&t,PR);
    fprintf(f_OUT,"%s\n",tkn);
    free(tkn);
    return OK;
}

int e_18(){
    printf("PR: ++\n");
    token t;
    t.cod="++";
    char* tkn=formatear_token(&t,PR);
    fprintf(f_OUT,"%s\n",tkn);
    free(tkn);
    return OK;
}

int e_19(){
    printf("PR: =\n");
    token t;
    t.cod="=";
    char* tkn=formatear_token(&t,PR);
    fprintf(f_OUT,"%s\n",tkn);
    free(tkn);
    return OK;
}

int e_20(){
    printf("PR: ==\n");
    token t;
    t.cod="==";
    char* tkn=formatear_token(&t,PR);
    fprintf(f_OUT,"%s\n",tkn);
    free(tkn);
    return OK;
}

int e_c1(FILE* fp){
    char c = getc(fp);
    if(c=='*'){
        return e_c2(fp);
    }
    else{
        ungetc(c,fp);
        printf("err");
        return ERR;
    }
}

int e_c2(FILE* fp){
    char c = getc(fp);
    if(c=='*'){
        return e_c3(fp);
    }
    else{
        return e_c2(fp);
    }
}

int e_c3(FILE* fp){
    char c = getc(fp);
    if(c=='/'){
        return e_cFIN(fp);
    }
    else{
        return e_c2(fp);
    }
}

int e_cFIN(){
    printf("Comentario leído\n");
    return OK;
}


int main(int argc, char const *argv[])
{
    if(argc!=3){
        fprintf(stderr,"USAGE: $%s [IN_FILE] [OUT_FILE]\n",argv[0]);
        exit(ERR);
    }

    FILE* fp=fopen(argv[1],"r");
    if(!fp){
        fprintf(stderr,"Error al abrir FILE:%s\n",argv[1]);
        exit(ERR);   
    }
    f_OUT = fopen(argv[2],"w");
    if(!f_OUT){
        fprintf(stderr,"Error al abrir FILE:%s\n",argv[2]);
        exit(ERR);   
    }


    char next_c;
    while((next_c=getc(fp))!=EOF){
        ungetc(next_c,fp);
        start(fp);
    }
    
    
    return 0;
}
