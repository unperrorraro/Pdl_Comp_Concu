#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>


/**S del autómata léxico 
 * 
 * Param: FILE* fp
 * returns: 0 si OK, -1 si ERROR
*/
int start(FILE* fp);

/**Analiza si d | . | otro_caracter
 * 
 * Param: FILE* fp_stream
 * returns 0 si OK, -1 si ERROR
*/
int e_1(FILE* fp);

/**Analiza si d después de .
 * 
 * Param: FILE* fp_stream
 * returns 0 si OK, -1 si ERROR
*/
int e_2(FILE* fp);

/**Analiza si d | o.c.
 * 
 * Param: FILE* fp_stream
 * returns 0 si OK, -1 si ERROR
*/
int e_3(FILE* fp);

/**Simplemente bucle hasta que encuentre ' */
int e_4(FILE* fp);

/**Analiza si c,d,_ | o.c.
 * 
 * Param: FILE* fp_stream
 * returns 0 si OK, -1 si ERROR
*/
int e_5(FILE* fp);

/**Analiza si = | o.c. 
 * 
 * Param: FILE* fp_stream
 * returns 0 si OK, -1 si ERROR
*/
int e_6(FILE* fp);

/**Analiza si + | o.c.
 * 
* Param: FILE* fp_stream
* returns 0 si OK, -1 si ERROR
*/
int e_7(FILE* fp);

/**Analiza si = | o.c.
 * 
* Param: FILE* fp_stream
* returns 0 si OK, -1 si ERROR
*/
int e_8(FILE* fp);

/**E.F. de INTEGER */
int e_11();

/**E.F. de FLOAT */
int e_12();

/**E.F. de STRING*/
int e_13();

/**E.F. de PR*/
int e_14();

/**E.F. de ID*/
int e_14_id();

/**E.F. de '!' */
int e_15();

/**E.F. de '!=' */
int e_16();

/**E.F. de '+' */
int e_17();

/**E.F. de '++' */
int e_18();

/**E.F. de '=' */
int e_19();

/**E.F. de '==' */
int e_20();

/**Analiza si *
* 
* Param: FILE* fp_stream
* returns 0 si OK, -1 si ERROR
*
* ATENCIÓN, TRATA DE COMENTARIOS
*/
int e_c1(FILE* fp);

/**Analiza si * | o.c.
* 
* Param: FILE* fp_stream
* returns 0 si OK, -1 si ERROR
*
* ATENCIÓN, TRATA DE COMENTARIOS
*/
int e_c2(FILE* fp);

/**Analiza si / | o.c.
* 
* Param: FILE* fp_stream
* returns 0 si OK, -1 si ERROR
*
* ATENCIÓN, TRATA DE COMENTARIOS
*/
int e_c3(FILE* fp);

/**E.F. de Comentario */
int e_cFIN(); 