// Navigation operates on the rendered controls so Leptos, keyboard and phones
// share the same selection, activation and native modal focus trap.
const selector = 'button:enabled, select:enabled, input:enabled, a[href]';
const remembered = new Map();
function controls(root) {
  return [...root.querySelectorAll(selector)].filter(el => {
    const rect = el.getBoundingClientRect();
    return rect.width > 2 && rect.height > 2;
  });
}
function modal() {
  return [...document.querySelectorAll('dialog[open]')].at(-1);
}
function focus(el) {
  if (!el) return;
  el.focus({preventScroll: true});
  el.scrollIntoView({block: 'nearest', inline: 'nearest'});
}
document.addEventListener('focusin', event => {
  const row = event.target.closest('[data-shelf]');
  if (row && event.target.dataset.game) remembered.set(row.dataset.shelf, event.target.dataset.game);
});
function saved(row) {
  const items = controls(row);
  const id = remembered.get(row.dataset.shelf);
  return (id && items.find(item => item.dataset.game === id)) || items[0];
}
export function focusPage(first = false) {
  if (modal()) return;
  const row = [...document.querySelectorAll('[data-shelf]')].find(el => controls(el).length);
  if (row) focus(first ? controls(row)[0] : saved(row));
  else focus(controls(document.querySelector('main')).find(el => el.id === 'import-games') || controls(document.querySelector('main'))[0] || controls(document.querySelector('nav'))[0]);
}
function move(dx, dy) {
  const root = modal() || document;
  const items = controls(root);
  const current = document.activeElement;
  if (!items.includes(current)) {
    if (modal()) focus(items[0]); else focusPage();
    return;
  }
  if (current.matches('input[type=range]') && dx) {
    dx > 0 ? current.stepUp() : current.stepDown();
    for (const type of ['input','change']) current.dispatchEvent(new Event(type, {bubbles:true}));
    return;
  }
  const shelf = current.closest('[data-shelf]');
  const grid = shelf && shelf.hasAttribute('data-grid');
  if (shelf && dx && !grid) {
    const cards = controls(shelf);
    focus(cards[cards.indexOf(current) + dx]);
    return;
  }
  if (shelf && dy && !grid) {
    const rows = [...shelf.parentElement.children].filter(el => el.hasAttribute('data-shelf'));
    const next = rows[rows.indexOf(shelf) + dy];
    if (next) { focus(saved(next)); return; }
  }
  const origin = current.getBoundingClientRect();
  let nearest, best = Infinity;
  for (const item of items) {
    if (item === current) continue;
    const targetShelf = item.closest('[data-shelf]');
    if (dy && shelf && targetShelf === shelf && !grid) continue;
    const rect = item.getBoundingClientRect();
    const x = rect.x + rect.width / 2 - origin.x - origin.width / 2;
    const y = rect.y + rect.height / 2 - origin.y - origin.height / 2;
    const along = x * dx + y * dy;
    const across = Math.abs(x * dy - y * dx);
    if (along <= 2 || (dx && across > Math.max(rect.height,origin.height) * .7)) continue;
    const cost = along + 3 * across;
    if (cost < best) { nearest = item; best = cost; }
  }
  const row = nearest?.closest('[data-shelf]');
  focus(dy && row ? saved(row) : nearest);
}
function editOptions(field) {
  const dialog = document.createElement('dialog');
  dialog.className = 'choices';
  dialog.setAttribute('aria-label', field.getAttribute('aria-label') || 'Opciones');
  for (const option of field.options) {
    const button = document.createElement('button');
    button.textContent = option.textContent;
    button.autofocus = option.selected;
    button.onclick = () => {
      field.value = option.value;
      field.dispatchEvent(new Event('change', {bubbles:true}));
      dialog.close();
    };
    dialog.append(button);
  }
  document.body.append(dialog);
  dialog.addEventListener('close', () => { dialog.remove(); focus(field); }, {once:true});
  dialog.showModal();
}
export function menuAction(action) {
  const direction = {left:[-1,0],right:[1,0],up:[0,-1],down:[0,1]}[action];
  if (direction) { move(...direction); return; }
  if (action === 'A') {
    const el = document.activeElement;
    if (el.matches('select')) editOptions(el);
    else if (el.matches(selector)) el.click();
    else focusPage();
  }
}
export function showDialog(id) {
  const dialog = document.getElementById(id);
  if (dialog && !dialog.open) dialog.showModal();
}
export function dismissDialog() {
  const dialog = modal();
  if (!dialog || dialog.id === 'pause-menu') return false;
  dialog.close();
  return true;
}
export function pauseDialog(open) {
  const dialog = document.getElementById('pause-menu');
  if (open) showDialog('pause-menu');
  else if (dialog?.open) { dismissDialog(); dialog.close(); }
}

export async function fullscreen() {
  const stage = document.getElementById('game-stage');
  if (!stage?.requestFullscreen || document.fullscreenElement === stage) return;
  try {
    await stage.requestFullscreen();
    const pause = document.getElementById('pause-menu');
    if (pause.open) {
      // Keep pause above the newly added fullscreen element in the top layer.
      pause.close();
      pause.showModal();
    }
  } catch {
    // Remote controls can lack browser activation. The stage already fills the window.
  }
}
