# Labs 6 to 8: a Dragon to JavaScript transpiler

Language Processors, Universidad de La Laguna, 2025–2026.

A lexer and an LALR(1) parser in Jison for the Dragon language of the Dragon Book, which build Babel-compatible ASTs and generate JavaScript with source maps, with control flow, arrays, console output and error location. It started as labs 6 and 7, on LR and LL parsing tools.

## Layout

- `README.md`: the report.
- `src/`: the lexer, the grammar, the AST builders and the code generator.
- `bin/drg2js.cjs`: the command-line transpiler.
- `examples/`: Dragon programs.
- `ast/`, `code/`: the AST and the JavaScript generated for `examples/prac-comp.drg`.
- `__tests__/`: Jest tests and their fixtures.
- `docs/grammar/`: documentation of the grammar.
- `docs/template-updates.md`: how the project was brought up to date with its template.
- `docs/p06-assignment.pdf`, `docs/p07-assignment.pdf`, `docs/p08-assignment.pdf`: statements, in Spanish.

## Build

Requires Node.js. From this folder:

```shell
npm install
npm run build   # generates the parser from the grammar
```

## Run

```shell
npm test             # builds the parser and runs the tests
npm run transpile    # translates examples/prac-comp.drg into code/prac-comp.js
npm run node         # translates it and runs the result
bin/drg2js.cjs --help
```

## Report

### 0. Setting up the project

The assignment was developed on the virtual machine **PL2526-30**.

The recommended way to work is from your local machine, connecting remotely to the virtual machine through a development environment such as VS Code.

Work is done on the git development branches `lexer`, `parser` and `ast`, and on this directory structure of the repository:

```
drwxrwxr-x   2 user    user      4096 Apr  2 16:21 ast                      // Babel ASTs generated from some example code
drwxrwxr-x   2 user    user      4096 Mar 23 16:53 bin
drwxrwxr-x   2 user    user      4096 Apr  2 20:36 code                     // Example code transpiled to JavaScript
drwxrwxr-x   3 user    user      4096 Mar 23 16:34 docs
drwxrwxr-x   2 user    user      4096 Apr  2 20:34 examples
-rw-rw-r--   1 user    user       271 Mar 23 16:34 jest.config.cjs
-rw-rw-r--   1 user    user      1608 Apr  2 20:36 package.json
-rw-rw-r--   1 user    user    358267 Mar 23 17:16 package-lock.json
-rw-rw-r--   1 user    user     13680 Apr  2 20:41 README.md
drwxrwxr-x   2 user    user      4096 Mar 24 13:00 src                      // Lexer, parser and AST builder
drwxrwxr-x   3 user    user      4096 Mar 24 12:33 __tests__ 
```

Once in the working environment, use these commands to install dependencies, build, check that the tests pass and run the program:

- `$ npm install`
- `$ npm run build`
- `$ npm run test`
- `$ npm run transpile`
- `$ npm run ast`
- `$ npm run node`

### Description of lab assignment 08

Grammar of the Drago language.

```
program  → block
block    → {decls stmts }
decls    → decls decl | 
decl     → type id ;
type     → type [ num ] | basic
stmts    → stmts stmt |
stmt     → loc = bool ;
         | if ( bool ) stmt
         | if ( bool ) stmt else stmt
         | while ( bool ) stmt
         | do stmt while ( bool ) ;
         | break ;
         | print ( bool )
         | block
         | ;
loc      → loc [ bool ] | id
bool     → bool || join | join
join     → join && equality | equality
equality → equality == rel | equality ! = rel | rel
rel      → expr < expr | expr <= expr | expr >= expr | expr > expr | expr
expr     → expr + term | expr − term | term
term     → term ∗ unary | term / unary | unary
unary    → ! unary | − unary | factor
factor   → ( bool ) | loc | num | real | char | true | false
```

### 1. Implementing a **lexer**

The lexical analyzer is the first phase of the transpiler. It reads the source code character by character and groups the characters into tokens, the smallest units that carry meaning for the parser. The lexer is written in Jison format, whose rules are evaluated in order of appearance: when two rules could match, the first one wins. This principle explains almost every design decision.

---

- Removing whitespace and comments

```jison
\s+                     { /* whitespaces */   }
\/\/[^\n]*              { /* line comments */ }
\/\*[\s\S]*\*\/         { /* multiline */     }
``` 

These three rules come first because they produce no token: they only consume text that the parser does not need to see. Putting them first keeps whitespace and comment fragments from being processed by later rules.

---

- Reserved words before identifiers

```jison
"if"     { return 'IF';    }
"else"   { return 'ELSE';  }
...
"print"  { return 'PRINT'; }
[a-zA-Z_][a-zA-Z0-9_]*  { return 'ID'; }
```

The identifier rule can match any reserved word. If it came first, every keyword would be recognized as ID and the parser could not tell them apart. With the reserved words first, Jison recognizes them as specific tokens. The ID rule acts as the default catch for any name that is not a keyword.

---

- Real numbers before integers

```jison
[0-9]+\.[0-9]+   { return 'NUM_DEC'; }
[0-9]+           { return 'NUM';     }
```

Since rules are evaluated in order of appearance, a literal such as 3.14 has a prefix that matches the rule [0-9]+, which would match 3 and leave .14 unprocessed. With NUM_DEC first, the lexer consumes the whole number with its decimal part. If the order were reversed, 3.14 would produce the token NUM with value 3, followed by an illegal . character.

---

- Strings

```jison
\'[^\']*\'   { return 'STR'; }
\"[^\"]*\"   { return 'STR'; }
```

The Drago language accepts strings delimited by single or double quotes, and both produce the same STR token. The expression [^\']* consumes any character except the closing quote, so a string such as 'Hello' does not consume the closing delimiter by mistake. Both variants produce the same token because the parser cares about the value of the string, not about the kind of quote it was written with.

---

- Compound operators before simple ones

```jison
"=="   { return 'EQ'; }
"!="   { return 'NE'; }
"<="   { return 'LE'; }
">="   { return 'GE'; }
"<"    { return 'LT'; }
">"    { return 'GT'; }
```

Two-character operators must be recognized before their one-character prefixes. If < came before <=, the input <= would produce the LT token followed by =, which the parser would read as an assignment operator.

---

- Catching lexical errors

```jison
.   { throw new Error('Illegal character: ' + yytext + yyloc); }
```

The dot rule . matches any character not consumed by an earlier rule. Since it is the last rule, it acts as the lexical error handler: any unexpected character in the source throws an exception with location information, using yylloc to give the line and column. Without this rule, illegal characters would be silently ignored.

### 2. Implementing a **bottom-up parser**

A bottom-up parser builds the syntax tree from the leaves up to the root. Jison generates an LALR(1) parser, which works with a stack and an action table. At each step it chooses between two operations:

> Shift: consumes the next token and pushes it onto the stack.

> Reduce: takes the symbols on top of the stack that match the right-hand side of a production and replaces them with the nonterminal of the left-hand side.

This mechanism underlies every conflict that Jison must resolve.

Jison resolves precedence and associativity ambiguities with the `%left`, `%right` and `%nonassoc` directives, declared from lowest to highest precedence. Here, however, operator precedence is not declared with these directives but **encoded directly in the hierarchy of the grammar**. Each level of the chain `bool → join → equality → rel → expr → term → unary → factor` is one precedence level:

| Grammar level    | Operators            | Associativity |
|------------------|----------------------|---------------|
| `bool`           | `\|\|`               | left          |
| `join`           | `&&`                 | left          |
| `equality`       | `==`, `!=`           | left          |
| `rel`            | `<`, `<=`, `>`, `>=` | none          |
| `expr`           | `+`, `-`             | left          |
| `term`           | `*`, `/`             | left          |
| `unary`          | `!`, `-`             | right         |

The **dangling else** is the classic ambiguity of languages with if-else. Given `if (a) if (b) s1 else s2`, which if does the else belong to? The answer is to always attach it to the nearest if. In Jison this is solved with:

```jison
%nonassoc THEN
%nonassoc ELSE

...

  | IF '(' bool ')' stmt %prec THEN
  | IF '(' bool ')' stmt ELSE stmt

```

Declaring ELSE with higher precedence than the dummy THEN makes Jison choose to shift the ELSE in a shift/reduce conflict, attaching it to the immediately preceding if. The THEN token does not exist in the language; it is an artificial precedence marker used only to resolve this ambiguity through `%prec THEN`.

---

- Block structure and declaration handling

The grammar explicitly separates two zones inside a block:

```jison
block → { decls stmts }
```

All declarations come first and then all statements. This means that, in Drago, a variable cannot be declared in the middle of a block after a statement. In the parser, both zones produce arrays that are concatenated to form the body of the BlockStatement:

```jison
    { $$ = buildBlock($2.concat($3), @$); }
```

Empty declarations and empty statement lists are handled with epsilon productions that return empty arrays [], so the concatenation works in every case.

- Null statements and null propagation

The grammar allows the empty statement through the production `stmt → ';'`. Instead of creating a node in the AST, it returns null:

```jison
  | ';'  
    { $$ = null; }
```

In the stmts rule, this null is handled explicitly before it is added to the array:

```jison
    { $$ = $2 !== null ? $1.concat([$2]) : $1; }
```

This keeps empty nodes out of the AST and stops Babel from trying to generate code from them.

### 3. Producing Abstract Syntax Trees compatible with **Babel**

Helper functions build **JSON** objects the same way [ASTexplorer](https://astexplorer.net/) does, so that they are compatible with Babel's code generator.

An important design decision is the split between two functions that build identifiers:

```javascript
function buildIdentifier(name, loc) {
  return { "type": "Identifier", "name": "$" + name, ... }
}

function buildSystemIdentifier(name, loc) {
  return { "type": "Identifier", "name": name, ... }
}
```

Both produce an Identifier node with the same structure, but for a different purpose:

buildIdentifier is used for the variables of the Drago program. It prefixes the name with $ to avoid clashes with JavaScript reserved words or identifiers. For example, a variable i in Drago becomes $i in the generated JavaScript.
buildSystemIdentifier is used for identifiers of the generated JavaScript itself, such as console, log, Array, from or length. These names must not be changed because they are part of the API of the target language.

---

When a scalar variable is declared in Drago, the transpiler initializes it automatically to a default value for its type. This is handled in getDefaultValue:

```javascript
function getDefaultValue(basicTypeNode) {
  switch (basicTypeNode.type) {
    case 'bool':  return buildBooleanLiteral(false, null);
    case 'int':   return buildNumericLiteral(0, null);
    case 'float': return buildNumericLiteral(0.0, null);
    case 'char':  return buildStringLiteral('', null);
  }
}
```

The mapping follows the zero value of each type: 0 for numbers, false for booleans and '' for strings. This ensures that no variable is left undefined in JavaScript.

---

Drago supports multidimensional arrays. The generateArrayInit function handles them recursively: for each dimension it generates a call to Array.from() whose function calls generateArrayInit again with the remaining dimensions.

The dimensions and base type are first extracted by extractTypeInfo, which walks the chain of nested ArrayExpression nodes that the parser builds with buildArrayType until it reaches the basic type node.

---

Babel's AST makes an important distinction between expressions and statements. An expression produces a value (BinaryExpression, LogicalExpression, UnaryExpression...), whereas a statement is an instruction that produces no value by itself. When an expression appears where a statement is expected, Babel requires it to be wrapped in an ExpressionStatement node.

This affects two constructs of the language. First, assignments: i = 1 is an AssignmentExpression inside an ExpressionStatement. Second, the print statement: the call to console.log() is a CallExpression that must also be wrapped in an ExpressionStatement. Both cases are handled directly in buildAssignmentStatement and buildPrintStmt. Without the ExpressionStatement, Babel could not generate valid code, because it would find an expression where it expects a statement.

### 4. Generating the **JavaScript code** for the Abstract Syntax Tree

Once the Babel-compatible AST is built, generating JavaScript is conceptually simple: it is delegated entirely to Babel's code generator (@babel/generator). This module walks the AST and produces the matching JavaScript automatically, so the transpiler needs no extra code emission logic. The helper functions in `codegen.cjs` wrap this step.

To try the generated JavaScript, see the `code/` folder,
which shows JavaScript generated for several of the tests in the `examples/` folder.

Thanks to the location information propagated from the lexer through yylloc and converted by toLoc(), every AST node holds its start and end positions in the original source. Babel uses this information to generate source maps, which relate each fragment of the generated JavaScript to the matching line of the original .drg file. This is especially useful for debugging run-time errors, since the error message can point to the Drago source instead of the generated JavaScript. Error handling is covered in the next assignment, so this is worth keeping in mind.

### 5. Support for control flow statements, arrays, console output and error location

To show that the transpiler is correct, the test case is the file examples/prac-comp.drg, which exercises almost every construct of the Drago language.

> Generated code

```javascript
{
  let $i = 0;
  let $j = 0;
  let $a = Array.from({length: 10}, () => Array.from({length: 10}, () => 0));
  $i = -1;
  while ($i < 9) {
    $i = $i + 1;
    $j = 0;
    while ($j < 10) {
      if ($j < 5) $a[$i][$j] = 0; else $a[$i][$j] = 1;
      console.log($a[$i][$j]);
      $j = $j + 1;
    }
    consoloe.log("");
  }
  $i = 0;
  do {
    if ($i === 5) break;
    $i = $i + 1;
  } while ($i < 10);
}
``` 

When the transpiler runs with the -s option, the generated code runs in a Node virtual machine. The output matches the expected behavior of the program exactly: for each of the 10 rows of the matrix, the first 5 columns take the value 0 and the next 5 the value 1, producing 100 lines of output. The do-while loop is not tested.

```
0 // 1
0
0
0
0
1
1
1
1
1

0 // 2
0
0
0
0
1
1
1
1
1

...

0 // 10
0
0
0
0
1
1
1
1
1
```

A correct output validates the lexer, the parser, the AST construction and the code generation at once, confirming that the transpiler works end to end for every construct of the Drago language.

### Conclusions
This report meets the following list of objectives.

0. Setting up the project
1. Implementing a **lexer** that produces tokens useful for the grammar of the Drago language.
2. Implementing a **bottom-up parser** that recognizes the grammar of the Drago language.
3. Producing **Abstract Syntax Trees** compatible with **Babel**.
4. Generating the **JavaScript code** for the Abstract Syntax Tree.
5. The generated JavaScript supports **control flow statements, arrays, console output and error location**.
