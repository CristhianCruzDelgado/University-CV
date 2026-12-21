# Lab 4: syntax-directed translation

Language Processors, Universidad de La Laguna, 2025–2026.

An expression calculator defined in Jison, extended with new strings and regular expressions: single-line and multi-line comments, and decimal and scientific numbers. Tested with Jest.

## Layout

- `README.md`: the report.
- `src/grammar.jison`: the grammar, and `src/index.js`, the program that uses the generated parser.
- `__tests__/`: Jest tests.
- `docs/p04-assignment.pdf`: statement, in Spanish.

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

### 1. Setting up the project

The assignment was developed on the virtual machine **PL2526-30**.

The recommended way to work is from your local machine, connecting remotely to the virtual machine through a development environment such as VS Code.

Once in the working environment, build the project and check that the tests pass.

```
drwxrwxr-x 217 user    user     12288 Feb 25 09:58 node_modules
-rw-rw-r--   1 user    user      1258 Feb 25 09:55 package.json
-rw-rw-r--   1 user    user    166986 Feb 25 09:58 package-lock.json
-rw-rw-r--   1 user    user       971 Feb 25 09:55 README.md
drwxrwxr-x   2 user    user      4096 Feb 25 09:59 src
-rw-rw-r-- 1 user    user      899 Feb 25 09:55 grammar.jison
-rwxrwxr-x 1 user    user      282 Feb 25 09:55 index.js
-rw-rw-r-- 1 user    user    21374 Feb 25 09:59 parser.js
drwxrwxr-x   2 user    user      4096 Feb 25 09:55 __tests__
-rw-rw-r-- 1 user    user    4275 Feb 25 09:55 parser.test.js
```

### 2. Analysis of a context-free grammar in a `.jison` file

Given a `grammar.jison` file that defines:

```
%lex
%%
\s+ { /* skip whitespace */; }
[0-9]+ { return 'NUMBER'; }
"**" { return 'OP'; }
[-+*/] { return 'OP'; }
<<EOF>> { return 'EOF'; }
. { return 'INVALID'; }
/lex
```

`/* skip whitespace */` ignores whitespace without producing a token, whereas returning a token creates an element that matters to the parser.

For the input `123**45+@`, the token sequence is NUMBER: 123, OP: **, NUMBER: 45, OP: +, INVALID: @ and EOF.

`**` must come first because, if `[-+*/]` came first, the input `**` would match the first `*` as an OP token and then the second `*` as another OP, instead of recognizing `**` as a single token.

EOF is returned when the end of the input `<<EOF>>` is reached, meaning there are no more characters to process.

The `.` rule catches any character not recognized by the previous rules and returns INVALID, so lexical errors in the input can be detected.

### 3. Adding new strings that the language of the context-free grammar must recognize

This regular expression represents the new strings that the new grammar must recognize:

> \s+|\/\/[^\n]*

These strings are single-line comments.

### 4. Changing a regular expression that the language of the context-free grammar already recognizes

The original regular expression that recognizes integers is:

> [0-9]+

The new regular expression that recognizes integers and decimal numbers is:

> [0-9]+(\.[0-9]+)?([eE][+-][0-9]+)?

### 5. Adding tests to the project

Tests added:

```JavaScript
describe('Single-line comments', () => {
  test('should ignore comment after expression', () => {
    expect(parse("3 + 5 // comment")).toBe(8);
  });

  test('should ignore full line comment', () => {
    expect(parse("7 // only comment")).toBe(7);
  });

  test('should ignore comment with symbols', () => {
    expect(parse("10 - 3 // + * / **")).toBe(7);
  });
});

describe('Floating point numbers', () => {
  test('should parse simple decimal numbers', () => {
    expect(parse("3.5")).toBe(3.5);
    expect(parse("0.1")).toBe(0.1);
    expect(parse("10.0")).toBe(10.0);
  });

  test('should handle decimal addition', () => {
    expect(parse("1.5 + 2.5")).toBe(4);
  });

  test('should handle decimal subtraction', () => {
    expect(parse("5.5 - 2.2")).toBeCloseTo(3.3);
  });

  test('should handle decimal multiplication', () => {
    expect(parse("2.5 * 4")).toBe(10);
  });

  test('should handle decimal division', () => {
    expect(parse("7.5 / 2.5")).toBe(3);
  });

  test('should handle mixed integer and decimal operations', () => {
    expect(parse("3 + 2.5")).toBe(5.5);
    expect(parse("10 - 0.5")).toBe(9.5);
  });

  test('should handle small decimal values', () => {
    expect(parse("0.0001 + 0.0002")).toBeCloseTo(0.0003);
  });

  test('should handle scientific notation', () => {
    expect(parse("1e+3")).toBe(1000);
    expect(parse("2e+2 + 1")).toBe(201);
  });

  test('should handle negative exponent scientific notation', () => {
    expect(parse("1e-3")).toBeCloseTo(0.001);
  });
});
```

### Conclusions
This report meets the following list of objectives:

1. Setting up the project
2. Analysis of a context-free grammar in a `.jison` file
3. Adding new strings that the language must recognize
4. Changing a regular expression that the language already recognizes
5. Adding tests to the project
