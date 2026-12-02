#!/usr/bin/env node

/* JavaScript code generation using Babel generator. */

const generate = require("@babel/generator").default;

function generateJavaScript(ast, options = {}, source = '', sourceFile = '') {
  const result = generate(
    ast,
    {
      sourceMaps: !!source,
      sourceFileName: sourceFile || undefined,
      ...options
    },
    source
  );

  return result;
}

module.exports = generateJavaScript;