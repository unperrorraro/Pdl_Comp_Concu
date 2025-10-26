

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "token.h"

/**S del autómata léxico 
 * 
 * Param: FILE* fp, tokenptr* tokp
 * returns: 0 si OK, -1 si ERROR
*/
int start(FILE* fp, tokenptr* tokp);

/**Analiza si d | . | otro_caracter
 * 
 * Param: FILE* fp_stream, tokenptr* tokp
 * returns 0 si OK, -1 si ERROR
*/
int e_1(FILE* fp, tokenptr* tokp);

/**Analiza si d después de .
 * 
 * Param: FILE* fp_stream, tokenptr* tokp
 * returns 0 si OK, -1 si ERROR
*/
int e_2(FILE* fp, tokenptr* tokp);

/**Analiza si d | o.c.
 * 
 * Param: FILE* fp_stream, tokenptr* tokp
 * returns 0 si OK, -1 si ERROR
*/
int e_3(FILE* fp, tokenptr* tokp);

/**Simplemente bucle hasta que encuentre ' 
 * 
 * Param: FILE* fp, tokenptr* tokp
 * returns 0 si OK, -1 si ERROR
*/
int e_4(FILE* fp, tokenptr* tokp);

/**Analiza si c,d,_ | o.c.
 * 
 * Param: FILE* fp_stream, tokenptr* tokp
 * returns 0 si OK, -1 si ERROR
*/
int e_5(FILE* fp, tokenptr* tokp);

/**Analiza si = | o.c. 
 * 
 * Param: FILE* fp_stream, tokenptr* tokp
 * returns 0 si OK, -1 si ERROR
*/
int e_6(FILE* fp, tokenptr* tokp);

/**Analiza si + | o.c.
 * 
* Param: FILE* fp_stream, tokenptr* tokp
* returns 0 si OK, -1 si ERROR
*/
int e_7(FILE* fp, tokenptr* tokp);

/**Analiza si = | o.c.
 * 
* Param: FILE* fp_stream, tokenptr* tokp
* returns 0 si OK, -1 si ERROR
*/
int e_8(FILE* fp, tokenptr* tokp);

/**E.F. de INTEGER 
 * 
 * Param: tokenptr* tokp
 * returns 0 si OK, -1 si ERROR
*/
int e_11(tokenptr* tokp);

/**E.F. de FLOAT 
 * 
 * Param: tokenptr* tokp
 * returns 0 si OK, -1 si ERROR
*/
int e_12(tokenptr* tokp);

/**E.F. de STRING
 * 
 * Param: tokenptr* tokp
 * returns 0 si OK, -1 si ERROR
*/
int e_13(tokenptr* tokp);

/**E.F. de PR
 * 
 * Param: tokenptr* tokp
 * returns 0 si OK, -1 si ERROR
*/
int e_14(tokenptr* tokp);

/**E.F. de ID
 * 
 * Param: tokenptr* tokp
 * returns 0 si OK, -1 si ERROR
*/
int e_14_id(tokenptr* tokp);

/**E.F. de '!' 
 * 
 * Param: tokenptr* tokp
 * returns 0 si OK, -1 si ERROR
*/
int e_15(tokenptr* tokp);

/**E.F. de '!=' 
 * 
 * Param: tokenptr* tokp
 * returns 0 si OK, -1 si ERROR
*/
int e_16(tokenptr* tokp);

/**E.F. de '+' 
 * 
 * Param: tokenptr* tokp
 * returns 0 si OK, -1 si ERROR
*/
int e_17(tokenptr* tokp);

/**E.F. de '++' 
 * 
 * Param: tokenptr* tokp
 * returns 0 si OK, -1 si ERROR
*/
int e_18(tokenptr* tokp);

/**E.F. de '=' 
 * 
 * Param: tokenptr* tokp
 * returns 0 si OK, -1 si ERROR
*/
int e_19(tokenptr* tokp);

/**E.F. de '==' 
 * 
 * Param: tokenptr* tokp
 * returns 0 si OK, -1 si ERROR
*/
int e_20(tokenptr* tokp);

/**Analiza si *
* 
* Param: FILE* fp_stream, tokenptr* tokp
* returns 0 si OK, -1 si ERROR
*
* ATENCIÓN, TRATA DE COMENTARIOS
*/
int e_c1(FILE* fp);

/**Analiza si * | o.c.
* 
* Param: FILE* fp_stream, tokenptr* tokp
* returns 0 si OK, -1 si ERROR
*
* ATENCIÓN, TRATA DE COMENTARIOS
*/
int e_c2(FILE* fp);

/**Analiza si / | o.c.
* 
* Param: FILE* fp_stream, tokenptr* tokp
* returns 0 si OK, -1 si ERROR
*
* ATENCIÓN, TRATA DE COMENTARIOS
*/
int e_c3(FILE* fp);

/**E.F. de Comentario 
 * 
 * Param: tokenptr* tokp
 * returns 0 si OK, -1 si ERROR
*/ 
int e_cFIN(); 

// Función para añadir tokens al array
void add_token(tokenptr* tokp, token t);

// Funciones auxiliares para tokens
int es_token_pr(token* t);
int es_token_literal(token* t);
int es_token_id(token* t);

tokenptr* procesar_fichero(FILE* fp);