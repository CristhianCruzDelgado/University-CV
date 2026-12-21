# Lab 3: development environment

Language Processors, Universidad de La Laguna, 2025–2026.

The development environment of the subject: a virtual machine of the IaaS service of the Universidad de La Laguna with Git, nvm and Node.js, and a first JavaScript project with the Jison parser generator.

## Layout

- `README.md`: the report.
- `hello-jison/`: the Jison project, with its tests.
- `images/`: images of the report.
- `docs/p03-assignment.pdf`: statement, in Spanish.

## Build

Requires Node.js. From `hello-jison/`:

```shell
npm install
```

## Run

From `hello-jison/`:

```shell
npm test
```

## Report

### 1. Setting up a machine of the PL2526 group of the IaaS service of the Universidad de La Laguna

The assignment was developed on the virtual machine **PL2526-30**.

![image](images/image-1-virtual-machine.png)

The recommended way to work is from your local machine, connecting remotely to the virtual machine through a development environment such as VS Code.

Setting up the virtual machine included authenticating the GitHub account. The output of `ssh -T git@github.com` should be:

> Hi CristhianCruzDelgado! You've successfully authenticated, but GitHub does not provide shell access.

### 2. Installing and configuring git

Git is a distributed version control system for managing the changes of a project. [GitHub](https://github.com) is a platform that hosts Git repositories in the cloud and makes collaboration easier.

The git configuration should look like this (`cat ~/.gitconfig`):

[user]
* name = Cristhian Cruz Delgado
* email = alu0101648293@ull.edu.es

[init]
* defaultBranch = main

### 3. Installing and configuring nvm

The installed version manager is **Node Version Manager (v0.40.4)**.

These are all the versions it holds:

```
v24.13.0
->     v24.13.1
default -> lts/* (-> v24.13.1 *)
iojs -> N/A (default)
node -> stable (-> v24.13.1 *) (default)
stable -> 24.13 (-> v24.13.1 *) (default)
unstable -> N/A (default)
lts/* -> lts/krypton (-> v24.13.1 *)
lts/argon -> v4.9.1 (-> N/A)
lts/boron -> v6.17.1 (-> N/A)
lts/carbon -> v8.17.0 (-> N/A)
lts/dubnium -> v10.24.1 (-> N/A)
lts/erbium -> v12.22.12 (-> N/A)
lts/fermium -> v14.21.3 (-> N/A)
lts/gallium -> v16.20.2 (-> N/A)
lts/hydrogen -> v18.20.8 (-> N/A)
lts/iron -> v20.20.0 (-> N/A)
lts/jod -> v22.22.0 (-> N/A)
lts/krypton -> v24.13.1 *
```

### 4. Installing and configuring Node.js

The installed Node.js runtime version is:

> v24.13.1

### 5. Creating a JavaScript project with the Jison parser generator

```
.
├── hello-jison
|   ├── dist
|   │   └── parser.js
|   ├── node_modules/
|   ├── package.json
|   ├── package-lock.json
|   ├── src
|   │   ├── hello.jison
|   │   └── index.js
|   └── test
|       └── false.test.js
└── README.md
```

- **dist/parser.js**: parser generated automatically by Jison from the grammar.
- **src/**: source code of the project (`hello.jison` defines the language and `index.js` runs the parser).
- **node_modules/**: the Node.js environment.
- **package.json**: configuration.
- **package-lock.json**: dependencies.
- **test/false.test.js**: automated tests (they currently fail).
- **README.md**: project documentation.

103 directories, 548 files

### Conclusions
This report meets the following list of objectives:

1. Setting up the virtual machine of the subject
2. Installing and configuring git
3. Installing and configuring nvm
4. Installing and configuring Node.js
5. Creating a JavaScript project with the Jison parser generator
