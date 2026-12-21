import type { ProjectLocation } from '../../content/lookup';
import { routeToHash } from '../routing/route';
import { UI_TEXT } from '../text';
import { createElement } from './dom';

/**
 * Builds the hash of the subject that holds a project.
 * @param location Project with the subject, semester and year that hold it.
 * @returns The location hash of the subject view.
 */
export function subjectHash(location: ProjectLocation): string {
  return routeToHash({
    kind: 'subject',
    yearId: location.year.id,
    semesterId: location.semester.id,
    subjectId: location.subject.id,
  });
}

/**
 * Names the subject and year of a project and links to the subject.
 * @param location Project with the subject, semester and year that hold it.
 * @returns A paragraph with the subject link and the year.
 */
export function buildProjectOrigin(
  location: ProjectLocation,
): HTMLParagraphElement {
  const origin = createElement('p', { className: 'project-origin' });
  const link = createElement('a', {
    className: 'project-subject',
    text: location.subject.name,
  });
  link.href = subjectHash(location);
  origin.append(link, `${UI_TEXT.metaSeparator}${location.year.label}`);
  return origin;
}
