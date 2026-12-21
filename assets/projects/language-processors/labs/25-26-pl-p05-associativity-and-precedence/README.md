# Lab 5: associativity and precedence

Language Processors, Universidad de La Laguna, 2025–2026.

The calculator of lab 4 with parentheses and with the associativity and precedence of its operators, worked out with derivations and trees and checked with Jest tests.

## Layout

- `README.md`: the report.
- `src/grammar.jison`: the grammar, and `src/index.js`, the program that uses the generated parser.
- `__tests__/`: Jest tests.
- `docs/p05-assignment.pdf`: statement, in Spanish.

## Build

Requires Node.js. From this folder:

```shell
npm install
npm run build   # generates the parser from the grammar
```

## Run

```shell
npm start   # builds the parser and runs src/index.js
npm test    # runs the tests
```

## Report

### 0. Setting up the project

The assignment was developed on the virtual machine **PL2526-30**.

The recommended way to work is from your local machine, connecting remotely to the virtual machine through a development environment such as VS Code.

Once in the working environment, build the project and check that the tests pass.

To build and run the tests:

- $ npx jison src/grammar.jison -o src/parser.js
- $ npm test

```
drwxrwxr-x 217 user    user    12288 Feb 25 09:58 node_modules
-rw-rw-r--   1 user    user    1258 Feb 25 09:55 package.json
-rw-rw-r--   1 user    user    166986 Feb 25 09:58 package-lock.json
-rw-rw-r--   1 user    user     971 Feb 25 09:55 README.md
drwxrwxr-x   2 user    user    4096 Feb 25 09:59 src
  -rw-rw-r-- 1 user    user     899 Feb 25 09:55 grammar.jison
  -rwxrwxr-x 1 user    user     282 Feb 25 09:55 index.js
  -rw-rw-r-- 1 user    user    21374 Feb 25 09:59 parser.js
drwxrwxr-x   2 user    user    4096 Feb 25 09:55 __tests__
  -rw-rw-r-- 1 user    user    4275 Feb 25 09:55 parser.test.js
  -rw-rw-rw- 1 user    user    3396 Mar  5 16:10 prec.test.js
```

### 1. Grammar, derivations and trees

Starting from the grammar studied in this assignment, and before implementing it,
some derivations were worked out to check how the operators behave:

* 4.0-2.0*3.0
- L ⇒ E EOF
  ⇒ E OPAD T EOF
  ⇒ E OPAD T OPMU R EOF
  ⇒ E OPAD T OPMU F EOF
  ⇒ E OPAD T OPMU NUMBER EOF
  ⇒ E OPAD F OPMU NUMBER EOF
  ⇒ E OPAD NUMBER OPMU NUMBER EOF
  ⇒ T OPAD NUMBER OPMU NUMBER EOF
  ⇒ F OPAD NUMBER OPMU NUMBER EOF
  ⇒ NUMBER OPAD NUMBER OPMU NUMBER EOF

```mermaid
graph TD

E --> E1
E --> OPAD["-"]
E --> T

E1 --> T1
T1 --> R1
R1 --> F1
F1 --> NUMBER1["4.0"]

T --> T2
T --> OPMU["*"]
T --> R2

T2 --> R3
R3 --> F2
F2 --> NUMBER2["2.0"]

R2 --> F3
F3 --> NUMBER3["3.0"]
```

* 2\*\*3\*\*2
- L ⇒ E EOF
  ⇒ T EOF
  ⇒ R EOF
  ⇒ F OPOW R EOF
  ⇒ NUMBER OPOW R EOF
  ⇒ NUMBER OPOW F OPOW R EOF
  ⇒ NUMBER OPOW NUMBER OPOW R EOF
  ⇒ NUMBER OPOW NUMBER OPOW F EOF
  ⇒ NUMBER OPOW NUMBER OPOW NUMBER EOF

```mermaid
graph TD

L --> E
L --> EOF

E --> T
T --> R

R --> F1
R --> OPOW
R --> R2

F1 --> NUMBER1["2"]

R2 --> F2
R2 --> OPOW
R2 --> R3

F2 --> NUMBER2["3"]

R3 --> F3
F3 --> NUMBER3["2"]
```

* 7-4/2
L ⇒ E EOF
  ⇒ E OPAD T EOF
  ⇒ E OPAD T OPMU R EOF
  ⇒ E OPAD T OPMU F EOF
  ⇒ E OPAD T OPMU NUMBER EOF
  ⇒ E OPAD R OPMU NUMBER EOF
  ⇒ E OPAD F OPMU NUMBER EOF
  ⇒ E OPAD NUMBER OPMU NUMBER EOF
  ⇒ T OPAD NUMBER OPMU NUMBER EOF
  ⇒ F OPAD NUMBER OPMU NUMBER EOF
  ⇒ NUMBER OPAD NUMBER OPMU NUMBER EOF

```mermaid
graph TD;

L --> E
L --> EOF

E --> E1
E --> OPAD
E --> T

E1 --> T1
T1 --> R1
R1 --> F1
F1 --> NUMBER1["7"]

T --> T2
T --> OPMU
T --> R2

T2 --> R3
R3 --> F2
F2 --> NUMBER2["4"]

R2 --> F3
F3 --> NUMBER3["2"]
```

### 2. Analysis of a context-free grammar in a **.jison** file

Given a `grammar.jison` file that defines this parser:

```
%start L
%token NUMBER OPOW OPAD OPMU EOF INVALID
%%

L
    : E EOF
        { return $E; }
    ;

E
    : E OPAD T
        { $$ = operate($OPAD, $E, $T); }
    | T
        { $$ = $T; }
    ;

T
    : T OPMU R
        { $$ = operate($OPMU, $T, $R); }
    | R
        { $$ = $R; }
    ;

R
    : F OPOW R
        { $$ = operate($OPOW, $F, $R); }
    | F
        { $$ = $F; }
    ;

F
    : NUMBER
        { $$ = Number($NUMBER); }
    | '(' E ')'
        { $$ = $E; }
    ;
%%
```

Operator associativity

The OPAD and OPMU operators are left-associative, since their productions are left-recursive:

- E → E OPAD T
- T → T OPMU R

This means that expressions are grouped from left to right.
On the other hand, the OPOW operator is right-associative, since its production is right-recursive:

- R → F OPOW R

This means that expressions are grouped from right to left.
Operator precedence is set by the hierarchy of the nonterminals in the grammar.

- E → T
- T → R
- R → F

This means that operations defined at deeper levels of the syntax tree have higher precedence.
So the deeper an operator appears in the syntax tree, the higher its precedence when the expression is evaluated.

### 3. Adding tests for associativity and precedence

Tests added:

```JavaScript
  test('should handle multiplication before addition', () => {
    expect(parse("2 + 3 * 4")).toBe(14);        // 2 + (3 * 4) = 14
    expect(parse("2 * 3 + 4")).toBe(10);        // (2 * 3) + 4 = 10
    expect(parse("2 + 3 * 4 + 5")).toBe(19);    // 2 + (3 * 4) + 5 = 19
  });
  test('should handle left associativity for subtraction and division', () => {
    expect(parse("10 - 3 - 2")).toBe(5);        // (10 - 3) - 2 = 5
    expect(parse("10 / 2 / 5")).toBe(1);        // (10 / 2) / 5 = 1
  });
  test('should handle right associativity for exponentiation', () => {
    expect(parse("2 ** 3 ** 2")).toBe(512);     // 2 ** (3 ** 2) = 512
    expect(parse("(2 ** 3) ** 2")).toBe(64);    // (2 ** 3) ** 2 = 64
  });
  test('should handle decimal numbers and scientific notation', () => {
    expect(parse("2.5 * 2")).toBeCloseTo(5);    // 2.5 * 2 = 5
    expect(parse("1.5 + 2.5")).toBeCloseTo(4);  // 1.5 + 2.5 = 4
    expect(parse("2e2 + 1")).toBeCloseTo(201);  // 2e2 + 1 = 201
  });
```

### 4. Adding regular expressions to the language of the context-free grammar

Given a `grammar.jison` file that defines this parser:

```
lex
%%
\s+|\/\/.*|\/\*[\s\S]*\*\/            { /* skips */;      }
[0-9]+(\.[0-9]+)?([eE][+-]?[0-9]+)?   { return 'NUMBER';  }
"**"                                  { return 'OPOW';    }
[*/]                                  { return 'OPMU';    }
[-+]                                  { return 'OPAD';    }
"("                                   { return '(';       }
")"                                   { return ')';       }
<<EOF>>                               { return 'EOF';     }
.                                     { return 'INVALID'; }
/lex
``` 

These new regular expressions were added:

- `"("`
- `")"`

### 5. Adding more tests to the project

Tests added:

```JavaScript
test('should handle parentheses correctly', () => {
  expect(parse("(2 + 3) * 4")).toBe(20);           // (2 + 3) * 4 = 20
  expect(parse("2 * (3 + 4)")).toBe(14);           // 2 * (3 + 4) = 14
  expect(parse("(2 + 3) * (4 + 1)")).toBe(25);     // (2 + 3) * (4 + 1) = 25
  expect(parse("(1.5 + 2.5) * 2")).toBeCloseTo(8); // (1.5 + 2.5) * 2 = 8
});
```

### Conclusions
This report meets the following list of objectives:

0. Setting up the project
1. Grammar, derivations and trees
2. Analysis of a context-free grammar in a **.jison** file
3. Adding tests for associativity and precedence
4. Adding regular expressions to the language of the context-free grammar
5. Adding more tests to the project
