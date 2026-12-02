/**
 * Emitter class: Handles code generation without polluting the AST
 * Uses a WeakMap to associate nodes with their emitted code
 */
class Emitter {
    constructor() {
        this.output = [];
        this.nodeCode = new WeakMap();      // Maps AST nodes to generated code
        this.nodeMappings = new WeakMap();  // Maps AST nodes to source mappings
        this.names = new Set();             // Program names
        this.indent = 0;
    }

    /**
     * Store generated code for a node without modifying it
     */
    setCode(node, code) {
        if (!node || !code) return;
        this.nodeCode.set(node, code);  
    }

    /**
     * Retrieve generated code for a node
     */
    getCode(node) {
        if (!node) return '';
        return this.nodeCode.get(node) || '';
    }

    /**
     * Store source mappings for a node
     */
    setMappings(node, mappings) {
        if (!node || !mappings) return;
        this.nodeMappings.set(node, mappings);
    }

    /**
     * Retrieve source mappings for a node
     */
    getMappings(node) {
        if (!node) return [];
        return this.nodeMappings.get(node) || [];
    }

    /**
     * Count lines in a string
     */
    countLines(text) {
        if (!text) return 0;
        return text.split('\n').length;
    }

    /**
     * Create a source mapping
     */
    createMapping(node, generatedLine) {
        if (!node || !node.loc) return null;
        return {
            generated: { 
                line: generatedLine, 
                column: 0 
            },
            original: { 
                line: node.loc.start.line, 
                column: node.loc.start.column 
            },
            name: node.name || null
        };
    }

    /**
     * Shift mappings by line offset
     */
    shiftMappings(mappings, lineOffset) {
        if (!mappings || lineOffset === 0) return mappings || [];
        return mappings.map(m => ({
            generated: {
                line: m.generated.line + lineOffset,
                column: m.generated.column
            },
            original: {
                line: m.original.line,
                column: m.original.column
            }
        }));
    }

    /**
     * Get final generated code
     */
    finalize() {
        return this.output.join('');
    }

    /**
     * Get names
     */
    getNames() {
        return this.names;
    }
}

module.exports = {
    Emitter
};
