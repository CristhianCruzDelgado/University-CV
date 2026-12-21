# Lab 1: report writing

Language Processors, Universidad de La Laguna, 2025–2026.

A report written in GitHub Flavored Markdown on programming languages and language processors: compilers, interpreters, hybrid compilers and transpilers.

## Layout

- `README.md`: this report.
- `images/`: images of the report.
- `docs/p01-assignment.pdf`: statement, in Spanish.

## Report

### 2.1. What is a programming language?

A programming language can be described as the set of characters and rules that lets an algorithm be expressed as a program.

If you want an introduction to programming languages through their history and evolution, watch this video.

[![image](images/image-1-history-and-evolution.png)](https://www.youtube.com/watch?v=TrzZ7YQyXbs)

To improve the previous definition, here is a more precise one that makes it easy to tell which features a programming language must have to be considered one.

> * It does not require the user to know machine code.
> * It must have a significant degree of machine independence.
> * When a source program is translated into machine language, more than one machine instruction is usually generated for each executable unit.
> * A programming language uses a notation closer to the specific problem being solved than machine code does.

_Jean E. Sammet and David Hemmendinger. 2003. Programming languages. Encyclopedia of Computer Science. John Wiley and Sons Ltd., GBR, 1470–1475._

Finally, this image shows a variety of programming languages and related tools:

![image](images/image-2-programming-languages.png)

### 2.2. What is a language processor?

> A language processor is a tool that can analyze, transform and, in some cases, generate source code. Its main goal is to provide a layer of abstraction for modifying code, usually to make it compatible with different environments or to add features. These transformations are possible thanks to a process in which the original source code is analyzed and converted into an intermediate representation, which can then be manipulated before new output code is generated.

_Adrienne Bloss. 2003. Language processors. Encyclopedia of Computer Science. John Wiley and Sons Ltd., GBR, 955–958._

To be more precise about the tasks a language processor carries out, these are the tools that make up a language processor.

> 1. Parser generators that automatically produce syntax analyzers from a grammatical description of a programming language.
> 2. Scanner generators that produce lexical analyzers from a regular-expression description of the tokens of a language.
> 3. Syntax-directed translation engines that produce collections of routines for walking a parse tree and generating intermediate code.
> 4. Code-generator generators that produce a code generator from a collection of rules for translating each operation of the intermediate language into the machine language for a target machine.
> 5. Data-flow analysis engines that facilitate the gathering of information about how values are transmitted from one part of a program to each other part. Data-flow analysis is a key part of code optimization.
> 6. Compiler-construction toolkits that provide an integrated set of routines for constructing various phases of a compiler.

_Alfred V. Aho, Monica S. Lam, Ravi Sethi, and Jeffrey D. Ullman. 2007. Compilers: Principles, Techniques, and Tools. Addison-Wesley, USA, 36–40._

### 2.3. What is the difference between a compiler and an interpreter?

They are different ways of translating and running a program. Compilation translates source code into machine code and produces an executable file. Interpretation, instead, takes the source code and translates it line by line at run time.

Other aspects that tell a compiler and an interpreter apart:

| Compiler | Interpreter |
|-----------|------------|
| Compiled code runs faster than interpreted code; compilation optimizes the code and prevents run-time errors, although the compilation process itself can be slow. | Performance depends on translating instruction by instruction; it depends less on the operating system and hardware, and errors are found line by line, which makes debugging easier. |
| The output can depend on the architecture, so the executable is not always portable. | It tends to be more portable and architecture-independent, since it runs directly on the source code. |
| The source code is not needed to run the program; the executable can be kept secret. | The source code is needed to run it, which allows direct inspection and modification. |
| Syntax and semantic errors are found before execution, which makes the program safer. | Errors are found during execution, which points to the exact line that causes them and makes debugging easier. |
| It is less flexible in how the executable uses memory, but it allows optimizations that speed up execution. | It is more flexible in its use of memory, adapting dynamically during execution. |

### 2.4. What is a hybrid compiler?

A hybrid compiler translates source code into intermediate code, which a virtual machine then interprets.

The statement `int c = a + b`, taken from a Java program, produces this set of bytecode instructions after the first compilation phase:

```Java
iload_1     // load local variable a
iload_2     // load local variable b
iadd        // add the two values
istore_3    // store the result in c
```

### 2.5. What does a transpiler do?

It is the programming tool that translates source code written in one high-level programming language into a different high-level programming language.

This is an example of a transpiler between two high-level programming languages, for $f(a, b) = a+b$.

This is the code in [TypeScript](https://medium.com/%40amirakhaled2027/step-by-step-guide-on-how-to-get-started-with-typescript-266124e8afbe)
```TypeScript
function add(a: number, b: number): number {
  return a + b;
}
```

This is the code transpiled to [JavaScript](https://developer.mozilla.org/en-US/docs/Web/JavaScript)
```JavaScript
function add(a, b) {
  return a + b;
}
```

### Conclusion
This report meets the following list of objectives:

1. GFM (GitHub Flavored Markdown) is used.
2. These questions are answered:
    1. What is a programming language?
    2. What is a language processor?
    3. What is the difference between a compiler and an interpreter?
    4. What is a hybrid compiler?
    5. What does a transpiler do?
3. 2/1 images are included.
4. 2/2 links are included.
5. 1/1 images that are a link are included.
6. 2/1 numbered lists and 1/1 unordered lists (bullets) are included.
7. 3/1 literal quotations (blockquote) are included.
8. 1/1 inline code fragments are included.
9. 3/1 multi-line code blocks are included, with syntax highlighting.
10. 1/1 tables are included.
11. 1/1 inline mathematical formulas written in LaTeX are included.
12. 0/1 diagrams using Mermaid are included.
