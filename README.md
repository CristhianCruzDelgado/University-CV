# University-CV

This repository contains an online academic CV for Cristhian Cruz Delgado, a
student at the Universidad de La Laguna. It is a static website built with
TypeScript and Vite, and it is published with GitHub Pages from the `docs/`
folder of the `main` branch. Visitors open the four academic years, browse the
subjects of each semester, and open each subject to see its projects, with
links to GitHub repositories or to files.

Each year has a first and a second semester column, and each subject is a card.
Pressing a card opens the subject and its projects. Every view expands from the
element that was pressed, and closing it returns to that same place.

The site is for desktop browsers. Every view fits the window with no page-level
scroll.

## Stack

- TypeScript in strict mode, with vanilla DOM and no UI framework.
- Vite builds `src/` into `docs/`, which GitHub Pages serves.
- Hash routing, such as `#/year/1/semester/1/subject/example`, so deep links and
  the browser back button work on GitHub Pages.
- Transitions use the browser's Web Animations API, with `clip-path`,
  `transform` and `opacity`. No animation library is used.

## Project layout

```
content/              Content: the single source of truth
  types.ts            Interfaces for projects, subjects, semesters and years
  years.ts            Academic years, semesters and subjects
  profile.ts          Name, degree and period shown on the home screen
  lookup.ts           Finds years and subjects by identifier
src/
  main.ts             Entry point: styles and startup
  app.ts              Owns the current route and keeps the views in step
  focus.ts            Focus return and keyboard focus trap
  paths.ts            Repository URL and the links to its files and folders
  text.ts             Interface text
  routing/            Hash parsing (route.ts) and browser history (history.ts)
  layers/             Stack of expanded views and their open and close state
  motion/             Animation timings (constants.ts) and animations
  views/              Builders for the home, year and subject views, and icons
  styles/             One stylesheet per component
tools/
  validate-resources.ts  Fails the build when a project path does not exist
public/.nojekyll      Copied to docs/ on every build
assets/
  projects/           Files and folders linked from projects, such as PDFs
                      and subject code
  theory/             Notes and slides, not linked from the website
docs/                 Built site, committed and served by GitHub Pages
```

## Install

Requires Node.js 22 or later.

```bash
npm install
```

## Edit the content

All content lives in `content/years.ts`. Each subject is a constant with an
`id`, a `name`, a `description` of two lines at most, and a list of
`projects`. Each project has a `title` and a `summary`, and may add:

- `tools`: the languages, frameworks and applications used, most important
  first. The subject view shows them as small labels under the summary.
- `link`: an external URL, such as a GitHub repository.
- `files`: files of this repository.
- `directories`: folders of this repository.

The home header has two buttons. Highlights shows the projects listed in
`content/highlights.ts`, in that order. Each one names its subject and its
exact title, and `npm run check` fails if a title no longer matches a project.
A `pending` entry keeps a place for work that is not finished, such as the
Bachelor's Thesis. Skills lists every tool of `content/years.ts`, the most used
first, and shows the projects of the one chosen, so new tools appear there on
their own. Each lab or exercise counts once: an entry that groups several sets
`parts` to how many it groups, and `partialTools` to the tools that only some
of them used, with how many. `npm run check` fails if a count does not add up. Both views fit the window: the highlights share its height, and the
two columns of the skills scroll on their own.

Group work gives its size in the title, right after the kind of work, with
`in pairs` or `in a group of <N>`: `Lab in pairs: protocol analysis with
Wireshark`, `Project in a group of 6: agile development of a collaborative
platform`. Individual work does not mention its size.

Format `content/years.ts` by hand; Prettier skips it (see `.prettierignore`).
Keep every key and its value on the same line, for example
`summary: 'Short summary.'`, however long the value is. When `files` or
`directories` has more than one element, put each element on its own line, as
in the example below. A single element stays on the line of its key.

```ts
{
  title: 'Project title',
  summary: 'Short summary.',
  tools: ['C++', 'CMake', 'Doxygen'],
  link: 'https://github.com/owner/repository',
  files: [
    { path: 'assets/projects/subject-name/report.pdf' },
    { path: 'assets/projects/subject-name/slides.pdf' },
  ],
  directories: [{ path: 'assets/projects/subject-name/source-code' }],
},
```

- `path` is relative to the repository root.
- Keep each subject's files in its own folder,
  `assets/projects/<subject-name>/`, named after the subject in lowercase
  kebab-case. Name every file and folder in English and in lowercase
  kebab-case; see [Naming project files](#naming-project-files).
- The link shows the file or folder name.
- Files open on GitHub at `/blob/main/<path>` and folders at
  `/tree/main/<path>`. The repository URL is set once, in `REPOSITORY_URL`
  in `src/paths.ts`. Change it there if the repository is renamed.
- The subject view shows files with a page icon and folders with a folder
  icon and a trailing slash.
- `npm run check` fails if a `files` or `directories` path does not exist, or
  if a file path points to a folder or the reverse. Fix the path, or add the
  file to the repository, and run the check again.
- Links only work once the files are pushed to the `main` branch on GitHub.

### Naming project files

- Each subject groups its work by kind in `labs/`, `project/`,
  `presentations/`, `seminars/` and `assignments/`, for example
  `assets/projects/databases/labs/`.
- A folder in `labs/` or `project/` is named `<years>-<code>-p<NN>-<topic>`,
  for example `24-25-cya-p02-strings`: the academic years, the subject code,
  the lab number and the topic. A folder that holds several labs names the
  first and the last, for example `25-26-pl-p06-p08-dragon-to-javascript`.
  Leave the number out when the lab has none, for example
  `25-26-rsd-network-devices`. A seminar is `seminar-<NN>-<topic>`.
- Inside a project folder, `README.md` and the build files (`Makefile`,
  `CMakeLists.txt`, `package.json`) stay at the root. Code goes in `src/`,
  documents in `docs/`, and input and output data in `data/`.
- An assignment statement is `p<NN>-assignment.pdf` and a report is
  `p<NN>-report.pdf`. Without a lab number, use the topic instead:
  `<topic>-assignment.pdf`, `<topic>-report.pdf`, `<topic>-video.mp4`.
- A lab with a single document has no folder of its own; the document sits in
  the kind folder, for example
  `assignments/p01-synthetic-data-and-data-protection-report.pdf`.
- Code and data files keep the names that their language or program needs,
  such as C++ headers, MATLAB functions, Python modules or the instances that
  a generator writes.
- Do not commit compiled binaries, archives (`.zip`, `.tar.gz`) or generated
  output such as Doxygen HTML; commit the sources instead.

### Project README

Every project folder has a `README.md` with this structure:

```markdown
# Lab <N>: <topic>

<Subject>, Universidad de La Laguna, <years>. Made in pairs.

<One paragraph on what the project does.>

## Layout

- `<path>`: what it holds.

## <Topic sections, optional: problem, design, results>

## Build

## Run
```

- The title starts with `Lab <N>`, `Labs <N> to <M>`, `Lab` without a number,
  `Project`, or `Seminar <N>`.
- The line after the title names the subject, the university and the
  academic years. Group work adds `Made in pairs.` or
  `Made in a group of <N>.`, the same size as in the project title.
- `Build` and `Run` only appear when there is something to build or run.
- Links are relative to the README. `npm run check` fails if a link in a
  Markdown file of `assets/` or in this README points to a file or folder that
  does not exist, or starts with a slash.

The identifiers (`id`) of years, semesters and subjects appear in the URL. If
you change one, the deep links that point to it change too.

## Scripts

| Script              | What it does                                         |
| ------------------- | ---------------------------------------------------- |
| `npm run dev`       | Starts the development server.                       |
| `npm run build`     | Builds the site into `docs/`.                        |
| `npm run typecheck` | Checks the TypeScript types in strict mode.          |
| `npm run lint`      | Lints the TypeScript code with ESLint.               |
| `npm run format`    | Formats the files with Prettier.                     |
| `npm run check`     | Runs `typecheck`, `lint` and `build`, in that order. |

The build also checks that every project file and folder exists.

Run `npm run check` before every commit. It must finish without errors or
warnings.

## Build

```bash
npm run build
```

The build writes the site to `docs/`, copies `public/` into it, and empties
`docs/` first. Project files are not copied: the site links to them on GitHub,
so `assets/` is published by committing it. Commit `docs/` together with
`src/` and `content/`, because GitHub Pages serves the committed files.

## Publish to GitHub Pages

1. Run `npm run check`. It must pass.
2. Commit `src/`, `content/`, `assets/`, `public/` and `docs/`, then push to
   `main`.
3. In the repository on GitHub, open **Settings → Pages**. Under **Build and
   deployment**, set:
   - **Source:** Deploy from a branch
   - **Branch:** `main`
   - **Folder:** `/docs`
4. Click **Save**. After a short wait, the site is at
   `https://<user>.github.io/University-CV/`.

## Keyboard and accessibility

- Tab moves through the controls. Focus is always visible.
- Enter or Space opens a tile or a subject card.
- Escape closes the current view and returns to its parent.
- The browser back button moves up one level. A deep link opens every parent
  view, so the back button keeps working.
- When a view opens, focus moves into it. When it closes, focus returns to the
  element that opened it.
- With `prefers-reduced-motion`, the transitions become a crossfade.
