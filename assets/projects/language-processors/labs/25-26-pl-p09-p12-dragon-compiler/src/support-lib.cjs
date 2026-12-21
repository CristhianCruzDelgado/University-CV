/**
 * Runtime support for Dragon2JS
 * Compares two values by value (deeply) instead of by reference.
 */
function isDeepStrictEqual(a, b) {
    // 1. Base case: strict equality (for int, float, bool, char)
    if (a === b) return true;

    // 2. If either is not an object or is null, and they failed the previous test, they differ
    if (typeof a !== 'object' || a === null || typeof b !== 'object' || b === null) {
        return false;
    }

    // 3. Array comparison
    if (Array.isArray(a) && Array.isArray(b)) {
        if (a.length !== b.length) return false;
        
        for (let i = 0; i < a.length; i++) {
            // Recursive call for multidimensional arrays
            if (!isDeepStrictEqual(a[i], b[i])) return false;
        }
        return true;
    }

    // 4. Other objects (if the language supports them in the future)
    const keysA = Object.keys(a);
    const keysB = Object.keys(b);

    if (keysA.length !== keysB.length) return false;

    for (const key of keysA) {
        if (!keysB.includes(key) || !isDeepStrictEqual(a[key], b[key])) {
            return false;
        }
    }

    return true;
}

module.exports = { isDeepStrictEqual };