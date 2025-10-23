#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "parser.h"

#define ERR_FLOAT -2
#define ERR_INT -3

char* palreserv[] = {
    "!","!=", "(", ")", "+", "++", ",", ";", "=", "==", 
    "boolean", "do", "float", "function", "if", "int", 
    "let", "read", "return", "return", "string", 
    "void", "while", "write", "{", "}"
};


char* trat_comentario(FILE* fp){/*kjnkjdsdbfkjadbdfkajsn***************** */
    int capacidad=5;
    char* cadena = malloc(capacidad);
    if(!cadena){
        fprintf(stderr,"Error al asignar cadena (malloc)");
        return "ERR";
    }
    cadena[0]='/';
    cadena[1]='*';
    char car;
    while(1){
        car=getc(fp);
        if(car=='*'){
            char car_temp = getc(fp);
            if(car_temp=='/'){
                cadena[capacidad-2]=car;
                cadena[capacidad-1]=car_temp;
                return cadena;
            }
        }
        capacidad++;
        char* temp = realloc(cadena,capacidad);
        if(!temp){
            free(cadena);
            return "ERR";
        }
        cadena=temp;
        cadena[capacidad-3]=car;
    }

}



/**Lee desde un fichero un posible token hasta el espacio, EOL o \0 */
char* leer(FILE* fp) {
    int capacidad=1;
    int longitud = 0;
    char* cadena = malloc(capacidad);
    
    if (!cadena){
        fprintf(stderr,"Error al asignar cadena (malloc)");
        return "ERR";
    }

    char car;
    car=fgetc(fp);


    while (!isspace(car) && car!='/') {
        if (longitud >= capacidad - 1) {
            capacidad ++;
            char* temp = realloc(cadena, capacidad);
            if (!temp) {
                free(cadena);
                return "ERR";
            }
            cadena = temp;
        }
        cadena[longitud++] = car;
        car=getc(fp);
    }
    ungetc(car,fp);
    cadena[longitud] = '\0';
    
    if(cadena[0]!='\0'){//Si la cadena no está vacía
        printf("Leído:%s\n",cadena);
        return cadena;
    }
    else{
        return NULL;
    }
}

/**Revisa la lista de palabras reservadas
 * Si se encuentra, devuelve PR
 * Si es una cadena, C
 * Otro (asumimos valor), V
 */
int tipo_pal(char* palabra){
    int a,b;
    a=0;b=25;
    while (a <= b) {
        int mid = a + (b - a) / 2;
        int res = strcmp(palabra,palreserv[mid]);
        if (res == 0)
            return PR;
        if (res > 0)
            a = mid + 1;
        else
            b = mid - 1;
    }
    //Si llega hasta aquí es que no es palabra reservada
    if(palabra[0]=='\''){/*Si empieza por comilla es string*/
        return C;
    }
    else{//Asumimos que es un valor (const, int_const, ID)
        return -1;
    }
}

int _valor(char c){
    return c-48;
}

/**Devuelve int según el tipo de valor y su valor en valor_res (ENUM)
 * Si hay un error en los posibles tipos de valor, devuelve -1
*/
int tipo_valor(double* exit_v,char* palabra){
    int i=0; double valor=0; int dec=1;
    if(isdigit(palabra[i])){//Si empieza por número debe de ser int o real    
        valor=_valor(palabra[i]);
        while(isdigit(palabra[++i])){//Mientras sea un número seguimos
            valor=valor*10+_valor(palabra[i]);
        }
        switch (palabra[i])
        {
        case '\0':
            *exit_v=valor;
            return INT;//Si llega al final sólo números
            break;
        case '.'://Si encuentra un punto
            if(!isdigit(palabra[i+1])){
                return ERR_FLOAT;
            }    
            while(isdigit(palabra[++i])){
                valor=valor*10+_valor(palabra[i]);
                dec*=10;
            }
            if(palabra[i]=='\0'){
                *exit_v=valor/dec;
                return FLOAT;
            }
            else{
                return ERR_FLOAT;
            }
            break;
        default:
            return ERR_INT;
            break;
        }    
    }
    else if(isalpha(palabra[i]) || palabra[i]=='_'){//Si empieza por una letra o '_'
        valor=palabra[i];//Según su valor ASCII y posición damos el valor
        while(isalpha(palabra[++i]) || palabra[i]=='_'){
            valor = valor*2+palabra[i];
        }
        if(palabra[i]=='\0'){
            *exit_v=valor;
            return ID;
        }
    }
    
    return -1;
}


int main(int argc, char const *argv[])
{   
    if(argc!=2){
        fprintf(stderr,"USAGE: ./ejec [FILE]\n");
        return -1;
    }

    FILE* fp = fopen(argv[1],"r");
    if(fp==NULL){
        printf("Error al abrir el archivo");
        return -1;
    }

    FILE* fs = fopen("fichero_tokens","w");
    if(fs==NULL){
        printf("Error al crear el archivo");
        return -1;
    }

    char car; char* s_token;double* val=malloc(sizeof(double));
    while((car = getc(fp))!=EOF){    
        ungetc(car,fp);
        char* cadena=leer(fp);
        if(cadena==NULL)continue;
        int tipo = tipo_pal(cadena);
        if(tipo==-1){
            *val=0;
            tipo=tipo_valor(val,cadena);
        }
        token* t = malloc(sizeof(token));
        switch(tipo){
            case PR:
            t->cod=cadena;
            s_token = formatear_token(t,PR);
            fprintf(fs,"%s\n",s_token);
            break;

            case C:
            t->cod="cadn";
            t->atrib.cadena=cadena;
            s_token = formatear_token(t,C);
            fprintf(fs,"%s\n",s_token);
            break;

            case INT:
            t->cod="intconst";
            t->atrib.valor=*val;
            s_token = formatear_token(t,INT);
            fprintf(fs,"%s\n",s_token);
            break;

            case FLOAT:
            t->cod="const";
            t->atrib.valor=*val;
            s_token=formatear_token(t,FLOAT);
            fprintf(fs,"%s\n",s_token);
            break;

            case ID:
            t->cod="ID";
            t->atrib.valor=*val;
            s_token=formatear_token(t,FLOAT);
            fprintf(fs,"%s\n",s_token);
            break;

            case ERR_INT:
                fprintf(fs,"Error formato int (o en la parte integral de un float)\n");
            break;

            case ERR_FLOAT:
                fprintf(fs,"Error formato float\n");
            break;

            default:
                //fprintf(fs,"Error");
            break;
        }
        if(cadena!=NULL)
        //printf("%s %d\n",cadena,tipo);
        free(cadena);
    }
    fclose(fp);
    return 0;
}
