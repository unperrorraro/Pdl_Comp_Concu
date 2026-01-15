
typedef enum {
  NOT_T,
  PARINI,
  PARFIN,
  SUM,
  AUTINCR,
  COMA,
  PCOMA,
  EQ,
  COMPEQ,
  BOOL,
  DO_T,
  FLOAT_T,
  FUNCT,
  IF_T,
  INT_T,
  LET,
  RD,
  RET,
  STR_T,
  VD,
  WHILE_T,
  WR,
  COMINI,
  COMFIN,
  INT_L,
  FLOAT_L,
  STR_L,
  ID,
  EOF,
  NL
} pal_res;

typedef union atributo {
  char *cadena;
  double valor;
} atributo;

typedef struct token {
  pal_res id;
  atributo atrib;
  int hash;
  int linea;
} token;

typedef struct tokenptr {
  token *ptr;
  int size;
} tokenptr;
void liberar_token(token *t);
void liberar_tokenptr(tokenptr *tokp);

int isId_tok(token T);
char *formatear_token(token *t, int debug);
void formatear_tokens(token *tks, int siz, int debug);

void add_token(tokenptr *tokp, token t);

// Funciones auxiliares para tokens
int es_token_pr(token *t);
int es_token_literal(token *t);
int es_token_id(token *t);
token crear_token_pr(pal_res pr, int linea);
token crear_token_id(char *str, int hash, int lin_err);
token crear_token_int(int val, int linea);
token crear_token_float(float val, int linea);
token crear_token_string(char *str, int lin_err);
token crear_token_nl(int linea);
