import { defineConfig } from 'vite';
import { validateMarkdownLinks } from './tools/validate-links.ts';
import { validateProjectResources } from './tools/validate-resources.ts';

/** Build output folder. GitHub Pages serves it from the main branch. */
const OUTPUT_DIRECTORY = 'docs';

/** Folder inside the build output for the bundled scripts and styles. */
const BUNDLE_DIRECTORY = 'assets';

/** Folder whose files are copied to the site root, such as `.nojekyll`. */
const PUBLIC_DIRECTORY = 'public';

// Vite reads its configuration through a default export, which is the one
// place this project allows it. The rule that forbids default exports is
// disabled for this file only, in eslint.config.mjs.
export default defineConfig({
  base: './',
  publicDir: PUBLIC_DIRECTORY,
  plugins: [
    validateProjectResources(import.meta.dirname),
    validateMarkdownLinks(import.meta.dirname),
  ],
  build: {
    outDir: OUTPUT_DIRECTORY,
    emptyOutDir: true,
    assetsDir: BUNDLE_DIRECTORY,
  },
});
