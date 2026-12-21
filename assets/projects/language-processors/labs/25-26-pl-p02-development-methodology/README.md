# Lab 2: development methodology

Language Processors, Universidad de La Laguna, 2025–2026.

The development methodology of the subject on GitHub: issues, working environments, a profile repository, a GitHub Codespace with a Dockerfile, and first steps with Flex and Bison.

## Layout

- `README.md`: the report.
- `.devcontainer/`: the Dockerfile and the configuration of the codespace.
- `src/hello.l`, `src/hello.y`: Flex and Bison examples, and `src/lex.yy.c`, `src/hello.tab.c`, the C code generated from them.
- `images/`: images of the report.
- `docs/p02-assignment.pdf`: statement, in Spanish.

## Report

### 1. Working with issues on GitHub

Several _issues_ were created during the assignment to organize part of the tasks.

![image](images/image-1-issues.png)

### 2. Working environments on GitHub

GitHub offers several environments with built-in editors for working directly from the browser and using a shell. Among them:

* GitHub Codespaces: in my opinion, useful for developing any project.
* GitHub editor: in my opinion, useful for small changes.
* GitHub.dev: in my opinion, useful for more elaborate small changes.

Overall, I developed this assignment with GitHub Codespaces.

### 3. Setting up a GitHub profile repository

This repository works as a presentation for any user who visits a personal profile.

![image](images/image-2-profile.png)

### 4. Setting up a Dockerfile for a GitHub codespace

This repository has a [Dockerfile](./.devcontainer/Dockerfile) with the dependencies to install in the GitHub Codespace in use.

A **Dockerfile** is a configuration file that defines, step by step, how to build a **container image**.
> An **image** holds everything needed (operating system, libraries, tools, and so on) to create a container.
> A **container** is a running instance of that image. Unlike a virtual machine, a container does not virtualize the whole hardware; it shares the kernel of the host system, which makes it lighter and faster.

To check that the Dockerfile is set up correctly:
```shell 
gcc --version; g++ --version; flex --version; bison --version

gcc 11.4.0
g++ 11.4.0
flex 2.6.4
bison 3.8.2
```

### 5. Studying Flex and hello.l

The repository came with a `src/hello.l` file, from which C code was generated that implements a lexical analyzer from regular expressions.

### 6. Studying Bison and hello.y

The repository came with a `src/hello.y` file, from which C code was generated that implements an LR parser from a context-free grammar.

### 7. Local setup

To bring the GitHub working environment to your local machine, use this VS Code extension: [GitHub Codespaces](https://marketplace.visualstudio.com/items?itemName=GitHub.codespaces)

![image](images/image-3-codespace-local.png)

### 8. Conclusions
This report meets the following list of objectives:

1. Working with issues on GitHub
2. Working environments on GitHub
3. Setting up a GitHub profile repository
4. Setting up a Dockerfile for a GitHub codespace
5. Studying Flex and hello.l
6. Studying Bison and hello.y
7. Local setup
8. Writing up the tasks done in lab assignment 02
