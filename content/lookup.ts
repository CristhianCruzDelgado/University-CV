import { ACADEMIC_YEARS } from './years';
import type {
  AcademicYear,
  FeaturedProject,
  Project,
  Semester,
  Subject,
} from './types';

/** A subject together with the year and semester that contain it. */
export interface SubjectLocation {
  /** The academic year that holds the semester. */
  readonly year: AcademicYear;
  /** The semester that holds the subject. */
  readonly semester: Semester;
  /** The subject itself. */
  readonly subject: Subject;
}

/**
 * Finds an academic year by its identifier.
 * @param yearId Identifier used in the URL, for example "1".
 * @returns The matching year, or undefined when none has that identifier.
 */
export function findYear(yearId: string): AcademicYear | undefined {
  return ACADEMIC_YEARS.find((year) => year.id === yearId);
}

/**
 * Finds a subject and the year and semester around it.
 * @param yearId Identifier of the academic year.
 * @param semesterId Identifier of the semester inside that year.
 * @param subjectId Identifier of the subject inside that semester.
 * @returns The subject and its location, or undefined when any part is missing.
 */
export function locateSubject(
  yearId: string,
  semesterId: string,
  subjectId: string,
): SubjectLocation | undefined {
  const year = findYear(yearId);
  const semester = year?.semesters.find(
    (candidate) => candidate.id === semesterId,
  );
  const subject = semester?.subjects.find(
    (candidate) => candidate.id === subjectId,
  );
  if (year === undefined || semester === undefined || subject === undefined) {
    return undefined;
  }
  return { year, semester, subject };
}

/** A project together with the subject, semester and year that hold it. */
export interface ProjectLocation extends SubjectLocation {
  /** The project itself. */
  readonly project: Project;
}

/**
 * Finds the project that a highlight points to.
 * @param featured Subject and exact title of the project.
 * @returns The project and its location, or undefined when it does not exist.
 */
export function locateProject(
  featured: FeaturedProject,
): ProjectLocation | undefined {
  const location = locateSubject(
    featured.yearId,
    featured.semesterId,
    featured.subjectId,
  );
  const project = location?.subject.projects.find(
    (candidate) => candidate.title === featured.title,
  );
  if (location === undefined || project === undefined) return undefined;
  return { ...location, project };
}

/** A tool and every project that used it. */
export interface Skill {
  readonly name: string;
  /** Pieces of work that used the skill, over all its projects. */
  readonly works: number;
  readonly projects: readonly SkillUse[];
}

/** A project that used a skill, and in how many of its parts. */
export interface SkillUse extends ProjectLocation {
  readonly works: number;
}

/**
 * Lists every tool of the content with the projects that used it, the most
 * used first. A project that groups several labs counts each lab that used
 * the tool. Tools used the same number of times keep alphabetical order.
 * @returns One entry per tool.
 */
export function listSkills(): Skill[] {
  const byName = new Map<string, SkillUse[]>();
  for (const location of listProjects()) {
    const { tools = [], parts = 1, partialTools = {} } = location.project;
    for (const tool of tools) {
      const uses = byName.get(tool) ?? [];
      uses.push({ ...location, works: partialTools[tool] ?? parts });
      byName.set(tool, uses);
    }
  }
  return [...byName]
    .map(([name, projects]) => ({
      name,
      works: projects.reduce((total, use) => total + use.works, 0),
      projects,
    }))
    .sort(
      (first, second) =>
        second.works - first.works ||
        first.name.localeCompare(second.name, 'en'),
    );
}

function listProjects(): ProjectLocation[] {
  return ACADEMIC_YEARS.flatMap((year) =>
    year.semesters.flatMap((semester) =>
      semester.subjects.flatMap((subject) =>
        subject.projects.map((project) => ({
          year,
          semester,
          subject,
          project,
        })),
      ),
    ),
  );
}
