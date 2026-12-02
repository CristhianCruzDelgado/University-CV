#!/usr/bin/env node

/* Dragon to Babel JS AST to JS code using Babel generator */

const packageJson = require('../package.json');
const { Command } = require('commander'); 
const program = new Command();

program
    .version(packageJson.version)
    .description('Babel JS AST Generator. Transforms Dragon source code into Babel-compatible JavaScript AST and generates JavaScript code.')
    .option('-o, --output <filename>', 'Output file name with generated JavaScript code or Babel AST as JSON')
    .option('-a, --ast', 'Output the Babel AST as JSON instead of generated JavaScript code')
    .option('-s, --sandbox', 'Execute generated JavaScript code in a sandboxed environment and print the output')
    .option('-v, --verbose', 'Enable verbose output')
    .usage('[options] <filename>');

program.parse(process.argv);
const options = program.opts();

const { formatError, printAstIfRequested, validateInputFile, writeJsOutput } = require('../src/io-helpers.cjs');

async function main() {
    const inputFile = program.args[0];
    const inputValidation = validateInputFile(inputFile);
    if (inputValidation === false) {
        process.exit(1);
    }
    if (inputValidation === null) {
        return;
    }

    const fs = require('fs');
    const input = fs.readFileSync(inputFile, 'utf-8');
    console.log(`Parsed input from ${inputFile}`);
    if (!options.output) {
        options.output = `${inputFile.slice(0, -4)}.js`;
    }

    try {
        const parser = require('../src/parser.cjs');
        const ast = parser.parse(input);

        if (options.ast) {
            printAstIfRequested(ast, options);
        }

        const generateJavaScript = require('../src/codegen.cjs');
        const {code} = generateJavaScript(ast, options, input, inputFile);

        if (options.sandbox) {
            const { runSandboxWithDiagnostics } = require('../src/sandbox-helpers.cjs');
            const sandboxResult = runSandboxWithDiagnostics(code, inputFile, {
                verbose: options.verbose,
            });
            if (!sandboxResult.ok) {
                console.error(sandboxResult.message);
                if (sandboxResult.stack) {
                    console.error(sandboxResult.stack);
                }
                process.exit(1);
            }
        }

        if (!options.ast) {
            await writeJsOutput(code, options);
        }
        if (options.output && !options.sandbox) {
            console.log(`Output saved to ${options.output}`);
        }
    } catch (err) {
        console.error(formatError(err, inputFile));
        if (options.verbose) {
            console.error(err.stack);
        }
        process.exit(1);
    }
}

//  The main function is exported for testing purposes
module.exports = main;

// If this script is run directly from the command line, execute the main function. This allows the same code to be imported as a module without executing the main function, which is useful for testing.
if (require.main === module) {
    main().catch((err) => {
        console.error(err && err.message ? `Error: ${err.message}` : String(err));
        if (options.verbose && err && err.stack) {
            console.error(err.stack);
        }
        process.exit(1);
    });
}