//121 VICTOR MARTINEZ DE LAS HERAS | HUGO CUEVAS ROMERA
//100495829@alumnos.uc3m.es 100495962@alumnos.uc3m.es

%{                          // SECCION 1 Declaraciones de C-Yacc

#include <stdio.h>
#include <ctype.h>            // declaraciones para tolower
#include <string.h>           // declaraciones para cadenas
#include <stdlib.h>           // declaraciones para exit ()

#define FF fflush(stdout);    // para forzar la impresion inmediata

int yylex () ;
int yyerror () ;
char *mi_malloc (int) ;
char *gen_code (char *) ;
char *int_to_string (int) ;
char *char_to_string (char) ;

char temp [2048] ;

// Abstract Syntax Tree (AST) Node Structure

typedef struct ASTnode t_node ;

struct ASTnode {
    char *op ;
    int type ;		// leaf, unary or binary nodes
    t_node *left ;
    t_node *right ;
} ;


// Definiciones para atributos explicitos

typedef struct s_attr {
    int value ;    // - Numeric value of a NUMBER 
    char *code ;   // - to pass IDENTIFIER names, and other translations 
    t_node *node ; // - for possible future use of AST
} t_attr ;

#define YYSTYPE t_attr

// Estructura para la tabla de símbolos locales+

typedef struct s_local_symbol {
    char *name;  // Nombre de la variable local
    struct s_local_symbol *next;  // Puntero al siguiente símbolo
} t_local_symbol;

// Tabla de símbolos locales - implementada como lista enlazada

t_local_symbol *local_symbols = NULL;

// Nombre de la función actual (para concatenar con variables locales)

char current_function[256] = "";

// Prototipos de funciones para manejar la tabla de símbolos

void insert_local_symbol(char *name);
int is_local_symbol(char *name);
void clear_local_symbols();
char *get_variable_name(char *name);

%}

%token NUMBER        
%token IDENTIF       // Identificador=variable
%token INTEGER       // identifica el tipo entero
%token STRING
%token MAIN          // identifica el comienzo del proc. main
%token WHILE         // identifica el bucle main
%token IF
%token ELSE
%token FOR
%token PUTS
%token PRINTF
%token RETURN


%right '='                    // es la ultima operacion que se debe realizar
                              // menor orden de precedencia
%left OR
%left AND
%right '!'
%left IGUAL DISTINTO
%left '<' '>' MENORIGUAL MAYORIGUAL

%left '+' '-'
%left '*' '/' '%'
%left UNARY_SIGN
                              // mayor orden de precedencia



%%                            // Seccion 3 Gramatica - Semantico

axioma:     /* lambda */                { $$.code = gen_code ("") ; }
                         | declaraciones ';' axioma  { ; }
                         | programa                  { ; }
                         ;


declaraciones:   INTEGER IDENTIF  r_declaraciones               { printf ("(setq %s 0)\n%s", $2.code, $3.code) ; }
                |  INTEGER IDENTIF '=' expresion r_declaraciones   { printf ("(setq %s %s)\n%s", $2.code, $4.code, $5.code) ; }
                |  INTEGER IDENTIF '[' NUMBER ']'               { printf ("(setq %s (make-array %d))", $2.code, $4.value) ; }


r_declaraciones:    /* lambda */                                { $$.code = gen_code (""); }
                    | ',' IDENTIF '=' expresion r_declaraciones    { sprintf (temp, "(setq %s %s) %s", $2.code, $4.code, $5.code) ;
                                                                    $$.code = gen_code (temp) ; }
                    | ',' IDENTIF r_declaraciones               { sprintf (temp, "(setq %s 0) \n%s", $2.code, $3.code) ;
                                                                    $$.code = gen_code (temp) ; }
                    | ',' IDENTIF '['NUMBER']' r_declaraciones  { sprintf (temp, "(setq %s (make-array %d)) \n%s", $2.code, $4.value, $6.code) ;
                                                                  $$.code = gen_code (temp) ; }
                    ;


sentencia:  INTEGER IDENTIF r_declaraciones_local ';' 
                {
                    if (strlen(current_function) > 0) {
                        // Registramos variable en la tabla local
                        insert_local_symbol($2.code);
                        sprintf(temp, "(setq %s_%s 0) %s", current_function, $2.code, $3.code);
                    } else {
                        sprintf(temp, "(setq %s 0) %s", $2.code, $3.code);
                    }
                    $$.code = gen_code(temp);
                }
            | INTEGER IDENTIF '=' NUMBER r_declaraciones_local ';'
                {
                    if (strlen(current_function) > 0) {
                        insert_local_symbol($2.code);
                        sprintf(temp, "(setq %s_%s %d) %s", current_function, $2.code, $4.value, $5.code);
                    } else {
                        sprintf(temp, "(setq %s %d) %s", $2.code, $4.value, $5.code);
                    }
                    $$.code = gen_code(temp);
                }
            | IDENTIF '=' expresion ';'             
                {
                    char *var_name = get_variable_name($1.code);
                    sprintf (temp, "(setf %s %s)", var_name, $3.code);
                    $$.code = gen_code (temp);
                }
            | IDENTIF '[' expresion ']' '=' expresion ';'             
                {
                    char *var_name = get_variable_name($1.code);
                    sprintf (temp, "(setf (aref %s %s) %s)", var_name, $3.code, $6.code);
                    $$.code = gen_code (temp);
                }
            | PUTS '(' STRING ')'  ';'              
                { 
                    sprintf (temp, "(print \"%s\")", $3.code) ;
                    $$.code = gen_code (temp) ; 
                }
            | PRINTF '(' STRING lista_elementos ')' ';'
                { 
                    sprintf (temp, "%s", $4.code) ;
                    $$.code = gen_code (temp) ; 
                }
            | WHILE '(' comparacion ')' '{' lista_sentencias '}'
                { 
                    sprintf(temp, "(loop while %s do %s)", $3.code, $6.code);
                    $$.code = gen_code(temp); 
                }
            | IF '(' comparacion ')' '{' lista_sentencias return '}'
                { 
                    sprintf(temp, "(if %s \n(progn %s %s))", $3.code, $6.code, $7.code);
                    $$.code = gen_code(temp); 
                }
            | IF '(' comparacion ')' '{' lista_sentencias return '}' ELSE '{' lista_sentencias return '}'
                { 
                    sprintf(temp, "(if %s \n(progn %s %s) \n(progn %s %s))", $3.code, $6.code, $7.code, $11.code, $12.code);
                    $$.code = gen_code(temp); 
                }
            | FOR '(' IDENTIF '=' NUMBER ';' comparacion ';' IDENTIF '=' expresion ')' '{' lista_sentencias '}'
                {
                    char *var_name = get_variable_name($9.code);
                    sprintf(temp, "(setq %s %d)\n(loop while %s do %s \n\t(setf %s %s))", var_name, $5.value, $7.code, $14.code, var_name, $11.code);
                    $$.code = gen_code(temp); 
                }
            | llamada_funcion ';' 
                { 
                    sprintf(temp, "%s", $1.code);
                    $$.code = gen_code(temp); 
                } 
            ;

llamada_funcion: IDENTIF '(' argumentos ')'     { sprintf(temp, "(%s %s)", $1.code, $3.code);
                                                    $$.code = gen_code(temp); }

lista_sentencias:   /* lambda */                    { $$.code = gen_code(""); }
                    | lista_sentencias sentencia    { sprintf(temp, "\t%s\n\t%s", $1.code, $2.code);
                                                        $$.code = gen_code(temp); }
                    ;


r_declaraciones_local:  /* lambda */        { $$.code = gen_code(""); }
                        | ',' IDENTIF '=' NUMBER r_declaraciones_local
                            {
                                if (strlen(current_function) > 0) {
                                    insert_local_symbol($2.code);
                                    sprintf(temp, "(setq %s_%s %d) %s", current_function, $2.code, $4.value, $5.code);
                                } else {
                                    sprintf(temp, "(setq %s %d) %s", $2.code, $4.value, $5.code);
                                }
                                $$.code = gen_code(temp);
                            }
                        | ',' IDENTIF r_declaraciones_local
                            {
                                if (strlen(current_function) > 0) {
                                    insert_local_symbol($2.code);
                                    sprintf(temp, "(setq %s_%s 0) %s", current_function, $2.code, $3.code);
                                } else {
                                    sprintf(temp, "(setq %s 0) %s", $2.code, $3.code);
                                }
                                $$.code = gen_code(temp);
                            }
                        ;


elemento:   expresion               { sprintf (temp, "(princ %s)", $1.code) ;
                                        $$.code = gen_code (temp) ; }
            |   STRING              { sprintf (temp, "(princ \"%s\")", $1.code) ;
                                        $$.code = gen_code (temp) ; }
            ;

lista_elementos:  ',' elemento                     { sprintf (temp, "%s", $2.code) ;
                                                        $$.code = gen_code (temp) ; }
                  | ',' elemento lista_elementos   { sprintf(temp, "%s %s", $2.code, $3.code);
                                                        $$.code = gen_code(temp); }
                  ;


argumentos: /* lambda */                         { $$.code = gen_code(""); }
            | lista_argumentos                   { $$.code = $1.code; }
            ;

argumento:   expresion              { $$ = $1 ; }
            |   STRING              { $$ = $1 ; }
            ;

lista_argumentos:  argumento                         { sprintf (temp, "%s", $1.code) ;
                                                        $$.code = gen_code (temp) ; }
                  | lista_argumentos ',' argumento   { sprintf(temp, "%s %s", $1.code, $3.code); 
                                                        $$.code = gen_code(temp); }
                  ;


expresion:      termino                  { $$ = $1 ; }
            |   expresion '+' expresion  { sprintf (temp, "(+ %s %s)", $1.code, $3.code) ;
                                           $$.code = gen_code (temp) ; }
            |   expresion '-' expresion  { sprintf (temp, "(- %s %s)", $1.code, $3.code) ;
                                           $$.code = gen_code (temp) ; }
            |   expresion '*' expresion  { sprintf (temp, "(* %s %s)", $1.code, $3.code) ;
                                           $$.code = gen_code (temp) ; }
            |   expresion '/' expresion  { sprintf (temp, "(/ %s %s)", $1.code, $3.code) ;
                                           $$.code = gen_code (temp) ; }
            |   expresion '%' expresion  { sprintf (temp, "(mod %s %s)", $1.code, $3.code) ;
                                           $$.code = gen_code (temp) ; }
            ;

comparacion:    expresion DISTINTO expresion    { sprintf (temp, "(/= %s %s)", $1.code, $3.code) ;
                                                  $$.code = gen_code (temp) ; }
		    |   expresion IGUAL expresion       { sprintf (temp, "(= %s %s)", $1.code, $3.code) ;
                                                  $$.code = gen_code (temp) ; }
		    |   expresion '<' expresion         { sprintf (temp, "(< %s %s)", $1.code, $3.code) ;
                                                  $$.code = gen_code (temp) ; }
		    |   expresion MENORIGUAL expresion  { sprintf (temp, "(<= %s %s)", $1.code, $3.code) ;
                                                  $$.code = gen_code (temp) ; }
		    |   expresion '>' expresion         { sprintf (temp, "(> %s %s)", $1.code, $3.code) ;
                                                  $$.code = gen_code (temp) ; }
		    |   expresion MAYORIGUAL expresion  { sprintf (temp, "(>= %s %s)", $1.code, $3.code) ;
                                                  $$.code = gen_code (temp) ; }

		    |   comparacion AND comparacion     { sprintf (temp, "(and %s %s)", $1.code, $3.code) ;
                                                  $$.code = gen_code (temp) ; }
            |   comparacion OR comparacion      { sprintf (temp, "(or %s %s)", $1.code, $3.code) ;
                                                  $$.code = gen_code (temp) ; }
            |   '!' comparacion                 { sprintf (temp, "(not %s)", $2.code) ;
                                                  $$.code = gen_code (temp) ; }
            |   '(' comparacion ')'             { $$ = $2 ; }
            ;


termino:        operando                           { $$ = $1 ; }
            |   '+' operando %prec UNARY_SIGN      { $$ = $1 ; }
            |   '-' operando %prec UNARY_SIGN      { sprintf (temp, "(- %s)", $2.code) ;
                                                     $$.code = gen_code (temp) ; }
            ;

operando:       IDENTIF                     { char *var_name = get_variable_name($1.code);
                                                sprintf (temp, "%s", var_name);
                                                $$.code = gen_code (temp); }
            |   NUMBER                      { sprintf (temp, "%d", $1.value) ;
                                                $$.code = gen_code (temp) ; }
            |   IDENTIF '[' expresion ']'   { char *var_name = get_variable_name($1.code);
                                                sprintf (temp, "(aref %s %s)", var_name, $3.code);
                                                $$.code = gen_code (temp); }
            |   llamada_funcion             { sprintf (temp, "%s", $1.code) ;
                                                $$.code = gen_code (temp) ; }
            |   '(' expresion ')'           { $$ = $2 ; }

            ;


programa: funciones MAIN '(' ')' '{' 
                {
                    // Establecemos main como la función actual
                    strcpy(current_function, "main");
                    clear_local_symbols(); // Limpiamos tabla de símbolos previa
                }
                lista_sentencias return '}'
                {
                    printf("\n%s(defun main () %s\n%s\n)\n", $1.code, $7.code, $8.code);
                    clear_local_symbols();
                    current_function[0] = '\0';
                }
                ;


funciones:  /* lambda */                { $$.code = gen_code(""); }
            | funcion funciones         { sprintf(temp, "%s\n%s", $1.code, $2.code);
                                          $$.code = gen_code(temp); }
            ;

funcion: IDENTIF '(' lista_parametros ')' '{'
            {
                // Guardamos el nombre de la función actual
                strcpy(current_function, $1.code);
                clear_local_symbols();
            }
            lista_sentencias return '}'
            {
                sprintf(temp, "(defun %s (%s)%s\n%s)\n", $1.code, $3.code, $7.code, $8.code);
                $$.code = gen_code(temp);
                clear_local_symbols();
                current_function[0] = '\0'; // Limpiamos el nombre de la función actual
            }
         ;


lista_parametros: /* lambda */                  { $$.code = gen_code(""); }
                  | INTEGER IDENTIF parametro   { insert_local_symbol($2.code);
                                                  sprintf(temp, "%s%s", $2.code, $3.code);
                                                  $$.code = gen_code(temp); }
                  ;

parametro:  /* lambda */                        { $$.code = gen_code(""); }
            | ',' INTEGER IDENTIF parametro     { insert_local_symbol($3.code);
                                                  sprintf(temp, " %s%s", $3.code, $4.code);
                                                  $$.code = gen_code(temp); }
            ;


return:     /* lambda */                            { $$.code = gen_code(""); }
            | RETURN expresion ';'                  { sprintf(temp, "(return-from %s %s)", current_function, $2.code);
                                                        $$.code = gen_code(temp); }
            ;


%%                            // SECCION 4    Codigo en C

int n_line = 1 ;

int yyerror (mensaje)
char *mensaje ;
{
    fprintf (stderr, "%s en la linea %d\n", mensaje, n_line) ;
    printf ( "\n") ;	// bye
}

char *int_to_string (int n)
{
    sprintf (temp, "%d", n) ;
    return gen_code (temp) ;
}

char *char_to_string (char c)
{
    sprintf (temp, "%c", c) ;
    return gen_code (temp) ;
}

char *my_malloc (int nbytes)       // reserva n bytes de memoria dinamica
{
    char *p ;
    static long int nb = 0;        // sirven para contabilizar la memoria
    static int nv = 0 ;            // solicitada en total

    p = malloc (nbytes) ;
    if (p == NULL) {
        fprintf (stderr, "No queda memoria para %d bytes mas\n", nbytes) ;
        fprintf (stderr, "Reservados %ld bytes en %d llamadas\n", nb, nv) ;
        exit (0) ;
    }
    nb += (long) nbytes ;
    nv++ ;

    return p ;
}

/// Implementación de funciones para la tabla de símbolos locales ///

// Inserta un símbolo en la tabla de símbolos locales
void insert_local_symbol(char *name) {
    t_local_symbol *new_symbol; 
    new_symbol = (t_local_symbol *)my_malloc(sizeof(t_local_symbol));
    new_symbol->name = gen_code(name);
    new_symbol->next = local_symbols;
    local_symbols = new_symbol;
}

// Comprueba si un símbolo está en la tabla de símbolos locales
int is_local_symbol(char *name) {
    t_local_symbol *symbol = local_symbols;
    while (symbol != NULL) {
        if (strcmp(symbol->name, name) == 0) {
            return 1;
        }
        symbol = symbol->next;
    }
    return 0;
}

// Limpia la tabla de símbolos locales
void clear_local_symbols() {
    t_local_symbol *symbol = local_symbols;
    t_local_symbol *temp;
    while (symbol != NULL) {
        temp = symbol;
        symbol = symbol->next;
        free(temp->name);
        free(temp);
    }
    local_symbols = NULL;
}

// Devuelve el nombre apropiado para una variable
char *get_variable_name(char *name) {
    if (is_local_symbol(name) && strlen(current_function) > 0) {
        // Concatenamos en las variables locales
        sprintf(temp, "%s_%s", current_function, name);
        return gen_code(temp);
    } else {
        // Omitimos en las globales
        return name;
    }
}

/***************************************************************************/
/********************** Seccion de Palabras Reservadas *********************/
/***************************************************************************/

typedef struct s_keyword { // para las palabras reservadas de C
    char *name ;
    int token ;
} t_keyword ;

t_keyword keywords [] = { // define las palabras reservadas y los
    "main",        MAIN,           // y los token asociados
    "while",       WHILE,
    "if",          IF,
    "else",        ELSE,
    "for",         FOR,
    "int",         INTEGER,
    "puts",        PUTS,
    "printf",      PRINTF,
    "||",          OR,
    "&&",          AND,
    "==",          IGUAL,
    "!=",          DISTINTO,
    "<=",          MENORIGUAL,
    ">=",          MAYORIGUAL,
    "return",      RETURN,
    NULL,          0               // para marcar el fin de la tabla
} ;

t_keyword *search_keyword (char *symbol_name)
{                                  // Busca n_s en la tabla de pal. res.
                                   // y devuelve puntero a registro (simbolo)
    int i ;
    t_keyword *sim ;

    i = 0 ;
    sim = keywords ;
    while (sim [i].name != NULL) {
	    if (strcmp (sim [i].name, symbol_name) == 0) {
		                             // strcmp(a, b) devuelve == 0 si a==b
            return &(sim [i]) ;
        }
        i++ ;
    }

    return NULL ;
}

 
/***************************************************************************/
/******************* Seccion del Analizador Lexicografico ******************/
/***************************************************************************/

char *gen_code (char *name)     // copia el argumento a un
{                                      // string en memoria dinamica
    char *p ;
    int l ;
	
    l = strlen (name)+1 ;
    p = (char *) my_malloc (l) ;
    strcpy (p, name) ;
	
    return p ;
}


int yylex ()
{
// NO MODIFICAR ESTA FUNCION SIN PERMISO
    int i ;
    unsigned char c ;
    unsigned char cc ;
    char ops_expandibles [] = "!<=|>%&/+-*" ;
    char temp_str [256] ;
    t_keyword *symbol ;

    do {
        c = getchar () ;

        if (c == '#') {	// Ignora las lineas que empiezan por #  (#define, #include)
            do {		//	OJO que puede funcionar mal si una linea contiene #
                c = getchar () ;
            } while (c != '\n') ;
        }

        if (c == '/') {	// Si la linea contiene un / puede ser inicio de comentario
            cc = getchar () ;
            if (cc != '/') {   // Si el siguiente char es /  es un comentario, pero...
                ungetc (cc, stdin) ;
            } else {
                c = getchar () ;	// ...
                if (c == '@') {	// Si es la secuencia //@  ==> transcribimos la linea
                    do {		// Se trata de codigo inline (Codigo embebido en C)
                        c = getchar () ;
                        putchar (c) ;
                    } while (c != '\n') ;
                } else {		// ==> comentario, ignorar la linea
                    while (c != '\n') {
                        c = getchar () ;
                    }
                }
            }
        } else if (c == '\\') c = getchar () ;
		
        if (c == '\n')
            n_line++ ;

    } while (c == ' ' || c == '\n' || c == 10 || c == 13 || c == '\t') ;

    if (c == '\"') {
        i = 0 ;
        do {
            c = getchar () ;
            temp_str [i++] = c ;
        } while (c != '\"' && i < 255) ;
        if (i == 256) {
            printf ("AVISO: string con mas de 255 caracteres en linea %d\n", n_line) ;
        }		 	// habria que leer hasta el siguiente " , pero, y si falta?
        temp_str [--i] = '\0' ;
        yylval.code = gen_code (temp_str) ;
        return (STRING) ;
    }

    if (c == '.' || (c >= '0' && c <= '9')) {
        ungetc (c, stdin) ;
        scanf ("%d", &yylval.value) ;
//         printf ("\nDEV: NUMBER %d\n", yylval.value) ;        // PARA DEPURAR
        return NUMBER ;
    }

    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
        i = 0 ;
        while (((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9') || c == '_') && i < 255) {
            temp_str [i++] = tolower (c) ;
            c = getchar () ;
        }
        temp_str [i] = '\0' ;
        ungetc (c, stdin) ;

        yylval.code = gen_code (temp_str) ;
        symbol = search_keyword (yylval.code) ;
        if (symbol == NULL) {    // no es palabra reservada -> identificador antes vrariabre
//               printf ("\nDEV: IDENTIF %s\n", yylval.code) ;    // PARA DEPURAR
            return (IDENTIF) ;
        } else {
//               printf ("\nDEV: OTRO %s\n", yylval.code) ;       // PARA DEPURAR
            return (symbol->token) ;
        }
    }

    if (strchr (ops_expandibles, c) != NULL) { // busca c en ops_expandibles
        cc = getchar () ;
        sprintf (temp_str, "%c%c", (char) c, (char) cc) ;
        symbol = search_keyword (temp_str) ;
        if (symbol == NULL) {
            ungetc (cc, stdin) ;
            yylval.code = NULL ;
            return (c) ;
        } else {
            yylval.code = gen_code (temp_str) ; // aunque no se use
            return (symbol->token) ;
        }
    }

//    printf ("\nDEV: LITERAL %d #%c#\n", (int) c, c) ;      // PARA DEPURAR
    if (c == EOF || c == 255 || c == 26) {
//         printf ("tEOF ") ;                                // PARA DEPURAR
        return (0) ;
    }

    return c ;
}


int main ()
{
    yyparse () ;
}