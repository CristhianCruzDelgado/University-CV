/**
 * This module es use to construct the ast tree.
 */

/** Start of helper functions */

/**
 * Formats jison location.
 * @param {*} jisonLoc 
 * @returns 
 */
function toLoc(jisonLoc) {
    if (!jisonLoc) {
        return null;
    }

    return {
        start : { line: jisonLoc.first_line, column: jisonLoc.first_column },
        end   : { line: jisonLoc.last_line,  column: jisonLoc.last_column  }
    };
}

/**
 * Extracts from variable basic type and dimensions.
 * @param {*} variableNode 
 * @returns The object with basic type and dimensions.
 */
function extractTypeInfo(variableNode) {
    const dimensions = [];
    let currentType = variableNode;
    while (currentType && currentType.kind === 'array') {
        dimensions.push(currentType.size);
        currentType = currentType.elementType;
    }

    return { 
        basicType: currentType, 
        dimensions: dimensions 
    };
}

/**
 * Helper function to generate 0 dimensional type as a bacis type
 * or array initialization (ES5-compatible).
 * @param {*} basicTypeNode 
 * @param {*} dimensions 
 * @returns The type specific type node.
 */
function buildType(basicTypeNode, dimensions) {
    if (dimensions.length === 0) {
        switch (basicTypeNode.type) {
            case 'int'   : return buildNumericLiteral(0, null);
            case 'float' : return buildNumericLiteral(0.0, null);
            case 'bool'  : return buildBooleanLiteral(false, null);
            case 'char'  : return buildStringLiteral('', null);
            default      : throw new Error(`Unknown basic type: ${basicTypeNode.type}`);
        }
    }

    return {
        "type": "CallExpression",
        "callee": buildMemberExpression("Array", "from", null, false),
        "arguments": [
            {
                "type": "ObjectExpression",
                "properties": [
                    {
                        "type": "ObjectProperty",
                        "key": buildSystemIdentifier("length", null),
                        "computed": false,
                        "value": buildNumericLiteral(dimensions[0], null)
                    }
                ]
            },
            {
                "type": "ArrowFunctionExpression",
                "id": null,
                "params": [],
                "body": buildType(basicTypeNode, dimensions.slice(1)),
                "async": false,
                "expression": true,
                "generator": false,
                "returnType": null
            }
        ]
    };
}

/** End of helper functions */

/** Start of ast builders */

function buildProgram(body, loc) {
    return {
        "type": "Program",
        "body": Array.isArray(body) ? body : [body],
        "directives": [],
        "sourceType": "module",
        "loc": toLoc(loc)
    }
}

function buildBlock(body, loc) {
    return {
        "type": "BlockStatement",
        "body": Array.isArray(body) ? body : [body],
        "directives": [],
        "loc": toLoc(loc)
    }
}

function buildDecl(variableNode, name, loc) {
    return {
        "type": "VariableDeclaration",
        "kind": "let",
        "declarations": [
            buildVariable(variableNode, buildIdentifier(name, loc), loc)
        ],
        "declare": false,
        "loc": toLoc(loc)
    }
}

function buildVariable(variableNode, identifier, loc) {
    const { basicType, dimensions } = extractTypeInfo(variableNode);
    return {
        "type": "VariableDeclarator",
        "id": identifier,
        "init": buildType(basicType, dimensions),
        "_typeInfo": { 
            baseType: basicType.type,
            dimensions: dimensions
        },
        "loc": toLoc(loc)
    }
}

function buildArrayType(elementType, size, loc) {
    return {
        "type": "ArrayType",
        "kind": "array",
        "elementType": elementType,
        "size": size,
        "loc": toLoc(loc)
    }
}

function buildBasicType(basicTypeName) {
    return {
        "type": basicTypeName,
        "kind": "basic"
    }
}

function buildAssignmentStatement(left, right, stmtLoc, exprLoc) {
    return {
        "type": "ExpressionStatement",
        "expression": {
            "type": "AssignmentExpression",
            "operator": "=",
            "left": left,
            "right": right,
            "loc": toLoc(exprLoc)
        },
        "loc": toLoc(stmtLoc)
    };
}

function buildIfStatement(test, consequent, alternate, loc) {
    return {
        "type": "IfStatement",
        "test": test,
        "consequent": consequent,
        "alternate": alternate !== undefined ? alternate : null,
        "loc": toLoc(loc)
    }
}

function buildWhileStatement(test, body, loc) {
    return {
        "type": "WhileStatement",
        "test": test,
        "body": body,
        "loc": toLoc(loc)
    }
}

function buildDoWhileStatement(body, test, loc) {
    return {
        "type": "DoWhileStatement",
        "body": body,
        "test": test,
        "loc": toLoc(loc)
    }
}

function buildBreakStatement(loc) {
    return {
        "type": "BreakStatement",
        "label": null,
        "loc": toLoc(loc)
    }
}

function buildPrintStmt(expression, loc) {
    return {
        "type": "ExpressionStatement",
        "expression": {
            "type": "CallExpression",
            "callee": buildMemberExpression("console", "log", loc),
            "arguments": [expression]
        },
        "loc": toLoc(loc)
    }
}

function buildMemberExpression(object, property, loc, computed = false) {
    return {
        "type": "MemberExpression",
        "object": computed ? object : buildSystemIdentifier(object, loc),
        "computed": computed,
        "property": computed ? property : buildSystemIdentifier(property, loc),
        "loc": toLoc(loc)
    }
}

function buildSystemIdentifier(name, loc) {
    return {
        "type": "Identifier",
        "name": name,
        "optional": false,
        "loc": toLoc(loc)
    }
}

function buildIdentifier(name, loc) {
    return {
        "type": "Identifier",
        "name": "$" + name, // Prefix user identifiers to avoid collisions with JS globals
        "optional": false,
        "loc": toLoc(loc)
    }
}

function buildLogical(operator, left, right, loc) {
    return {
        "type": "LogicalExpression",
        "left": left,
        "operator": operator,
        "right": right,
        "loc": toLoc(loc)
    }
}

function buildBinary(operator, left, right, loc) {
    return {
        "type": "BinaryExpression",
        "left": left,
        "operator": operator,
        "right": right,
        "loc": toLoc(loc)
    }
}

function buildUnary(operator, argument, loc) {
    return {
        "type": "UnaryExpression",
        "operator": operator,
        "prefix": true,
        "argument": argument,
        "loc": toLoc(loc)
    }
}

function buildNumericLiteral(value, loc) {
    return {
        "type": "NumericLiteral",
        "value": value,
        "loc": toLoc(loc)
    }
}

function buildBooleanLiteral(value, loc) {
    return {
        "type": "BooleanLiteral",
        "value": value,
        "loc": toLoc(loc)
    }
}

function buildStringLiteral(rawString, loc) {
    return {
        "type": "StringLiteral",
        "value": rawString.slice(1, -1),
        "raw": rawString,
        "loc": toLoc(loc)
    }
}

module.exports = {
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
};
