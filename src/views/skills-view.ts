import { listSkills, type Skill, type SkillUse } from '../../content/lookup';
import { UI_TEXT } from '../text';
import { homeCrumb } from './breadcrumbs';
import { createElement } from './dom';
import { buildProjectOrigin } from './project-origin';
import type { LayerContent } from './view-types';

/**
 * Builds the skills: every tool of the degree as a button on the left, and on
 * the right the projects of the chosen one. The most used tool starts chosen.
 * @returns The heading, breadcrumbs and body of the skills view.
 */
export function buildSkillsContent(): LayerContent {
  const skills = listSkills();
  const panel = createElement('section', { className: 'skill-panel' });
  panel.id = `skill-panel-${crypto.randomUUID()}`;
  panel.setAttribute('aria-live', 'polite');

  const buttons = skills.map((skill) => buildSkillButton(skill, panel.id));
  const choose = (index: number): void => {
    buttons.forEach((button, position) => {
      button.setAttribute('aria-pressed', String(position === index));
    });
    const skill = skills[index];
    if (skill !== undefined) fillPanel(panel, skill);
  };
  buttons.forEach((button, index) => {
    button.addEventListener('click', () => {
      choose(index);
    });
  });
  choose(0);

  const body = createElement('div', { className: 'layer-body skills' });
  body.append(buildSkillsColumn(buttons), panel);
  return {
    title: UI_TEXT.skills,
    crumbs: [homeCrumb(), { label: UI_TEXT.skills }],
    body,
  };
}

function buildSkillsColumn(buttons: HTMLButtonElement[]): HTMLElement {
  const list = createElement('ul', { className: 'skills-list' });
  list.append(
    ...buttons.map((button) => {
      const item = createElement('li', { className: 'skills-item' });
      item.append(button);
      return item;
    }),
  );
  const column = createElement('div', {
    className: 'skills-column',
    reveal: true,
  });
  column.append(
    createElement('p', {
      className: 'skills-intro',
      text: UI_TEXT.skillsIntro,
    }),
    list,
  );
  return column;
}

/**
 * Builds the button of one skill: its name and how many projects used it.
 * @param skill Tool and the projects that used it.
 * @param panelId Identifier of the panel the button fills.
 * @returns The toggle button.
 */
function buildSkillButton(skill: Skill, panelId: string): HTMLButtonElement {
  const button = createElement('button', { className: 'skill' });
  button.type = 'button';
  button.setAttribute('aria-controls', panelId);
  button.append(
    createElement('span', { className: 'skill-name', text: skill.name }),
    createElement('span', {
      className: 'skill-count',
      text: String(skill.works),
    }),
  );
  return button;
}

function fillPanel(panel: HTMLElement, skill: Skill): void {
  const heading = createElement('h3', {
    className: 'skill-panel-title',
    text: skill.name,
  });
  const count = createElement('p', {
    className: 'skill-panel-count',
    text: `${UI_TEXT.workCount(skill.works)} ${UI_TEXT.projectCount(skill.projects.length)}`,
  });
  const list = createElement('ul', { className: 'skill-projects' });
  list.setAttribute('aria-label', UI_TEXT.skillProjects);
  list.append(
    ...skill.projects.map((use) => {
      const item = createElement('li', { className: 'skill-project' });
      item.append(
        createElement('span', {
          className: 'skill-project-title',
          text: use.project.title,
        }),
        buildProjectOrigin(use),
      );
      if (use.works > 1) {
        item.append(buildWorkCount(use));
      }
      return item;
    }),
  );
  panel.replaceChildren(heading, count, list);
}

function buildWorkCount(use: SkillUse): HTMLParagraphElement {
  return createElement('p', {
    className: 'skill-project-works',
    text: UI_TEXT.workCount(use.works),
  });
}
