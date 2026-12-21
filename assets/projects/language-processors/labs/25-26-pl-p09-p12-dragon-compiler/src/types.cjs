// types.cjs

/**
 * TYPE SYSTEM DESIGN
 * 
 * This module defines the Dragon type system with a key design principle:
 * Type EQUALITY vs. ASSIGNABILITY (see type-promotions.cjs for the complement)
 * 
 * - sameType(a, b): Strict equality - base types must match EXACTLY
 *   Used for type annotations, symbol table lookups, etc.
 * 
 * - canAssign() [in type-promotions.cjs]: Loose compatibility - allows int→float
 *   Used for assignments, comparisons, etc.
 * 
 */

// Type constants: immutable by design to prevent accidental corruption.
// These are sentinels used throughout the type checking system.
// Dimensions refers to the data structure dimension, scalar, vector, matrix , ...
const INT = Object.freeze({ baseType: 'int', dimensions: Object.freeze([]) });
const FLOAT = Object.freeze({ baseType: 'float', dimensions: Object.freeze([]) });
const BOOL = Object.freeze({ baseType: 'bool', dimensions: Object.freeze([]) });
const CHAR = Object.freeze({ baseType: 'char', dimensions: Object.freeze([]) });
const ERROR_TYPE = Object.freeze({ baseType: 'ERROR_TYPE', dimensions: Object.freeze([]) });
const EMPTY = Object.freeze({ baseType: 'empty', dimensions: Object.freeze([]) });
function makeArrayType(baseType, dimensions) { 
    return Object.freeze({ baseType, dimensions: Object.freeze(Array.isArray(dimensions) ? [...dimensions] : [dimensions]) });
}

/**
 * Checks if a type is numeric (int or float, regardless of dimensions).
 * @param {Object} type 
 * @returns {boolean}
 */
function isNumeric(type) {
    return type.baseType === 'int' || type.baseType === 'float';
}

/**
 * Checks it a type is index (integer scalar)
 * @param {Object} type 
 * @returns {boolean}
 */
function isIndex(type) {
    return type.baseType === 'int' && isScalar(type);
}

/**
 * Checks if its scalar
 * @param {Object} type 
 * @returns {boolean}
 */
function isScalar(type) {
    return type.dimensions.length === 0;
}

/**
 * Checks if a type is a scalar numeric (int or float with no dimensions).
 * @param {Object} type 
 * @returns {boolean}
 */
function isScalarNumeric(type) {
    return isNumeric(type) && isScalar(type);
}

/**
 * Checks if a type is a scalar boolean (no dimensions).
 * @param {Object} type 
 * @returns {boolean}
 */
function isScalarBoolean(type) {
    return type.baseType === 'bool' && isScalar(type);
}

/**
 * Checks if a type is a scalar boolean (no dimensions).
 * @param {Object} type 
 * @returns {boolean}
 */
function isScalarChar(type) {
    return type.baseType === 'char' && isScalar(type);
}

/**
 * Checks if a type is a scalar comparable type (int, float, or char).
 * @param {Object} type 
 * @returns {boolean}
 */
function isComparable(type) {
    return isScalarNumeric(type) || isScalarChar(type);
}

/**
 * Checks if two types are comparable.
 * @param {Object} a 
 * @param {Object} b
 * @returns {boolean}
 */
function areComparable(a, b) {
    return canAssign(a, b) || canAssign(b, a);
}

/**
 * Checks if a type is an ERROR_TYPE.
 * * @param {Object} type 
 * @returns {boolean}
 */
function isErrorType(type) {
    return type.baseType === 'ERROR_TYPE';
}

/**
 * Converts a type object to a readable string format.
 * * @param {Object} type 
 * @returns {string} The string representation of the type.
 */
function typeToString(type) {
    let result = type.baseType;
    for (const typeOfDimension of type.dimensions) {
        result += `[${typeOfDimension}]`;
    }
    return result;
}

/**
 * Compares two types for strict equality.
 * @param {Object} a 
 * @param {Object} b 
 * @returns {boolean} True if types are identical, false otherwise.
 */
function sameType(a, b) {
    if (a.baseType !== b.baseType) {
        return false;
    }

    if (a.dimensions.length !== b.dimensions.length) {
        return false;
    }

    return a.dimensions.every((aDimension, i) => aDimension === b.dimensions[i]);
}

/** 
 * Checks if a source type can be assigned to a target type.
 * @param {Object} target 
 * @param {Object} source 
 * @returns {boolean} True if assignment is valid, false otherwise.
 */
function canAssign(target, source) {
    if (target.dimensions.length !== source.dimensions.length) {
        return false;
    }

    const sameDimensions = target.dimensions.every((targetDimension, i) => targetDimension === source.dimensions[i]);
    
    if (!sameDimensions) { 
        return false;
    }

    if (target.baseType === source.baseType) {
        return true;
    }

    if (target.baseType === 'float' && source.baseType === 'int') {
        return true;
    }

    return false;
}

module.exports = {
    INT,
    FLOAT,
    BOOL,
    CHAR,
    ERROR_TYPE,
    EMPTY,
    makeArrayType,
    isNumeric,
    isIndex,
    isScalar,
    isScalarNumeric,
    isScalarBoolean,
    isScalarChar,
    isComparable,
    areComparable,
    isErrorType,
    typeToString,
    sameType,
    canAssign
};
