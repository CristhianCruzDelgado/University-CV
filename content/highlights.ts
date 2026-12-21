import type { Highlight } from './types';

/**
 * Projects shown first in the highlights view, in this order. Each project is
 * found by its subject and its exact title; `npm run check` fails when one
 * does not exist. A pending highlight keeps a place for work in progress.
 */
export const HIGHLIGHTS: readonly Highlight[] = [
  {
    kind: 'project',
    yearId: '3',
    semesterId: '2',
    subjectId: '321',
    title:
      'Coursework in JavaScript: a Dragon compiler to JavaScript and LLVM IR',
  },
  {
    kind: 'project',
    yearId: '3',
    semesterId: '2',
    subjectId: '322',
    title: 'Coursework in C++: metaheuristics for facility location',
  },
  {
    kind: 'project',
    yearId: '3',
    semesterId: '2',
    subjectId: '324',
    title: 'Project: classification of poetry and rap texts',
  },
  {
    kind: 'project',
    yearId: '4',
    semesterId: '1',
    subjectId: '414',
    title: 'Project: an intelligent system',
  },
  { kind: 'pending', label: "Bachelor's Thesis" },
  { kind: 'pending', label: 'Interactive Application Programming' },
];
