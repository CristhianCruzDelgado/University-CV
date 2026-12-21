%{
const {
  buildArrayType,
  buildAssignmentStatement,
  buildBasicType,
  buildBinary,
  buildBlock,
  buildBooleanLiteral,
  buildBreakStatement,
  buildDecl,
  buildDoWhileStatement,
  buildIdentifier,
  buildIfStatement,
  buildLogical,
  buildMemberExpression,
  buildNumericLiteral,
  buildPrintStmt,
  buildProgram,
  buildStringLiteral,
  buildSystemIdentifier,
  buildUnary,
  buildVariable,
  buildWhileStatement
} = require('./ast-builders.cjs');

/**
 * By default, the parser would not know how to decide the dailing else. We 
 * resolve this by assigning a lower precedence to the IF-without-ELSE production
 * using `%prec THEN`, so that ELSE is always associated with the nearest IF.
 */
%}

%token IF ELSE WHILE DO BREAK TRUE FALSE INT FLOAT CHAR BOOL PRINT
%token ID NUM_DEC NUM STR
%token EQ NE LE GE LT GT OR AND NOT
%token EOF

%start program
%nonassoc THEN
%nonassoc ELSE

%%

program 
  : block EOF
    { return buildProgram($1, @$); }
  ;

block
  : '{' decls stmts '}'
    { $$ = buildBlock($2.concat($3), @$); }
  ;

decls
  : decls decl
    { $$ = $1.concat($2); }
  |
    { $$ = []; }
  ;

decl
  : type ID ';'
    { $$ = buildDecl($1, $2, @$); }
  ;

type
  : type '[' NUM ']'
    { $$ = buildArrayType($1, parseInt($3), @$); }
  | basic
    { $$ = $1; }
  ;

basic
  : BOOL  
    { $$ = buildBasicType('bool');  }
  | FLOAT 
    { $$ = buildBasicType('float'); }
  | INT   
    { $$ = buildBasicType('int');   }
  | CHAR  
    { $$ = buildBasicType('char');  }
  ;

stmts
  : stmts stmt
    { $$ = $2 !== null ? $1.concat([$2]) : $1; }
  |
    { $$ = []; }
  ;

stmt
  : loc '=' bool ';'
    { $$ = buildAssignmentStatement($1, $3, @$, @3); }
  | IF '(' bool ')' stmt %prec THEN
    { $$ = buildIfStatement($3, $5, null, @$); }
  | IF '(' bool ')' stmt ELSE stmt
    { $$ = buildIfStatement($3, $5, $7, @$); }
  | WHILE '(' bool ')' stmt
    { $$ = buildWhileStatement($3, $5, @$); }
  | DO stmt WHILE '(' bool ')' ';'
    { $$ = buildDoWhileStatement($2, $5, @$); }
  | BREAK ';'
    { $$ = buildBreakStatement(@$); }
  | PRINT '(' bool ')' ';'
    { $$ = buildPrintStmt($3, @$); }
  | block
    { $$ = $1; }
  | ';'
    { $$ = null; }
  ;
    
loc 
  : loc '[' bool ']'
    { $$ = buildMemberExpression($1, $3, @$, true); }
  | ID
    { $$ = buildIdentifier($1, @$); }
  ;

bool
  : bool OR join
    { $$ = buildLogical('||', $1, $3, @$); }
  | join
    { $$ = $1; }
  ;

join
  : join AND equality
    { $$ = buildLogical('&&', $1, $3, @$); }
  | equality
    { $$ = $1; }
  ;

equality
  : equality EQ rel
    { $$ = buildBinary('===', $1, $3, @$); }
  | equality NE rel
    { $$ = buildBinary('!==', $1, $3, @$); }
  | rel
    { $$ = $1; }
  ;

rel 
  : expr LT expr
    { $$ = buildBinary('<', $1, $3, @$); }
  | expr LE expr
    { $$ = buildBinary('<=', $1, $3, @$); }
  | expr GT expr
    { $$ = buildBinary('>', $1, $3, @$); }
  | expr GE expr
    { $$ = buildBinary('>=', $1, $3, @$); }
  | expr
    { $$ = $1; }
  ;

expr 
  : expr '+' term
    { $$ = buildBinary('+', $1, $3, @$); }
  | expr '-' term
    { $$ = buildBinary('-', $1, $3, @$); }
  | term
    { $$ = $1; }
  ;

term
  : term '*' unary
    { $$ = buildBinary('*', $1, $3, @$); }
  | term '/' unary
    { $$ = buildBinary('/', $1, $3, @$); }
  | unary
    { $$ = $1; }
  ;

unary
  : NOT unary
    { $$ = buildUnary('!', $2, @$); }
  | '-' unary
    { $$ = buildUnary('-', $2, @$); }
  | factor
    { $$ = $1; }
  ;

factor
  : '(' bool ')' 
    { $$ = $2; }
  | loc
    { $$ = $1; }
  | NUM
    { $$ = buildNumericLiteral(parseInt($1), @$); }
  | NUM_DEC
    { $$ = buildNumericLiteral(parseFloat($1), @$); }
  | TRUE
    { $$ = buildBooleanLiteral(true, @$); }
  | FALSE
    { $$ = buildBooleanLiteral(false, @$); }
  | STR
    { $$ = buildStringLiteral($1, @$); }
  ;

%%
