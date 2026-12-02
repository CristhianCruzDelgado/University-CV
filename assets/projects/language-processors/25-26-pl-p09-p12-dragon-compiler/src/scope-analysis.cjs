/** Scope Analysis Module */

/**
 * Represents a symbol in a scope.
 */
class SymbolEntry {
    constructor(name, type, inputFilename, block) {
        this.name = name;
        this.type = type;
        this.declaredAt = inputFilename;
        this.block = block; // Reference to the AST BlockStatement node where this symbol was declared
    }
}

/**
 * Represents a scope for a block.
 */
class Scope {
    constructor(block, parent = null) {
        this.block = block;       // Reference to the AST BlockStatement node that this scope corresponds to
        this.parent = parent;     // Parent scope (null for global)
        this.symbols = new Map(); // Map of variable path.node.name to SymbolEntry for variables declared in this block
    }

    /**
     * Look up a symbol in this scope or parent scopes.
     * Returns the SymbolEntry or null if not found.
     */
    lookup(name) {
        let scope = this;
        while (scope) {
            if (scope.symbols.has(name)) {
                return scope.symbols.get(name);
            }

            scope = scope.parent;
        }
        return null;
    }

    /**
     * Define a symbol in this scope only.
     * Returns true if successful, false if already exists in this scope.
     */
    define(name, entry) {
        if (this.symbols.has(name)) {
            return false;
        }

        this.symbols.set(name, entry);
        return true;
    }

    /**
     * Get all symbols defined in this scope (not parents).
     */
    getLocalSymbols() {
        return Array.from(this.symbols.values());
    }
}

/**
 * Scope analysis visitor,
 * traverse the ast and 
 * realizes the scope analisis.
 */
class ScopeAnalyzer {
    constructor() {
        this.globalScope = null;  // Program scope
        this.currentScope = null; // Current scope
        this.loopStack = [];      // Stack of currently active loop nodes
        this.errors = [];
    }

    /**
     * Analyze the ast.
     */
    analyze(ast) {
        const self = this;
        const t = require('@babel/types');
        const root = ast.type === 'File' ? ast : t.file(ast, [], []);
        const traverse = require('@babel/traverse').default;
        traverse(root, {
            noScope: true,

            Program: {
                enter(path) {
                    const scope = new Scope(path.node, null);
                    path.node._scope = scope;
                    self.globalScope = scope;
                    self.currentScope = scope;
                },
                exit() {
                    self.currentScope = null;
                }
            },

            BlockStatement: {
                enter(path) {
                    const scope = new Scope(path.node, self.currentScope);
                    path.node._scope = scope;
                    self.currentScope = scope;
                },
                exit() {
                    self.currentScope = self.currentScope.parent;
                }
            },

            VariableDeclaration(path) {
                for (const decl of path.node.declarations) {                    
                    const info = decl._typeInfo || { baseType: 'unknown', dimensions: [] };

                    const type = {
                        baseType: info.baseType,
                        dimensions: info.dimensions
                    };

                    const entry = new SymbolEntry(decl.id.name, type, decl.loc.start, self.currentScope.block);
                    const ok = self.currentScope.define(decl.id.name, entry);

                    if (!ok) {
                        const idName = decl.id.name.startsWith('$') ? decl.id.name.slice(1) : decl.id.name;
                        self.errors.push({
                            type: 'RedeclarationError',
                            message: `Variable '${idName}' is already declared in this scope`,
                            loc: decl.id.loc.start,
                            name: idName
                        });
                    }

                    decl.id._scope = self.currentScope;
                    decl.id._symbolEntry = entry;
                }
            },

            WhileStatement: {
                enter(path) {
                    self.loopStack.push(path.node);
                },
                exit() {
                    self.loopStack.pop();
                }
            },

            DoWhileStatement: {
                enter(path) {
                    self.loopStack.push(path.node);
                },
                exit() {
                    self.loopStack.pop();
                }
            },

            BreakStatement(path) {
                if (self.loopStack.length === 0) {
                    self.errors.push({
                        type: 'BreakError',
                        message: 'Break statement must be inside a loop',
                        loc: path.node.loc.start
                    });
                } else {
                    path.node._loopNode = self.loopStack[self.loopStack.length - 1];
                }
            },

            Identifier(path) {
                if (!path.node.name.startsWith('$')) {
                    return
                } 

                if (path.parent.type === 'VariableDeclarator' && path.key === 'id') {
                    return;
                }

                const entry = self.currentScope.lookup(path.node.name);

                if (!entry) {
                    const idName = path.node.name.slice(1);
                    self.errors.push({
                        type: 'ScopeError',
                        message: `Variable '${idName}' is not declared`,
                        loc: path.node.loc.start,
                        name: idName
                    });
                } else {
                    path.node._scope = self.currentScope;
                    path.node._symbolEntry = entry;
                }
            }
        });
    }
}

/**
 * Realizes the scope analisis of the ast.
 * @param {*} ast 
 * @returns The ast with decorated attributes.
 */
function scopeAnalyze(ast) {
    const analyzer = new ScopeAnalyzer();
    analyzer.analyze(ast);
    ast._scopeErrors = analyzer.errors;
    return ast;
}

module.exports = {
    scopeAnalyze
};
