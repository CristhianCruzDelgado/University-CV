import { existsSync, readdirSync, readFileSync } from 'node:fs';
import { dirname, join, relative, resolve } from 'node:path';
import type { Plugin } from 'vite';

/** Folders whose Markdown files are checked, relative to the repository root. */
const CHECKED_FOLDERS = ['assets'];

/** Markdown files at the repository root that are checked too. */
const CHECKED_ROOT_FILES = ['README.md'];

/** Folders that hold installed or generated files, never written by hand. */
const SKIPPED_FOLDERS = new Set(['.git', 'node_modules', 'coverage', 'dist']);

/** Extension of the files whose links are checked. */
const MARKDOWN_EXTENSION = '.md';

/** Fenced code blocks, whose text is code and not links. */
const FENCED_CODE = /^(```|~~~)[^]*?^\1/gm;

/** Inline code spans, whose text is code and not links. */
const INLINE_CODE = /`[^`\n]+`/g;

/** Inline links and images: `[text](target)` and `![alt](target "title")`. */
const INLINE_LINK = /!?\[[^\]]*\]\(\s*<?([^)\s>]+)>?(?:\s+"[^"]*")?\s*\)/g;

/** Reference definitions: `[label]: target`. */
const REFERENCE_DEFINITION = /^\s{0,3}\[[^\]]+\]:\s*<?(\S+?)>?(?:\s+.*)?$/gm;

/** A target with a scheme, such as `https:` or `mailto:`, is not a file. */
const URL_SCHEME = /^[a-z][a-z\d+.-]*:/i;

/** Start of the fragment or query of a target. */
const FRAGMENT_OR_QUERY = /[#?]/;

/**
 * Lists the Markdown files of a folder and its subfolders.
 * @param folder Absolute path of the folder.
 * @returns Absolute paths of the Markdown files.
 */
function listMarkdownFiles(folder: string): string[] {
  return readdirSync(folder, { withFileTypes: true }).flatMap((entry) => {
    const path = join(folder, entry.name);
    if (entry.isDirectory()) {
      return SKIPPED_FOLDERS.has(entry.name) ? [] : listMarkdownFiles(path);
    }
    return entry.name.endsWith(MARKDOWN_EXTENSION) ? [path] : [];
  });
}

/**
 * Lists the link targets written in a Markdown text, outside code.
 * @param markdown Text of a Markdown file.
 * @returns Every target, as written.
 */
export function extractLinkTargets(markdown: string): string[] {
  const prose = markdown.replace(FENCED_CODE, '').replace(INLINE_CODE, '');
  return [
    ...[...prose.matchAll(INLINE_LINK)],
    ...[...prose.matchAll(REFERENCE_DEFINITION)],
  ].flatMap((match) => (match[1] === undefined ? [] : [match[1]]));
}

/**
 * Describes what is wrong with a link target, if anything.
 * @param target Target as written in the link.
 * @param file Absolute path of the Markdown file that holds the link.
 * @returns A short problem, or undefined when the target is valid.
 */
function describeTargetProblem(
  target: string,
  file: string,
): string | undefined {
  if (URL_SCHEME.test(target)) return undefined;
  const path = decodeURI(target.split(FRAGMENT_OR_QUERY)[0] ?? '');
  if (path === '') return undefined;
  // GitHub resolves a target that starts with a slash from the repository
  // root, so inside a project folder it points outside the project.
  if (path.startsWith('/')) return 'starts with a slash; use a relative path';
  return existsSync(resolve(dirname(file), path)) ? undefined : 'not found';
}

/**
 * Lists the broken local links of one Markdown file.
 * @param file Absolute path of the Markdown file.
 * @param repositoryRoot Absolute path of the repository root.
 * @returns One message per broken link.
 */
function findBrokenLinksInFile(file: string, repositoryRoot: string): string[] {
  const name = relative(repositoryRoot, file);
  return extractLinkTargets(readFileSync(file, 'utf8')).flatMap((target) => {
    const problem = describeTargetProblem(target, file);
    return problem === undefined ? [] : [`${name}: "${target}" ${problem}`];
  });
}

/**
 * Lists every link in the Markdown files of the repository that points to a
 * file or folder that does not exist, or that starts with a slash.
 * @param repositoryRoot Absolute path of the repository root.
 * @returns One message per broken link. Empty when every link is valid.
 */
export function findBrokenLinks(repositoryRoot: string): string[] {
  const files = [
    ...CHECKED_ROOT_FILES.map((name) => join(repositoryRoot, name)),
    ...CHECKED_FOLDERS.flatMap((folder) =>
      listMarkdownFiles(join(repositoryRoot, folder)),
    ),
  ];
  return files.flatMap((file) => findBrokenLinksInFile(file, repositoryRoot));
}

/**
 * Fails the build when a Markdown file of the repository links to a file or
 * folder that does not exist, because GitHub would show a 404 page for it.
 * @param repositoryRoot Absolute path of the repository root.
 * @returns The Vite plugin.
 */
export function validateMarkdownLinks(repositoryRoot: string): Plugin {
  return {
    name: 'validate-markdown-links',
    buildStart(): void {
      const problems = findBrokenLinks(repositoryRoot);
      if (problems.length > 0) {
        this.error(
          `Broken links in Markdown files:\n  ${problems.join('\n  ')}`,
        );
      }
    },
  };
}
