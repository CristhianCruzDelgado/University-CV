/** Interface text. Content text lives in `content/`. */
export const UI_TEXT = {
  home: 'Home',
  close: 'Close',
  breadcrumb: 'Breadcrumb',
  academicYears: 'Academic years',
  projects: 'Projects',
  highlights: 'Highlights and skills',
  highlightsTitle: 'Highlights',
  featuredProjects: 'Featured projects',
  skills: 'Skills',
  skillsIntro:
    'Every language, framework and application used in the projects, the most used first. Open one to see its projects.',
  highlightPending: '[PENDING]',
  openSubject: 'Open subject',
  projectCount: (count: number): string =>
    count === 1 ? '1 project' : `${String(count)} projects`,
  subjectsPending: '[SUBJECTS PENDING]',
  projectsPending: '[PROJECTS PENDING]',
  openLink: 'Open link',
  tools: 'Tools',
  fileResource: 'File: ',
  directoryResource: 'Folder: ',
  metaSeparator: ' · ',
  crumbSeparator: '›',
} as const;
