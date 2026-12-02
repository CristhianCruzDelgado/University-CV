// type-check.cjs

const { 
    INT, FLOAT, BOOL, CHAR, ERROR_TYPE, makeArrayType,
    isIndex, isScalar, isScalarNumeric, isScalarBoolean, isScalarChar, isComparable, areComparable, 
    isErrorType, typeToString, sameType, canAssign,
    EMPTY, 
} = require('./types.cjs');
const { resultType, promoteAdditive, promoteComparable } = require('./type-promotions.cjs');

/**
 * Helper funcion to check if its an error
 * @param {*} type 
 * @returns 
 */
function alreadyError(type) {
    return !type || isErrorType(type);
}

/**
 * Returns the scalar constant (frozen) matching a given type,
 * or creates a frozen array type for non-empty dimension lists.
 * @param {*} type 
 * @param {*} dimensions 
 * @returns 
 */
function makeResultType(type, dimensions) {
    if (!dimensions || dimensions.length === 0) {
        switch (type.baseType) {
            case 'int':   return INT;
            case 'float': return FLOAT;
            case 'bool':  return BOOL;
            case 'char':  return CHAR;
            default:      return makeArrayType(type.baseType, []);
        }
    }
    return makeArrayType(type.baseType, dimensions);
}

/**
 * Type analysis visitor.
 */
class TypeChecker {
    constructor(ast) {
        this.ast = ast;
        this.errors = [];
    }

    error(node, msg) {
        const { createError } = require('./error-builder.cjs');
        const error = createError(msg, node.loc, 'Type');
        this.errors.push(error);
    }

    assignmentType(path) {
        const node = path.node;
        const leftType = node.left._type;
        const rightType = node.right._type;

        if (alreadyError(leftType) || alreadyError(rightType)) {
            node._type = ERROR_TYPE;
        } else {
            if (!canAssign(leftType, rightType)) {
                this.error(node, 'Type mismatch in assignment');
                node._type = ERROR_TYPE;
            } else {
                node._type = leftType;            
            }
        }
    }

    statementType(path) {
        const node = path.node;
        const testType = node.test?._type;

        if (testType && !alreadyError(testType)) {
            if (!isScalarBoolean(testType)) {
                this.error(node.test, 'Condition must be boolean'); 
                node._type = ERROR_TYPE;
            } else {
                this._type = EMPTY;
            }
        }
    }

    memberExpressionType(path) {
        const node = path.node;
        const objType = node.object._type;
        const propType = node.property._type;

        if (alreadyError(objType) || alreadyError(propType)) {
            node._type = ERROR_TYPE;
        } else {
            if (!isIndex(propType)) {
                this.error(node.property, 'Array index must be integer scalar');
                node._type = ERROR_TYPE;
            } else if (isScalar(objType)) {
                this.error(node.object, 'Cannot index a non-array type');
                node._type = ERROR_TYPE;
            } else {
                const remainingDims = objType.dimensions.slice(1);
                node._type = makeResultType(objType, remainingDims);
            }
        }
    }

    identifierType(path) {
        const node = path.node;

        if (node._symbolEntry) {
            node._type = node._symbolEntry.type;
        } else {
            node._type = ERROR_TYPE; 
        }
    }

    binaryType(path) {
        const node = path.node;
        const leftType  = node.left._type;
        const rightType = node.right._type;

        if (alreadyError(leftType) || alreadyError(rightType)) {
            node._type = ERROR_TYPE;
        } else {
            const { binaryRules } = require('./type-rules.cjs');
            const rule = binaryRules[node.operator];

            switch (rule.kind) {
                case 'additive': {
                    const isConcatenation = (isScalarChar(leftType) && isScalar(rightType)) || 
                                            (isScalar(leftType) && isScalarChar(rightType));
                    const bothNumeric = isScalarNumeric(leftType) && isScalarNumeric(rightType);

                    if (isConcatenation) {
                        node._type = CHAR;
                    } else if (bothNumeric) {
                        node._type = promoteAdditive(leftType, rightType);
                    } else {
                        this.error(node, `Arithmetic operator requires numeric or char scalars, got ${typeToString(leftType)} and ${typeToString(rightType)}`);
                        node._type = ERROR_TYPE;
                    }

                    break;
                }
                case 'numeric': {

                    if (!isScalarNumeric(leftType) || !isScalarNumeric(rightType)) {
                        this.error(node, `Arithmetic operators require numeric scalars, got ${typeToString(leftType)} and ${typeToString(rightType)}`);                            
                        node._type = ERROR_TYPE;
                    } else {
                        node._type = resultType(leftType, rightType);
                    }

                    break;
                }
                case 'comparable': {
                    const leftIsArray = !isScalar(leftType);
                    const rightIsArray = !isScalar(rightType);

                    if (leftIsArray || rightIsArray) {
                        this.error(node, `Cannot compare '${typeToString(leftType)}' with '${typeToString(rightType)}'`);
                        node._type = ERROR_TYPE;
                    } else {
                        const promoted = promoteComparable(leftType, rightType);
                        if (!promoted) {
                            this.error(node, `Cannot mix incompatible types: '${typeToString(leftType)}' and '${typeToString(rightType)}'`);
                            node._type = ERROR_TYPE;
                        } else {
                            node._type = BOOL;
                        }
                    }

                    break;
                }
                case 'equality': {
                    const leftIsArray = !isScalar(leftType);
                    const rightIsArray = !isScalar(rightType);

                    if (leftIsArray !== rightIsArray) {
                        this.error(node, 'Cannot compare array with non-array');
                        node._type = ERROR_TYPE;
                    } else if (leftIsArray && rightIsArray) {
                        if (!sameType(leftType, rightType)) {
                            this.error(node, 'Array types must match');
                            node._type = ERROR_TYPE;
                        } else {
                            node._type = BOOL;
                        }
                    } else if (!areComparable(leftType, rightType)) {
                        this.error(node, `Cannot compare '${typeToString(leftType)}' with '${typeToString(rightType)}'`);
                        node._type = ERROR_TYPE;
                    } else {
                        node._type = BOOL;
                    }

                    break;
                }
                case 'boolean': {

                    if (!isScalarBoolean(leftType) || !isScalarBoolean(rightType)) {
                        this.error(node, 'Boolean operators require scalar boolean operands');
                        node._type = ERROR_TYPE;
                    } else {
                        node._type = BOOL;
                    }

                    break;
                }
                default: {
                    node._type = ERROR_TYPE;
                    break;
                }
            }
        }
    }

    unaryType(path) {
        const node = path.node;
        const operandType = node.argument._type;

        if (alreadyError(operandType)) {
            node._type = ERROR_TYPE;
        } else {
            if (node.operator === '!') {
                if (!isScalarBoolean(operandType)) {
                    this.error(node, 'Logical NOT requires a scalar boolean operand');
                    node._type = ERROR_TYPE;
                } else {
                    node._type = BOOL;
                }
            } else if (node.operator === '-' || node.operator === '+') {
                if (!isScalarNumeric(operandType)) {
                    this.error(node, `Unary '${node.operator}' requires a scalar numeric operand`);
                    node._type = ERROR_TYPE;
                } else {
                    node._type = operandType;
                }
            } else {
                this.error(node, `Unknown unary operator '${node.operator}'`);
                node._type = ERROR_TYPE;
            }
        }
    }

    numericLiteralType(path) {
        path.node._type = Number.isInteger(path.node.value) ? INT : FLOAT;
    }

    booleanLiteralType(path) {
        path.node._type = BOOL;
    }

    stringLiteralType(path) {
        path.node._type = CHAR;
    }
}

/**
 * Realizes the type analysis of the AST.
 * @param {*} ast The ast as decorated by scope analysis. It should have symbol entries for all identifiers.
 * @returns The ast decorated with type information and any type errors found during checking.
 */
function typeCheck(ast) {
    const checker = new TypeChecker(ast);
    const t = require('@babel/types');
    const root = ast.type === 'File' ? ast : t.file(ast, [], []);
    const traverse = require('@babel/traverse').default;
    traverse(root, {
        noScope: true,

        AssignmentExpression: {
            exit(path) {
                checker.assignmentType(path);
            }
        },
        IfStatement: {
            exit(path) {
                checker.statementType(path);
            }
        },
        WhileStatement: {
            exit(path) {
                checker.statementType(path);
            }
        },
        DoWhileStatement: {
            exit(path) {
                checker.statementType(path);
            }
        },
        MemberExpression: {
            exit(path) {
                checker.memberExpressionType(path);
            }
        },
        Identifier: {
            exit(path) {
                checker.identifierType(path);
            }
        },
        LogicalExpression: {
            exit(path) {
                checker.binaryType(path);
            }
        },
        BinaryExpression: {
            exit(path) {
                checker.binaryType(path);
            }
        },
        UnaryExpression: {
            exit(path) {
                checker.unaryType(path);
            }
        },
        NumericLiteral: {
            exit(path) {
                checker.numericLiteralType(path);
            }
        },
        BooleanLiteral: {
            exit(path) {
                checker.booleanLiteralType(path);
            }
        },
        StringLiteral: {
            exit(path) {
                checker.stringLiteralType(path);
            }
        }
    });

    ast._typeErrors = checker.errors;
    return ast;
}

module.exports = {
    typeCheck,
    TypeChecker
};
