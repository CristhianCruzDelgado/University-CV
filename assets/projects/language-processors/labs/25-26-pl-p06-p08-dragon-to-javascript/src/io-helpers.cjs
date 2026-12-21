const fs = require('fs');

function validateInputFile(inputFile) {
    if (!inputFile) {
        console.error('Error: No input file specified');
        return null;
    }

    if (!fs.existsSync(inputFile)) {
        console.error(`Error: File '${inputFile}' not found`);
        return false;
    }

    return true;
}

function printAstIfRequested(ast, options) {
    if (options.verbose && !options.sandbox) {
        console.log('AST structure:');
        const { inspect } = require('util');
        console.log(inspect(ast, { depth: null }));
    }
    if (options.output && !options.sandbox) {
        fs.writeFileSync(options.output , JSON.stringify(ast, null, 2));
    }
}

async function writeJsOutput(jsCode, options) {
    if (options.pretty) {
        const prettier = require('prettier');
        jsCode = await prettier.format(jsCode, { parser: 'babel' });
    }
    if (options.verbose && !options.sandbox) {
        console.log('JS code:');
        console.log(jsCode);
    }

    if (options.output && !options.sandbox) {
        fs.writeFileSync(options.output, jsCode);
    }
}

function formatError(err, inputFile) {
    const loc = err && err.hash && err.hash.loc ? err.hash.loc : null;
    if (!loc) {
        return `Error: ${err.message}`;
    }

    // Jison columns are typically 0-based, convert to 1-based for users.
    const line = loc.first_line;
    const column = typeof loc.first_column === 'number' ? loc.first_column + 1 : undefined;
    const where = column ? `${inputFile}:${line}:${column}` : `${inputFile}:${line}`;
    return `Error at ${where}\n${err.message}`;
}

module.exports = {
    formatError,
    printAstIfRequested,
    validateInputFile,
    writeJsOutput,
};
