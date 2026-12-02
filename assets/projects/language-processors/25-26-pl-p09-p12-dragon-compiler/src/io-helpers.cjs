/**
 * Input and output helpers.
 */

const fs = require('fs');

/**
 * Validates the input file.
 * @param {*} options 
 * @returns True, if unput file is valid, false otherwhise.
 */
function isInputFileValid(options) {

    if (options.expression) {
        options.inputFilename = 'command line expression';

        if (options.verbose) {
            console.log(`Input from ${options.inputFilename}\n`);
        }
        
        return true;
    }

    if (!options.inputFilename) {
        console.error('Error: No input file specified');
        return false;
    }

    if (!options.inputFilename.endsWith('.drg')) {
        console.error('Error: Invalid input file format specified. Must be .drg');
        return false;
    }

    if (!fs.existsSync(options.inputFilename)) {
        console.error(`Error: File '${options.inputFilename}' not found`);
        return false;
    }

    if (options.verbose) {
        console.log(`Input from ${options.inputFilename}\n`);
    }

    return true;
}

/**
 * Validates the output file.
 * @param {*} options 
 * @returns True, if output file is valid, false otherwhise.
 */
function isOutputFileValid(options) {

    if (options.output) {
        if (!options.outputFilename) {
            console.error('Error: No output file specified');
            return false;        
        }

        if (options.codegen !== 'llvm') {
            if (!options.outputFilename.endsWith('.js')) {
                console.error('Error: Invalid output file format specified. Must be .js');
                return false;
            }
        } else {
            if (!options.outputFilename.endsWith('.ll')) {
                console.error('Error: Invalid output file format specified. Must be .ll');
                return false;                
            }
        }

    } else {
        if (options.codegen !== 'llvm') {
            options.outputFilename = `${options.inputFilename.slice(0, -4)}.js`;
        } else {
            options.outputFilename = `${options.inputFilename.slice(0, -4)}.ll`;
        }
    }

    return true;
}

/**
 * Manage console and file ast outputs.
 * @param {*} ast 
 * @param {*} options 
 */
function writeAst(ast, options) {
    const { inspect } = require('util');
    const nonCircularAst = inspect(ast, { depth: null });

    if (options.verbose) {
        console.log('AST structure:');
        console.log(nonCircularAst);
    }

    if (options.output) {
        fs.writeFileSync(`${options.outputFilename.slice(0, -3)}.ast.json` , nonCircularAst);

        if (options.verbose) {
            console.log(`Output saved to ${options.outputFilename.slice(0, -3)}.ast.json`);
        }
    }
}

/**
 * Manage console and file code outputs.
 * @param {*} jsCode 
 * @param {*} map 
 * @param {*} options 
 */
function writeCode(jsCode, map, options) {

    if (options.verbose) {
        console.log('\n' + jsCode + '\n');
    }

    if (options.output) {
        const sourceMapComment = map ? `\n//# sourceMappingURL=${options.outputFilename}.map` : '';
        jsCode = jsCode + sourceMapComment;
        fs.writeFileSync(`${options.outputFilename}`, jsCode);

        if (options.verbose) {
            console.log(`Output saved to ${options.outputFilename}`);
        }

        if (map) {
            fs.writeFileSync(`${options.outputFilename}.map`, JSON.stringify(map, null, 2));

            if (options.verbose) {
                console.log(`Output saved to ${options.outputFilename}.map`);
            }
        }
    } 
}

function formatError(err, inputFilename) {
    const loc = err?.hash?.loc ?? null;

    if (loc == null) {
        return `Error: ${err.message}`;
    }

    const line = loc.first_line;
    const column = loc.first_column + 1;
    const where = column ? `${inputFilename}:${line}:${column}` : `${inputFilename}:${line}`;
    return `Error: ${err.message}\n    at source ${where}`;
}

function formatErrorAnalysis(err, inputFilename, errType) {
    const line = err.loc.line;
    const column = err.loc.column;
    const where = column ? `${inputFilename}:${line}:${column}` : `${inputFilename}:${line}`;
    return `${errType} Error: ${err.message}\n    at source ${where}`;
}

module.exports = {
    formatError,
    formatErrorAnalysis,
    isInputFileValid,
    isOutputFileValid,
    writeAst,
    writeCode
};
