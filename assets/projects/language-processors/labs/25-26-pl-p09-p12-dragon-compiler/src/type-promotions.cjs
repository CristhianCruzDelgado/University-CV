// type-promotions.cjs

/**
 * This module implements the type promotion, result type calculation, and
 * assignment compatibility rules for the compiler. It handles operations
 * such as numeric promotions (e.g., int to float), scalar comparisons,
 * and additive operations between types.
 */

const { INT, FLOAT, BOOL, CHAR, ERROR_TYPE } = require('./types.cjs');

/**
 * promotionTable: Matrix used to determine resulting type when combining types 
 * (e.g., in binary operations like addition/subtraction).
 */
const promotionTable = {
  'int': {
    'int'  : INT,
    'float': FLOAT
  },
  'float': {
    'int'  : FLOAT,
    'float': FLOAT
  }
};

/**
 * additivePromotionTable: Matrix used to determine type promotions for additive binary operations.
 * Allows concatenating char with any type.
 */
const additivePromotionTable = {
  'int': {
    'int'  : INT,
    'float': FLOAT,
    'char' : CHAR
  },
  'float': {
    'int'  : FLOAT,  
    'float': FLOAT,
    'char' : CHAR
  },
  'bool': {
    'bool' : BOOL,
    'char' : CHAR
  },
  'char': {
    'bool' : CHAR,
    'char' : CHAR,
    'int'  : CHAR,
    'float': CHAR
  }
};

/**
 * comparablePromotionTable: Matrix used for comparison operations between different types.
 * Defines which scalar types can be compared to each other.
 */
const comparablePromotionTable = {
  'int': {
    'int'  : INT,
    'float': FLOAT
  },
  'float': {
    'int'  : FLOAT,
    'float': FLOAT
  },
  'char': {
    'char': CHAR
  }
};

/**
 * Determines the resulting type when combining two types (e.g., in a binary operation).
 * @param {Object} a 
 * @param {Object} b 
 * @returns {Object} The resulting type or ERROR_TYPE if types are incompatible or arrays.
 */
function resultType(a, b) {
    const row = promotionTable[a.baseType];
    return (row && row[b.baseType]) ?? ERROR_TYPE;
}

/**
 * Promotes types for additive operations.
 * @param {Object} left 
 * @param {Object} right 
 * @returns {Object} The promoted type, or ERROR_TYPE.
 */
function promoteAdditive(left, right) {
    const row = additivePromotionTable[left.baseType];
    return (row && row[right.baseType]) ?? ERROR_TYPE;
}

/**
 * Promotes types for comparison operations.
 * @param {Object} left 
 * @param {Object} right 
 * @returns {Object} The promoted type, or null.
 */
function promoteComparable(left, right) {
    const row = comparablePromotionTable[left.baseType];
    return (row && row[right.baseType]) ?? null;
}

module.exports = {
  resultType,
  promoteAdditive,
  promoteComparable,

  // Tables are exported for testing purposes
  promotionTable,
  comparablePromotionTable,
  additivePromotionTable
};
