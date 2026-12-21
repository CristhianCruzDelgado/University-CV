#!/usr/bin/env node

/* Dragon to Babel JS AST to JS code using Babel generator or manual generator */

const { Command } = require('commander'); 
const program = new Command();

program
    .version('1.1.0')
    .description('Babel JS AST Generator. Transforms Dragon source code into Babel-compatible JavaScript AST and generates JavaScript code.')
    .option('-o, --output <file>', 'Output file name with generated JavaScript code')
    .option('-e, --expression', 'Parse a single expression from the command line instead of a file')
    .option('-a, --ast', 'Output the Babel AST as JSON instead of generated JavaScript code')
    .option('-c, --codegen <babel|manual|llvm>', 'Code generation method: "babel" to use @babel/generator, "manual" to traverse the AST and generate JavaScript code manually, "llvm" to generate LLVM IR', 'babel')
    .option('-p, --pretty', 'Format generated JavaScript code using Prettier')
    .option('-s, --sandbox', 'Execute generated JavaScript code in a sandboxed environment and print the output')
    .option('-v, --verbose', 'Enable verbose output')
    .option('--analysis', 'Execute the scope analysis and type check phase')
    .usage('<filename> [options]');

const { 
    formatError, 
    formatErrorAnalysis, 
    isInputFileValid, 
    isOutputFileValid,
    writeAst,
    writeCode 
} = require('../src/io-helpers.cjs');

program.parse(process.argv);
const options = program.opts();
options.inputFilename = program.args[0];
options.outputFilename = options.output;

async function main() {

    if (!isInputFileValid(options)) {
        process.exit(1);
    }

    if (!isOutputFileValid(options)) {
        process.exit(1);
    }  

    Object.freeze(options); // Options finally setted

    let drgCode;
    if (!options.expression) {
        const fs = require('fs');
        drgCode = fs.readFileSync(options.inputFilename, 'utf-8');
    } else {
        drgCode = program.args[0];
    }

    try {
        const parser = require('../src/parser.cjs');
        let ast = parser.parse(drgCode);

        if (options.analysis) {
            const { scopeAnalyze } = require('../src/scope-analysis.cjs');
            ast = scopeAnalyze(ast); // Decorated ast

            if (ast._scopeErrors.length > 0) {
                for (const err of ast._scopeErrors) {
                    console.error(formatErrorAnalysis(err, options.inputFilename, 'Scope'));
                }
                process.exit(1);
            }

            const { typeCheck } = require('../src/type-check.cjs');
            ast = typeCheck(ast); // Decorated ast

            if (ast._typeErrors.length > 0) {
                for (const err of ast._typeErrors) {
                    console.error(formatErrorAnalysis(err, options.inputFilename, 'Type'));
                }
                process.exit(1);
            }
        }

        if (options.ast) {
            writeAst(ast, options);
        }

        let generatedJSCode;
        const { generateJSBabel, generateJSManually } = require('../src/codegen.cjs');
        const { generateIR } = require('../src/llvm/main.cjs');
        if (options.codegen === 'babel') {
            generatedJSCode = generateJSBabel(ast, options.inputFilename, drgCode);
        } else if (options.codegen === 'manual') {
            generatedJSCode = generateJSManually(ast, options.inputFilename, drgCode);
        } else if (options.codegen === 'llvm') {
            generatedJSCode = generateIR(ast, options.inputFilename, drgCode);
        } else {
            console.error(`Error: Invalid codegen option '${options.codegen}'. Must be 'babel', 'manual' or 'llvm'`);
            process.exit(1);
        }     
        let jsCode = generatedJSCode.code;
        let map = generatedJSCode.map;

        if (options.codegen === 'manual' && options.pretty) {
            const prettier = require('prettier');
            jsCode = await prettier.format(jsCode, { parser: 'babel' });
        }

        if (options.sandbox && options.codegen !== 'llvm') {
            const { runSandboxWithDiagnostics } = require('../src/sandbox-helpers.cjs');
            const sandboxResult = runSandboxWithDiagnostics(jsCode, map, options)

            if (!sandboxResult.ok) {
                console.error(sandboxResult.message);

                if (options.verbose) {
                    console.error(sandboxResult.stack);
                }

                process.exit(1);
            }
        } 

        writeCode(jsCode, map, options);
        
    } catch (err) {
        console.error(formatError(err, options.inputFilename));

        if (options.verbose) {
            console.error(err.stack);
        }

        process.exit(1);
    }
}

//  The main function is exported for testing purposes
module.exports = main;

// If this script is run directly from the command line, execute the main function. 
// This allows the same code to be imported as a module without executing the main function, which is useful for testing.
if (require.main === module) {
    main().catch((err) => {
        console.error(err);

        if (options.verbose) {
            console.error(err.stack);
        }

        process.exit(1);
    });
}
