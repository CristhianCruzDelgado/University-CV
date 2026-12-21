import { HIGHLIGHTS } from '../../content/highlights';
import {
  listSkills,
  locateProject,
  type ProjectLocation,
  type Skill,
} from '../../content/lookup';
import type { Highlight } from '../../content/types';
import { routeToHash } from '../routing/route';
import { UI_TEXT } from '../text';
import { homeCrumb } from './breadcrumbs';
import { createElement } from './dom';
import { buildProjectCard } from './subject-view';
import type { LayerContent } from './view-types';

/**
 * Builds the highlights: the featured projects, then every skill of the
 * degree with the projects that used it.
 * @returns The heading, breadcrumbs and body of the highlights view.
 */
export function buildHighlightsContent(): LayerContent {
  const wrapper = createElement('div', { className: 'highlights' });
  wrapper.append(buildFeaturedSection(), buildSkillsSection());
  const body = createElement('div', { className: 'layer-body' });
  body.append(wrapper);
  return {
    title: UI_TEXT.highlightsTitle,
    crumbs: [homeCrumb(), { label: UI_TEXT.highlightsTitle }],
    body,
  };
}

function buildFeaturedSection(): HTMLElement {
  const list = createElement('ul', { className: 'projects-list' });
  list.append(...HIGHLIGHTS.map(buildHighlightCard));
  return buildSection(UI_TEXT.featuredProjects, list);
}

function buildSection(title: string, content: HTMLElement): HTMLElement {
  const section = createElement('section', { className: 'projects' });
  section.append(
    createElement('h3', {
      className: 'projects-title',
      text: title,
      reveal: true,
    }),
    content,
  );
  return section;
}

function buildHighlightCard(highlight: Highlight): HTMLLIElement {
  if (highlight.kind === 'pending') return buildPendingCard(highlight.label);
  const location = locateProject(highlight);
  if (location === undefined) {
    throw new Error(`Unknown highlighted project: ${highlight.title}`);
  }
  const card = buildProjectCard(location.project);
  card.querySelector('.project-title')?.after(buildProjectOrigin(location));
  return card;
}

/**
 * Names the subject and year of a project and links to the subject.
 * @param location Project with the subject, semester and year that hold it.
 * @returns A paragraph with the subject link and the year.
 */
function buildProjectOrigin(location: ProjectLocation): HTMLParagraphElement {
  const origin = createElement('p', { className: 'project-origin' });
  const link = createElement('a', {
    className: 'project-subject',
    text: location.subject.name,
  });
  link.href = subjectHash(location);
  origin.append(link, `${UI_TEXT.metaSeparator}${location.year.label}`);
  return origin;
}

function buildPendingCard(label: string): HTMLLIElement {
  const card = createElement('li', {
    className: 'project project-pending',
    reveal: true,
  });
  card.append(
    createElement('h4', { className: 'project-title', text: label }),
    createElement('p', {
      className: 'project-summary',
      text: UI_TEXT.highlightPending,
    }),
  );
  return card;
}

function buildSkillsSection(): HTMLElement {
  const content = createElement('div', { className: 'skills' });
  // The list reveals as one block: a stagger per skill would take seconds.
  const list = createElement('ul', { className: 'skills-list', reveal: true });
  list.append(...listSkills().map(buildSkillItem));
  content.append(
    createElement('p', {
      className: 'skills-intro',
      text: UI_TEXT.skillsIntro,
      reveal: true,
    }),
    list,
  );
  return buildSection(UI_TEXT.skills, content);
}

/**
 * Builds one skill as a disclosure: its name and how many projects used it,
 * which opens to list those projects.
 * @param skill Tool and the projects that used it.
 * @returns The list item that holds the disclosure.
 */
function buildSkillItem(skill: Skill): HTMLLIElement {
  const details = createElement('details', { className: 'skill' });
  const summary = createElement('summary', { className: 'skill-summary' });
  summary.append(
    createElement('span', { className: 'skill-name', text: skill.name }),
    createElement('span', {
      className: 'skill-count',
      text: UI_TEXT.projectCount(skill.projects.length),
    }),
  );
  const projects = createElement('ul', { className: 'skill-projects' });
  projects.append(...skill.projects.map(buildSkillProject));
  details.append(summary, projects);

  const item = createElement('li', { className: 'skills-item' });
  item.append(details);
  return item;
}

function buildSkillProject(location: ProjectLocation): HTMLLIElement {
  const link = createElement('a', {
    className: 'skill-project',
    text: location.project.title,
  });
  link.href = subjectHash(location);
  const item = createElement('li');
  item.append(
    link,
    createElement('span', {
      className: 'skill-project-subject',
      text: `${UI_TEXT.metaSeparator}${location.subject.name}`,
    }),
  );
  return item;
}

function subjectHash(location: ProjectLocation): string {
  return routeToHash({
    kind: 'subject',
    yearId: location.year.id,
    semesterId: location.semester.id,
    subjectId: location.subject.id,
  });
}
