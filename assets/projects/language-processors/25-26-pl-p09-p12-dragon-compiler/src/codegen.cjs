/**
 * Generetes the JavaScript code using babel.
 * @param {*} ast 
 * @param {*} inputFilename 
 * @param {*} drgCode 
 * @returns The JavaScript code and the source maps.
 */
function generateJSBabel(ast, inputFilename, drgCode) {
    const generate = require("@babel/generator").default;
    return generate(
        ast,
        {
            sourceMaps: true,
            sourceFileName: inputFilename,
            compact: false
        },
        drgCode
    );
}

/**
 * Generates the JavaScript code manueally.
 * @param {*} ast 
 * @param {*} inputFilename 
 * @param {*} drgCode 
 * @returns The JavaScript code and the source maps.
 */
function generateJSManually(ast, inputFilename, drgCode) {
    const { Emitter } = require('../src/emitter.cjs');
    const emitter = new Emitter();
    let needsSupportLib = false;

    // @babel/traverse expects a File node as root. The Dragon parser returns a bare Program node, so we wrap it.
    const t = require('@babel/types');
    const root = ast.type === 'File' ? ast : t.file(ast, [], []);
    const traverse = require('@babel/traverse').default;
    traverse(root, {
        noScope: true,

        NumericLiteral(path) {
            emitter.setCode(path.node, String(path.node.value));
        },

        BooleanLiteral(path) {
            emitter.setCode(path.node, String(path.node.value));
        },

        StringLiteral(path) {
            emitter.setCode(path.node, JSON.stringify(path.node.value));
        },

        Identifier(path) {
            const name = path.node.name;
            emitter.setCode(path.node, name);

            emitter.names.add(name);
            const mapping = emitter.createMapping(path.node, 1);
            if (mapping) {
                mapping.name = name;
            }
            emitter.setMappings(path.node, mapping ? [mapping] : []);
        },

        Program: { 
            exit(path) {
                const body = path.node.body.map(stmt => emitter.getCode(stmt)).join('\n') || '';
                emitter.setCode(path.node, `${body}`);

                const mapping = [];
                let cursor = 1;
                path.node.body.forEach((stmt, index) => {
                    const ownMap = emitter.createMapping(stmt, cursor);
                    if (ownMap) {
                        mapping.push(ownMap);
                    }
                    const stmtMapping = emitter.getMappings(stmt) || [];
                    if (stmtMapping.length > 0) {
                        mapping.push(...emitter.shiftMappings(stmtMapping, cursor - 1));
                    }
                    cursor += emitter.countLines(emitter.getCode(stmt));
                    if (index < path.node.body.length - 1) {
                        ++cursor;
                    }
                });
                emitter.setMappings(path.node, mapping);
            }
        },

        BlockStatement: { 
            exit(path) {
                const body = path.node.body.map(stmt => emitter.getCode(stmt)).join('\n') || '';
                emitter.setCode(path.node, `{\n${body}\n}`);

                const mapping = [];
                let cursor = 2;
                path.node.body.forEach((stmt, index) => {
                    const ownMap = emitter.createMapping(stmt, cursor);
                    if (ownMap) {
                        mapping.push(ownMap);
                    }
                    const stmtMapping = emitter.getMappings(stmt) || [];
                    if (stmtMapping.length > 0) {
                        mapping.push(...emitter.shiftMappings(stmtMapping, cursor - 1));
                    }
                    cursor += emitter.countLines(emitter.getCode(stmt));
                    if (index < path.node.body.length - 1) {
                        ++cursor;
                    }
                });
                emitter.setMappings(path.node, mapping);
            }
        },

        CallExpression: { 
            exit(path) {
                const callee = emitter.getCode(path.node.callee) || '';
                const args = path.node.arguments.map(arg => emitter.getCode(arg) || '').join(', ');
                emitter.setCode(path.node, `${callee}(${args})`);

                const mapping = emitter.createMapping(path.node, 1);
                const calleeMappping = emitter.getMappings(path.node.callee) || [];
                const argMapping = path.node.arguments.flatMap(arg => emitter.getMappings(arg) || []);
                emitter.setMappings(path.node, mapping ? [mapping, ...calleeMappping, ...argMapping] : [...calleeMappping, ...argMapping]);
            }
        },

        ObjectExpression: {
            exit(path) {
                const properties = path.node.properties.map(prop => emitter.getCode(prop)).join(', ');
                emitter.setCode(path.node, `{ ${properties} }`);

                const mapping = path.node.properties.flatMap(prop => emitter.getMappings(prop) || []);
                emitter.setMappings(path.node, mapping);
            }
        },

        ObjectProperty: {
            exit(path) {
                const key = emitter.getCode(path.node.key);
                const value = emitter.getCode(path.node.value);
                emitter.setCode(path.node, `${key}: ${value}`);

                const keyMapping = emitter.getMappings(path.node.key) || [];
                const valueMapping = emitter.getMappings(path.node.value) || [];
                emitter.setMappings(path.node, [...keyMapping, ...valueMapping]);
            }
        },

        ArrowFunctionExpression: {
            exit(path) {
                const params = path.node.params.map(p => emitter.getCode(p)).join(', ');
                const body = emitter.getCode(path.node.body);
                emitter.setCode(path.node, `(${params}) => ${body}`);

                const mapping = emitter.createMapping(path.node, 1);
                const paramMapping = path.node.params.flatMap(p => emitter.getMappings(p) || []);
                const bodyMapping = emitter.getMappings(path.node.body) || [];
                emitter.setMappings(path.node, mapping ? [mapping, ...paramMapping, ...bodyMapping] : [...paramMapping, ...bodyMapping]);
            }
        },

        VariableDeclaration: { 
            exit(path) {
                const kind = path.node.kind;
                const declarations = path.node.declarations.map(decl => emitter.getCode(decl) || '').join(', ');
                emitter.setCode(path.node, `${kind} ${declarations};`);

                const mapping = emitter.createMapping(path.node, 1);
                const declarationsMapping = path.node.declarations.flatMap(decl => emitter.getMappings(decl) || []);
                emitter.setMappings(path.node, mapping ? [mapping, ... declarationsMapping] : declarationsMapping);
            }
        },

        VariableDeclarator: { 
            exit(path) {
                const node = path.node;
                const id = emitter.getCode(node.id) || '';
                let init;
                if (node.init) {
                    init = emitter.getCode(node.init);
                } else if (node.id && node.id._type && node.id._type.baseType === 'char') {
                    init = '""';
                } else {
                    init = 'undefined';
                }
                emitter.setCode(node, `${id} = ${init}`);

                const idMaps = emitter.getMappings(path.node.id) || [];
                const initMaps = path.node.init ? (emitter.getMappings(path.node.init) || []) : [];
                emitter.setMappings(path.node, [...idMaps, ...initMaps]);
            }
        },

        ExpressionStatement: { 
            exit(path) {
                const expression = emitter.getCode(path.node.expression) || '';
                emitter.setCode(path.node, `${expression};`);

                const mapping = emitter.createMapping(path.node, 1);
                const expressionMapping = emitter.getMappings(path.node.expression) || [];
                emitter.setMappings(path.node, mapping ? [mapping, ...expressionMapping] : expressionMapping);
            }
        },

        AssignmentExpression: { 
            exit(path) {
                const left = emitter.getCode(path.node.left) || '';
                const right = emitter.getCode(path.node.right) || '';
                emitter.setCode(path.node, `${left} ${path.node.operator} ${right}`);

                const leftMapping = emitter.getMappings(path.node.left) || [];
                const rightMapping = emitter.getMappings(path.node.right) || [];
                emitter.setMappings(path.node, [...leftMapping, ...rightMapping]);
            }
        },

        IfStatement: { 
            exit(path) {
                const test = emitter.getCode(path.node.test) || '';
                const consequent = emitter.getCode(path.node.consequent) || '{}';
                const alternate = path.node.alternate ? ` else ${emitter.getCode(path.node.alternate)}` : '';
                emitter.setCode(path.node, `if (${test}) ${consequent}${alternate}`);

                const mapping = [];
                const newMapping = emitter.createMapping(path.node, 1);
                if (newMapping) {
                    mapping.push(newMapping);
                }
                const testMapping = emitter.getMappings(path.node.test) || [];
                const consequentMapping = emitter.getMappings(path.node.consequent) || [];
                const alternateMapping = emitter.getMappings(path.node.alternate) || [];
                emitter.setMappings(path.node, [...mapping, ...testMapping, ...consequentMapping, ...alternateMapping]);
            }
        },

        WhileStatement: { 
            exit(path) {
                const test = emitter.getCode(path.node.test) || '';
                const body = emitter.getCode(path.node.body) || '{}';
                emitter.setCode(path.node, `while (${test}) ${body}`);
                
                const mapping = emitter.createMapping(path.node, 1);
                const testMapping = emitter.getMappings(path.node.test) || [];
                const bodyMappings = emitter.getMappings(path.node.body) || [];
                emitter.setMappings(path.node, mapping ? [mapping, ...testMapping, ...bodyMappings] : [...testMapping, ...bodyMappings]);
            }
        },

        DoWhileStatement: { 
            exit(path) {
                const test = emitter.getCode(path.node.test) || '';
                const body = emitter.getCode(path.node.body) || '{}';
                emitter.setCode(path.node, `do ${body} while (${test})`);

                const mapping = emitter.createMapping(path.node, 1);
                const testMapping = emitter.getMappings(path.node.test) || [];
                const bodyMappings = emitter.getMappings(path.node.body) || [];
                emitter.setMappings(path.node, mapping ? [mapping, ...testMapping, ...bodyMappings] : [...testMapping, ...bodyMappings]);
            }
        },

        BreakStatement: { 
            exit(path) {
                emitter.setCode(path.node, `break;`);
                const mapping = emitter.createMapping(path.node, 1);
                emitter.setMappings(path.node, mapping ? [mapping] : []);
            }
        },

        MemberExpression: { 
            exit(path) {
                const object = emitter.getCode(path.node.object) || '';
                const property = path.node.computed ?
                    `[${emitter.getCode(path.node.property) || ''}]` :
                    `.${emitter.getCode(path.node.property) || ''}`;
                emitter.setCode(path.node, `${object}${property}`);
                
                const objMapping = emitter.getMappings(path.node.object) || [];
                const propMapping = emitter.getMappings(path.node.property) || [];
                emitter.setMappings(path.node, [...objMapping, ...propMapping]);
            }
        },

        LogicalExpression:  { 
            exit(path) {
                const left = emitter.getCode(path.node.left) || '';
                const right = emitter.getCode(path.node.right) || '';
                emitter.setCode(path.node, `${left} ${path.node.operator} ${right}`);

                const leftMapping = emitter.getMappings(path.node.left) || [];
                const rightMapping = emitter.getMappings(path.node.right) || [];
                emitter.setMappings(path.node, [...leftMapping, ...rightMapping]);
            }
        },

        BinaryExpression:  { 
            exit(path) {
                const node = path.node;
                const leftType = node.left._type;
                const rightType = node.right._type;
                const areBothArrays = leftType && rightType && 
                                      leftType.dimensions && leftType.dimensions.length > 0 && 
                                      rightType.dimensions && rightType.dimensions.length > 0;

                const op = node.operator;
                if (areBothArrays && (op === '===' || op === '==' || op === '!==' || op === '!=')) {
                    needsSupportLib = true;
                    const left  = emitter.getCode(node.left)  || '';
                    const right = emitter.getCode(node.right) || '';
                    const call  = `isDeepStrictEqual(${left}, ${right})`;
                    emitter.setCode(node, (op === '===' || op === '==') ? call : `!${call}`);
                } else {
                    const left = emitter.getCode(node.left) || '';
                    const right = emitter.getCode(node.right) || '';
                    emitter.setCode(node, `${left} ${node.operator} ${right}`);
                }
                const leftMapping = emitter.getMappings(node.left) || [];
                const rightMapping = emitter.getMappings(node.right) || [];
                emitter.setMappings(node, [...leftMapping, ...rightMapping]);
            }
        },

        UnaryExpression: { 
            exit(path) {
                const argument = emitter.getCode(path.node.argument) || '';
                emitter.setCode(path.node, `${path.node.operator}${argument}`);

                const mapping = emitter.getMappings(path.node.argument) || [];
                emitter.setMappings(path.node, mapping);
            }
        }
    });

    const startNode = ast.type === 'File' ? ast.program : ast;
    let code = emitter.getCode(startNode) || '';
    const mappings = emitter.getMappings(startNode) || [];
    const names = emitter.getNames();
    const map = buildSourceMap(drgCode, mappings, names, inputFilename);

    if (needsSupportLib) {
        const importLine = `const { isDeepStrictEqual } = require('dragon2js/lib/support-lib');\n`;
        code = importLine + code;
    }

    return { code, map };
}

/**
 * Build the source map with library source-map.
 * @param {*} drgCode 
 * @param {*} mappings 
 * @param {*} names
 * @param {*} inputFilename 
 * @returns The source map object.
 */
function buildSourceMap(drgCode, mappings, names, inputFilename) {
    if (mappings.length === 0) {
        return null;
    }

    const { SourceMapGenerator } = require('source-map');
    const map = new SourceMapGenerator();

    map.setSourceContent(inputFilename, drgCode);

    mappings.forEach(m => {
        map.addMapping({
            generated: m.generated,
            original: m.original,
            source: inputFilename,
            name: m.name || undefined
        });
    });

    const sourceMap = map.toJSON();

    return {
        version: sourceMap.version,
        sources: sourceMap.sources,
        sourcesContent: sourceMap.sourcesContent,
        names: Array.from(names),
        mappings: sourceMap.mappings
    };
}

module.exports = {
    generateJSBabel,
    generateJSManually
};
