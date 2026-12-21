// Import the built-in test and assert modules
const test = require('node:test');
const assert = require('node:assert/strict');
// Define a test that fails
test('This test does not fail', () => {
assert.strictEqual(false, false);
});
