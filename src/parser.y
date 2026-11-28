%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int yylex(void);
void yyerror(const char *mensaje);
extern FILE *yyin;

/* campos de la tabla de simbolos:
   nombre   : identificador del simbolo
   firma    : tipos de parametros codificados ("ii", "id", etc.), solo funciones
   ambito   : -1 global; indice de la funcion duena si es local
   tipo     : token INT o DOUBLE (0 si invalido)
   funcion  : 1 si es funcion, 0 si es variable o constante
   es_const : 1 si viene de const o #define */
static struct {
    char nombre[64], firma[33];
    int  ambito, tipo, funcion, es_const;
} tabla[256];

static int n          = 0;  /* siguiente slot libre */
static int actual     = -1; /* ambito activo (-1 = global) */
static int errores_sem = 0;
static int errores_sin = 0;
int        errores_lex = 0; /* se puede incrementar desde lexer.l */

/* reporta un error semantico y cuenta */
static void error_sem(int linea, const char *nombre, const char *msg)
{
    fprintf(stderr, "Linea %d: %s: %s.\n", linea, nombre, msg);
    ++errores_sem;
}

/* prototipos */
static int  declarar(const char *, int tipo, int funcion, int es_const, int linea);
static int  resolver(const char *, int funcion, int linea);
static int  llamar  (const char *, const char *, int linea);
static void agregar (char *, int tipo);
static void retorno (int tipo, int linea);
static int  operar  (int a, char op, int b, int linea);
static void verificar_condicion(int tipo, int linea);
static void asignar (const char *, int tipo_expr, int linea);
static void imprimir_tabla(void);
%}

/* declaraciones de bison */
%locations
%union { char nombre[64]; char lista[33]; int tipo; }

%token CABECERA DEFINE CONST INT DOUBLE FLOAT CHAR VOID RETURN MAIN PRINTF TEXTO ENTERO DECIMAL INVALIDO
%token IF ELSE WHILE FOR BREAK CONTINUE
%token EQ NEQ LE GE AND OR
%token <nombre> ID
%type  <tipo>  tipo literal expresion condicion
%type  <lista> argumentos argumentos_opt

/* se espera exactamente 1 conflicto benigno: el parser prefiere
   "sentencia: error ;" sobre "cuerpo: { error }", comportamiento correcto */
%expect 1

/* precedencia de menor a mayor.
   LOWER_THAN_ELSE resuelve el dangling-else haciendo shift ante ELSE */
%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE
%right '!'
%left  OR
%left  AND
%left  EQ NEQ
%left  '<' '>' LE GE
%left  '+' '-'
%left  '*' '/' '%'

%%

programa:
    preambulo funciones inicio_main cuerpo
        { imprimir_tabla(); }
;

preambulo:
    /* vacio */
  | preambulo CABECERA
  | preambulo DEFINE ID ENTERO ';'
        { declarar($3, INT,    0, 1, @3.first_line); }
  | preambulo DEFINE ID DECIMAL ';'
        { declarar($3, DOUBLE, 0, 1, @3.first_line); }
  | preambulo DEFINE ID ENTERO
        { declarar($3, INT,    0, 1, @3.first_line); }
  | preambulo DEFINE ID DECIMAL
        { declarar($3, DOUBLE, 0, 1, @3.first_line); }
  | preambulo CONST tipo ID '=' literal ';'
        { declarar($4, $3, 0, 1, @4.first_line); }
;

funciones:
    /* vacio */
  | funciones funcion
;

funcion:
    cabecera '(' parametros_opt ')' cuerpo
        { actual = -1; }
  | error '}'
        { yyerrok; actual = -1;
          puts("  Se esperaba una funcion valida."); }
;

cabecera:
    tipo ID
        { actual = declarar($2, $1, 1, 0, @2.first_line); }
;

parametros_opt:
    /* vacio */
  | parametros
;

parametros:
    parametro
  | parametros ',' parametro
;

parametro:
    tipo ID
        {
            declarar($2, $1, 0, 0, @2.first_line);
            agregar(tabla[actual].firma, $1);
        }
;

inicio_main:
    INT MAIN '(' ')'
        { actual = declarar("main", INT, 1, 0, @2.first_line); }
;

cuerpo:
    '{' sentencias RETURN expresion ';' '}'
        { retorno($4, @3.first_line); }
  | '{' sentencias RETURN error ';' '}'
        { yyerrok; ++errores_sin;
          puts("  Se esperaba una expresion valida despues de return."); }
  | '{' error '}'
        { yyerrok; ++errores_sin;
          puts("  Cuerpo de funcion invalido."); }
;

sentencias:
    /* vacio */
  | sentencias sentencia
;

sentencia:
    variable ';'
  | variable '=' expresion ';'
  | ID '=' expresion ';'
        { asignar($1, $3, @1.first_line); }
  | ID '(' argumentos_opt ')' ';'
        { llamar($1, $3, @1.first_line); }
  | PRINTF '(' TEXTO mas_argumentos ')' ';'
  | IF '(' condicion ')' bloque %prec LOWER_THAN_ELSE
  | IF '(' condicion ')' bloque ELSE bloque
  | IF error ')' bloque %prec LOWER_THAN_ELSE
        { yyerrok; ++errores_sin;
          puts("  Condicion invalida en if."); }
  | IF error ')' bloque ELSE bloque
        { yyerrok; ++errores_sin;
          puts("  Condicion invalida en if-else."); }
  | WHILE '(' condicion ')' bloque
  | WHILE error ')' bloque
        { yyerrok; ++errores_sin;
          puts("  Condicion invalida en while."); }
  | FOR '(' for_inicio ';' condicion ';' for_avance ')' bloque
  | FOR error ')' bloque
        { yyerrok; ++errores_sin;
          puts("  Cabecera invalida en for."); }
  | error ';'
        { yyerrok; ++errores_sin;
          puts("  Sentencia incorrecta."); }
;

bloque:
    '{' sentencias '}'
  | sentencia
;

for_inicio:
    /* vacio */
  | variable '=' expresion
  | ID '=' expresion
        { asignar($1, $3, @1.first_line); }
;

for_avance:
    /* vacio */
  | ID '=' expresion
        { asignar($1, $3, @1.first_line); }
;

variable:
    tipo ID
        { declarar($2, $1, 0, 0, @2.first_line); }
;

tipo:
    INT    { $$ = INT;    }
  | DOUBLE { $$ = DOUBLE; }
  | FLOAT  { $$ = DOUBLE; }
  | CHAR   { $$ = INT;    }
  | VOID   { $$ = 0;      }
;

condicion:
    expresion EQ  expresion { verificar_condicion($1, @2.first_line); $$ = INT; }
  | expresion NEQ expresion { verificar_condicion($1, @2.first_line); $$ = INT; }
  | expresion '<' expresion { verificar_condicion($1, @2.first_line); $$ = INT; }
  | expresion '>' expresion { verificar_condicion($1, @2.first_line); $$ = INT; }
  | expresion LE  expresion { verificar_condicion($1, @2.first_line); $$ = INT; }
  | expresion GE  expresion { verificar_condicion($1, @2.first_line); $$ = INT; }
  | condicion AND condicion { $$ = INT; }
  | condicion OR  condicion { $$ = INT; }
  | '!' condicion           { $$ = INT; }
  | '(' condicion ')'       { $$ = $2; }
;

argumentos_opt:
    /* vacio */
        { $$[0] = 0; }
  | argumentos
        { strcpy($$, $1); }
;

argumentos:
    expresion
        { $$[0] = 0; agregar($$, $1); }
  | argumentos ',' expresion
        { strcpy($$, $1); agregar($$, $3); }
;

mas_argumentos:
    /* vacio */
  | mas_argumentos ',' expresion
;

literal:
    ENTERO  { $$ = INT;    }
  | DECIMAL { $$ = DOUBLE; }
;

expresion:
    literal
        { $$ = $1; }
  | ID
        { int i = resolver($1, 0, @1.first_line);
          $$ = i < 0 ? 0 : tabla[i].tipo; }
  | ID '(' argumentos_opt ')'
        { $$ = llamar($1, $3, @1.first_line); }
  | '(' expresion ')'
        { $$ = $2; }
  | expresion '+' expresion { $$ = operar($1, '+', $3, @2.first_line); }
  | expresion '-' expresion { $$ = operar($1, '-', $3, @2.first_line); }
  | expresion '*' expresion { $$ = operar($1, '*', $3, @2.first_line); }
  | expresion '/' expresion { $$ = operar($1, '/', $3, @2.first_line); }
  | expresion '%' expresion { $$ = operar($1, '%', $3, @2.first_line); }
;

%%

/* registra un simbolo en la tabla; devuelve su indice */
static int declarar(const char *nombre, int tipo, int funcion, int es_const, int linea)
{
    /* buscar duplicado en el mismo ambito */
    for (int i = 0; i < n; ++i)
        if (tabla[i].ambito == actual && !strcmp(tabla[i].nombre, nombre)) {
            error_sem(linea, nombre, "declaracion duplicada");
            if (!funcion) return i;
            nombre = "<funcion duplicada>";
            break;
        }
    if (n == 256) { fputs("Tabla llena.\n", stderr); exit(2); }
    strcpy(tabla[n].nombre, nombre);
    tabla[n].tipo     = tipo;
    tabla[n].funcion  = funcion;
    tabla[n].ambito   = actual;
    tabla[n].es_const = es_const;
    tabla[n].firma[0] = '\0';
    return n++;
}

/* busca un simbolo visible en el ambito actual o global */
static int resolver(const char *nombre, int funcion, int linea)
{
    for (int i = n - 1; i >= 0; --i)
        if ((tabla[i].ambito == actual || tabla[i].ambito == -1)
            && !strcmp(tabla[i].nombre, nombre)) {
            if (tabla[i].funcion == funcion) return i;
            error_sem(linea, nombre, "uso incorrecto como dato o funcion");
            return -1;
        }
    error_sem(linea, nombre, "sin declaracion visible en este ambito");
    return -1;
}

/* agrega el tipo de un parametro o argumento a la firma */
static void agregar(char *lista, int tipo)
{
    size_t pos = strlen(lista);
    if (pos == 32) { fputs("Maximo: 32 parametros o argumentos.\n", stderr); exit(2); }
    lista[pos]     = (tipo == INT) ? 'i' : (tipo == DOUBLE) ? 'd' : '?';
    lista[pos + 1] = '\0';
}

/* verifica aridad y tipos al llamar una funcion; int->double permitido */
static int llamar(const char *nombre, const char *args, int linea)
{
    int i = resolver(nombre, 1, linea);
    if (i < 0) return 0;
    const char *firma = tabla[i].firma;
    if (strlen(firma) != strlen(args)) {
        fprintf(stderr, "Linea %d: %s espera %zu argumentos; recibio %zu.\n",
                linea, nombre, strlen(firma), strlen(args));
        ++errores_sem;
        return 0;
    }
    for (int k = 0; args[k]; ++k)
        if (args[k] == 'd' && firma[k] == 'i') {
            fprintf(stderr,
                    "Linea %d: %s, argumento %d: se esperaba int; se recibio double.\n",
                    linea, nombre, k + 1);
            ++errores_sem;
        }
    return tabla[i].tipo;
}

/* verifica que el tipo devuelto sea compatible con la firma de la funcion */
static void retorno(int tipo, int linea)
{
    if (actual < 0) return;
    int esperado = tabla[actual].tipo;
    if (esperado == INT && tipo == DOUBLE)
        error_sem(linea, tabla[actual].nombre, "return double en una funcion int");
    else if (tipo == 0)
        error_sem(linea, tabla[actual].nombre, "expresion de retorno invalida");
    /* int en funcion double: conversion implicita permitida, no es error */
}

/* calcula el tipo resultado de una operacion aritmetica */
static int operar(int a, char op, int b, int linea)
{
    int t = 0;
    if (a && b) {
        if (op == '%' && (a != INT || b != INT)) {
            fprintf(stderr, "Linea %d: %% requiere dos enteros.\n", linea);
            ++errores_sem;
        } else {
            t = (a == DOUBLE || b == DOUBLE) ? DOUBLE : INT;
        }
    }
    return t;
}

/* verifica que los operandos de una condicion sean numericos */
static void verificar_condicion(int tipo, int linea)
{
    if (tipo != INT && tipo != DOUBLE && tipo != 0)
        error_sem(linea, "condicion", "tipo no numerico en expresion condicional");
}

/* verifica una asignacion: protege constantes y chequea tipos */
static void asignar(const char *nombre, int tipo_expr, int linea)
{
    int i = resolver(nombre, 0, linea);
    if (i < 0) return; /* error ya reportado por resolver */
    if (tabla[i].es_const) {
        char msg[128];
        snprintf(msg, sizeof msg, "no se puede modificar la constante '%s'", nombre);
        error_sem(linea, nombre, msg);
        return;
    }
    /* double -> int implicito no permitido */
    if (tabla[i].tipo == INT && tipo_expr == DOUBLE)
        error_sem(linea, nombre, "asignacion de double a variable int");
}

/* imprime la tabla de simbolos y el resumen de errores */
static void imprimir_tabla(void)
{
    printf("\n");
    printf("TABLA DE SIMBOLOS\n");
    printf("%-20s %-12s %-8s %-20s %-8s %-8s\n",
           "Nombre", "Clase", "Tipo", "Ambito", "Aridad", "Const");
    printf("%-20s %-12s %-8s %-20s %-8s %-8s\n",
           "--------------------", "------------", "--------",
           "--------------------", "--------", "--------");

    for (int i = 0; i < n; ++i) {
        const char *clase  = tabla[i].funcion ? "funcion" : "variable";
        const char *tipo_s = tabla[i].tipo == INT    ? "int"    :
                             tabla[i].tipo == DOUBLE ? "double" : "?";
        char ambito_s[80];
        if (tabla[i].ambito == -1)
            strcpy(ambito_s, "global");
        else
            snprintf(ambito_s, sizeof ambito_s, "local(%s)",
                     tabla[tabla[i].ambito].nombre);

        char aridad_s[8];
        if (tabla[i].funcion)
            snprintf(aridad_s, sizeof aridad_s, "%d", (int)strlen(tabla[i].firma));
        else
            strcpy(aridad_s, "-");

        printf("%-20s %-12s %-8s %-20s %-8s %-8s\n",
               tabla[i].nombre, clase, tipo_s, ambito_s,
               aridad_s,
               tabla[i].es_const ? "si" : "no");
    }

    printf("\n");
    printf("RESUMEN DE ERRORES\n");
    printf("  Errores lexicos    : %d\n", errores_lex);
    printf("  Errores sintacticos: %d\n", errores_sin);
    printf("  Errores semanticos : %d\n", errores_sem);
    printf("  Total              : %d\n", errores_lex + errores_sin + errores_sem);
    printf("\n");
}

/* callback de bison cuando hay un error sintactico */
void yyerror(const char *mensaje)
{
    (void)mensaje;
    fprintf(stderr, "Linea %d: error sintactico.\n", yylloc.first_line);
    ++errores_sin;
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Uso: %s archivo.c\n", argv[0]);
        return 1;
    }
    yyin = fopen(argv[1], "r");
    if (!yyin) { perror(argv[1]); return 1; }
    int fallo = yyparse();
    fclose(yyin);
    int total = errores_lex + errores_sin + errores_sem;
    return (fallo && total == 0) ? 1 : (total > 0 ? 1 : 0);
}
