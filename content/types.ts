/** A file or folder of this repository that a project points to. */
export interface ProjectResource {
  /** Path relative to the repository root, for example "assets/report.pdf". */
  readonly path: string;
}

/** A project the author produced for a subject. */
export interface Project {
  /** Short project title. */
  readonly title: string;
  /** One or two sentences describing the project. */
  readonly summary: string;
  /** Languages, frameworks and applications used, most important first. */
  readonly tools?: readonly string[];
  /**
   * Separate pieces of work the entry groups, such as six labs. Leave it out
   * when the entry is a single piece of work.
   */
  readonly parts?: number;
  /**
   * Tools used in only some of the parts, with the number of parts that use
   * each one. The other tools count every part.
   */
  readonly partialTools?: Readonly<Record<string, number>>;
  /** External link, for example a GitHub repository. */
  readonly link?: string;
  /** Files of this repository, opened on GitHub. */
  readonly files?: readonly ProjectResource[];
  /** Folders of this repository, opened on GitHub. */
  readonly directories?: readonly ProjectResource[];
}

/** A subject taught in one semester, with the projects built for it. */
export interface Subject {
  /** Short identifier used in the URL. Unique within its semester. */
  readonly id: string;
  /** Full subject name. */
  readonly name: string;
  /** Two lines at most. */
  readonly description: string;
  /** Projects shown on the subject view. */
  readonly projects: readonly Project[];
}

/** One semester column of an academic year. */
export interface Semester {
  /** Identifier used in the URL, "1" or "2". */
  readonly id: string;
  /** Semester name shown in the column header. */
  readonly name: string;
  /** Subjects shown as cards in the column. */
  readonly subjects: readonly Subject[];
}

/** One academic year, shown as two semester columns. */
export interface AcademicYear {
  /** Identifier used in the URL, "1" to "4". */
  readonly id: string;
  /** Year label shown on the home tile and the year view. */
  readonly label: string;
  /** The two semesters of the year, in order. */
  readonly semesters: readonly Semester[];
}

/** Identity shown in the home header. */
export interface Profile {
  /** Full name of the author. */
  readonly name: string;
  /** Name of the university, written in full. */
  readonly university: string;
  /** Official website of the university, opened from the home header. */
  readonly universityUrl: string;
  /** Degree the author is studying. */
  readonly degree: string;
  /** Years covered by the degree, for example "2023–2027". */
  readonly period: string;
}

/** A project of `content/years.ts` shown among the highlights. */
export interface FeaturedProject {
  readonly kind: 'project';
  /** Identifier of the academic year that holds the subject. */
  readonly yearId: string;
  /** Identifier of the semester that holds the subject. */
  readonly semesterId: string;
  /** Identifier of the subject that holds the project. */
  readonly subjectId: string;
  /** Exact title of the project in the subject. */
  readonly title: string;
}

/** A highlight kept for work that is not finished yet. */
export interface PendingHighlight {
  readonly kind: 'pending';
  /** What the highlight will show, for example the subject name. */
  readonly label: string;
}

/** One card of the highlights view. */
export type Highlight = FeaturedProject | PendingHighlight;
