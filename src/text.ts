/** Interface text. Content text lives in `content/`. */
export const UI_TEXT = {
  home: 'Home',
  close: 'Close',
  breadcrumb: 'Breadcrumb',
  academicYears: 'Academic years',
  projects: 'Projects',
  highlights: 'Highlights',
  skills: 'Skills',
  featuredProjects: 'Featured projects',
  skillsIntro:
    'Every language, framework and application used in the projects, the most used first. Each lab or exercise counts as one piece of work. Choose one to see where it was used.',
  skillProjects: 'Projects that used the skill',
  highlightPending: '[PENDING]',
  workCount: (count: number): string =>
    count === 1 ? '1 piece of work' : `${String(count)} pieces of work`,
  projectCount: (count: number): string =>
    count === 1 ? 'in 1 entry' : `in ${String(count)} entries`,
  subjectsPending: '[SUBJECTS PENDING]',
  projectsPending: '[PROJECTS PENDING]',
  openLink: 'Open link',
  tools: 'Tools',
  fileResource: 'File: ',
  directoryResource: 'Folder: ',
  metaSeparator: ' · ',
  crumbSeparator: '›',
} as const;
