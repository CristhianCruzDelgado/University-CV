import { HIGHLIGHTS } from '../../content/highlights';
import { locateProject } from '../../content/lookup';
import type { Highlight } from '../../content/types';
import { UI_TEXT } from '../text';
import { homeCrumb } from './breadcrumbs';
import { createElement } from './dom';
import { buildProjectOrigin } from './project-origin';
import { buildProjectCard } from './subject-view';
import type { LayerContent } from './view-types';

/**
 * Builds the highlights: the featured projects as a grid that fills the
 * window.
 * @returns The heading, breadcrumbs and body of the highlights view.
 */
export function buildHighlightsContent(): LayerContent {
  const list = createElement('ul', {
    className: 'projects-list highlights-list',
  });
  list.setAttribute('aria-label', UI_TEXT.featuredProjects);
  list.append(...HIGHLIGHTS.map(buildHighlightCard));

  const body = createElement('div', { className: 'layer-body highlights' });
  body.append(list);
  return {
    title: UI_TEXT.highlights,
    crumbs: [homeCrumb(), { label: UI_TEXT.highlights }],
    body,
  };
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
