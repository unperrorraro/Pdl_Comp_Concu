
#include "error_manager.h"
#include "estados.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

token crear_token_pr(pal_res pr, int linea) {
  token t;
  t.id = pr;
  t.atrib.valor = 0;
  t.linea = linea;
  return t;
}

token crear_token_id(char *str, int hash, int linea) {
  token t;
  t.id = ID;
  t.atrib.cadena = strdup(str);
  if (!t.atrib.cadena) {
    fprintf(stderr, "error al crear_token_id");
  }
  t.hash = hash;
  t.linea = linea;
  return t;
}

token crear_token_int(int val, int linea) {
  token t;
  t.id = INT_L;
  t.atrib.valor = val;
  t.linea = linea;
  return t;
}

token crear_token_nl(int linea) {
  token t;
  t.id = NL;
  t.atrib.valor = 0;
  t.linea = linea;
  return t;
}

token crear_token_float(float val, int linea) {
  token t;
  t.id = FLOAT_L;
  t.atrib.valor = val;
  t.linea = linea;
  return t;
}

token crear_token_string(char *str, int linea) {
  token t;
  t.id = STR_L;
  t.atrib.cadena = strdup(str);
  if (!t.atrib.cadena) {
    fprintf(stderr, "error al crear_token_string");
  }
  t.linea = linea;
  return t;
}

int es_token_pr(token *t) {
  if (t->id <= COMFIN) {
    return t->atrib.valor == 0;
  }
  return 0;
}

int es_token_literal(token *t) { return (t->id >= INT_L && t->id <= STR_L); }

int es_token_id(token *t) { return (t->id == ID); }

void liberar_token(token *t) {
  if (!t)
    return;

  // Si el token es de tipo STR_L (literal string), liberar atrib.cadena

  if (t->id == STR_L || t->id == ID) {
    // Liberar id.cadena (identificadores)
    if (t->atrib.cadena) {
      free(t->atrib.cadena);
      t->atrib.cadena = NULL;
    }
  }
}

/**
 * Libera toda la memoria de un tokenptr (array de tokens)
 *
 * @param tokp Puntero al tokenptr a liberar
 */
void liberar_tokenptr(tokenptr *tokp) {
  if (!tokp)
    return;

  int i;

  // Liberar cada token del array
  if (tokp->ptr) {
    for (i = 0; i < tokp->size; i++) {
      liberar_token(&tokp->ptr[i]);
    }

    // Liberar el array de tokens
    free(tokp->ptr);
    tokp->ptr = NULL;
  }

  // Resetear el tamaño
  tokp->size = 0;

  // Finalmente liberar la estructura tokenptr
  free(tokp);
}

/**Devuelve un string en formato token tipo:
 * <Código,Atributo>
 *
 * opc: indica si el atributo es una palabra reservada, valor o lexema
 *
 * IMPORTANTE: ESTA FUNCIÓN DEVUELVE MEMORIA ASIGNADA, LIBERAR TRAS USAR.
 */

void formatear_tokens(token *tks, int size, int debug) {
  if (!tks) {
    return;
  }

  token *tokens = tks; // Obtener el puntero al array de tokens
  int i;
  char *token_formateado = NULL;

  for (i = 0; i < size; i++) {
    token_formateado = formatear_token(&tokens[i], debug);
    if (token_formateado) {
      printf("%s\n", token_formateado);
      free(token_formateado);
      token_formateado = NULL;
    }
  }
}
char *formatear_token(token *t, int debug) {

  char *codigos_tokens[] = {"not",   "parini", "parfin", "sum",    "autincr",
                            "coma",  "pcoma",  "eq",     "compeq", "bool",
                            "do",    "float",  "funct",  "if",     "int",
                            "let",   "rd",     "ret",    "str",    "vd",
                            "while", "write",  "comini", "comfin", "intconst",
                            "const", "cadn",   "ID",     "EOF",    "NL"};

  char *resultado = NULL;
  int size;

  if (es_token_pr(t)) {

    size = snprintf(NULL, 0, "<%s,->", codigos_tokens[t->id]) + 1;
    resultado = malloc(size);
    if (resultado == NULL) {
      return NULL;
    }
    snprintf(resultado, size, "<%s,->", codigos_tokens[t->id]);
    return resultado;

  } else if (es_token_id(t)) {

    size = snprintf(NULL, 0, "<%s,%d>(%s)", codigos_tokens[t->id], (int)t->hash,
                    t->atrib.cadena) +
           1;
    resultado = malloc(size);
    if (resultado == NULL) {
      return NULL;
    }
    snprintf(resultado, size, "<%s,%d>(%s)", codigos_tokens[t->id],
             (int)t->hash, t->atrib.cadena);
    return resultado;

  } else if (es_token_literal(t)) {

    switch (t->id) {
    case INT_L:
      size = snprintf(NULL, 0, "<%s,%d>", codigos_tokens[t->id],
                      (int)t->atrib.valor) +
             1;
      resultado = malloc(size);
      if (resultado == NULL) {
        return NULL;
      }
      snprintf(resultado, size, "<%s,%d>", codigos_tokens[t->id],
               (int)t->atrib.valor);
      return resultado;
      break;

    case FLOAT_L:
      size =
          snprintf(NULL, 0, "<%s,%g>", codigos_tokens[t->id], t->atrib.valor) +
          1;
      resultado = malloc(size);
      if (resultado == NULL) {
        return NULL;
      }
      snprintf(resultado, size, "<%s,%g>", codigos_tokens[t->id],
               t->atrib.valor);
      return resultado;
      break;

    case STR_L:
      size =
          snprintf(NULL, 0, "<%s,%s>", codigos_tokens[t->id], t->atrib.cadena) +
          1;
      resultado = malloc(size);
      if (resultado == NULL) {
        return NULL;
      }
      snprintf(resultado, size, "<%s,%s>", codigos_tokens[t->id],
               t->atrib.cadena);
      return resultado;
      break;

    default:

      return NULL;
      break;
    }
  } else if (t->id == EOF) {
    if (debug) {
      size = snprintf(NULL, 0, "<EOF,->") + 1;
      resultado = malloc(size);
      if (resultado == NULL) {
        return NULL;
      }
      snprintf(resultado, size, "<EOF,->");
      return resultado;
    } else {
      return NULL;
    }
  } else if (t->id == NL) {
    if (debug) {
      size = snprintf(NULL, 0, "<NL,->") + 1;
      resultado = malloc(size);
      if (resultado == NULL) {
        return NULL;
      }
      snprintf(resultado, size, "<NL,->");
      return resultado;
    } else {
      return NULL;
    }
  } else {
    return NULL;
  }
}
