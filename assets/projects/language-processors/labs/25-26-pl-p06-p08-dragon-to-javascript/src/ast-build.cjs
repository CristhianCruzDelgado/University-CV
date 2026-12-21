function toLoc(jisonLoc) {
  if (!jisonLoc) return undefined;
  return {
    start: { line: jisonLoc.first_line, column: jisonLoc.first_column },
    end: { line: jisonLoc.last_line, column: jisonLoc.last_column }
  };
}

// Helper functions:

// Helper function to extract basic type and array dimensions from a type node
function extractTypeInfo(typeNode) {
  const dimensions = [];
  let currentType = typeNode;
  while (currentType && currentType.kind === 'array') {
    dimensions.push(currentType.size);
    currentType = currentType.elementType;
  }
  return { basicType: currentType, dimensions };
}

// Helper function to generate default value expression based on type
function getDefaultValue(basicTypeNode) {
  switch (basicTypeNode.type) {
    case 'bool':  return buildBooleanLiteral(false, null);
    case 'int':   return buildNumericLiteral(0, null);
    case 'float': return buildNumericLiteral(0.0, null);
    case 'char':  return buildStringLiteral('', null);
    default:      throw new Error(`Unknown basic type: ${basicTypeNode.type}`);
  }
}

// Helper function to generate array initialization (ES5-compatible)
function generateArrayInit(dimensions, basicTypeNode) {
  if (dimensions.length === 0) return getDefaultValue(basicTypeNode);
  return {
    "type": "CallExpression",
    "callee": buildMemberExpression("Array", "from", null),
    "arguments": [
      {
        "type": "ObjectExpression",
        "properties": [
          {
            "type": "ObjectProperty",
            "method": false,
            "key": buildSystemIdentifier("length", null),
            "computed": false,
            "shorthand": false,
            "value": buildNumericLiteral(dimensions[0], null)
          }
        ]
      },
      {
        "type": "ArrowFunctionExpression",
        "id": null,
        "params": [],
        "body": generateArrayInit(dimensions.slice(1), basicTypeNode),
        "async": false,
        "expression": true,
        "generator": false,
        "returnType": null,
        "typeParameters": null
      }
    ],
    "optional": false,
    "typeParameters": null
  };
}

// End of helper functions

function buildProgram(body, loc) {
  return {
    "type": "Program",
    "body": Array.isArray(body) ? body : [body],
    "directives": [],
    "sourceType": "module",
    "interpreter": null,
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

function buildDecl(typeNode, name, loc) {
  return {
    "type": "VariableDeclaration",
    "kind": "let",
    "declarations": [
      buildType(typeNode, buildIdentifier(name, loc), loc)
    ],
    "declare": false,
    "loc": toLoc(loc)
  }
}

function buildType(typeNode, identifier, loc) {
  const { basicType, dimensions } = extractTypeInfo(typeNode);
  return {
    "type": "VariableDeclarator",
    "id": identifier,
    "init": generateArrayInit(dimensions, basicType),
    "loc": toLoc(loc)
  }
}

function buildArrayType(elementType, size, loc) {
  return {
    "type": "ArrayExpression",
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

// Builder of sentences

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
      "arguments": [expression],
      "optional": false,
      "typeParameters": null
    },
    "loc": toLoc(loc)
  }
}

// End of builders of sentences

function buildMemberExpression(object, property, loc, computed = false) {
  return {
    "type": "MemberExpression",
    "object": computed ? object : buildSystemIdentifier(object, loc),
    "computed": computed,
    "property": computed ? property : buildSystemIdentifier(property, loc),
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

function buildBooleanLiteral(value, loc) {
  return {
    "type": "BooleanLiteral",
    "value": value,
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

function buildStringLiteral(rawString, loc) {
  return {
    "type": "StringLiteral",
    "value": rawString.slice(1, -1),
    "raw": rawString,
    "loc": toLoc(loc)
  }
}

function buildIdentifier(name, loc) {
  return {
    "type": "Identifier",
    "name": "$" + name,
    "typeAnnotation": null,
    "optional": false,
    "loc": toLoc(loc)
  }
}

function buildSystemIdentifier(name, loc) {
  return {
    "type": "Identifier",
    "name": name,
    "typeAnnotation": null,
    "optional": false,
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
    buildType,
    buildUnary,
    buildWhileStatement,
    toLoc,
    extractTypeInfo,
    generateArrayInit,
    getDefaultValue
};