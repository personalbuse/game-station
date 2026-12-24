// Loaded after Controller mounts its phone UI, only on the Game-Station instance.
const options = document.querySelector('#options');
const actions = document.querySelector('#actions');
const board = document.querySelector('#board');
const game = document.querySelector('#game');
if (options && actions && board && game) {
  const code = () => sessionStorage.getItem('puesto') || '';
  const headers = () => ({ 'X-Controller-Code': code() });

  const style = document.createElement('style');
  style.textContent = `
    #board .piece.gs-hidden { display: none !important; }
    #gs-profiles[hidden] { display: none !important; }
    #gs-profiles { display: grid; gap: 10px; }
    #gs-profiles p { margin: 0; line-height: 1.35; }
    .gs-profile-list { display: grid; gap: 8px; }
    .gs-profile-list button { padding: 12px; text-align: left; font-weight: 600; background: var(--soft); }
    .gs-profile-list button[aria-pressed="true"] { outline: 2px solid var(--ink); outline-offset: 1px; }
    .gs-profile-list small { display: block; margin-top: 3px; font-weight: 500; color: var(--muted); }
    .gs-warning { padding: 10px; border: 1px solid var(--rim); border-radius: 10px; background: var(--soft); font-weight: 600; }
    .gs-confirm { display: grid; gap: 8px; padding: 10px; border: 1px solid var(--rim); border-radius: 10px; background: var(--soft); }
    .gs-confirm p { margin: 0; font-weight: 600; }
    .gs-confirm-actions { display: flex; gap: 8px; flex-wrap: wrap; }
    .gs-confirm-actions button { flex: 1 1 130px; padding: 10px; font-weight: 600; }
  `;
  document.head.append(style);

  const escapeButton = document.createElement('button');
  escapeButton.textContent = 'Escape · Pausar juego';
  escapeButton.hidden = true;
  const homeButton = document.createElement('button');
  homeButton.textContent = 'Volver al menú principal';
  homeButton.hidden = true;
  const profileButton = document.createElement('button');
  profileButton.textContent = 'Perfil de juego';
  profileButton.hidden = true;
  actions.prepend(profileButton);
  actions.prepend(homeButton);
  actions.prepend(escapeButton);

  const notice = document.createElement('output');
  notice.setAttribute('role', 'status');
  actions.append(notice);

  const panel = document.createElement('div');
  panel.id = 'gs-profiles';
  panel.hidden = true;
  panel.innerHTML = `
    <p id="gs-profile-current"></p>
    <p id="gs-profile-warning" class="gs-warning" role="alert" hidden></p>
    <div id="gs-profile-confirm" class="gs-confirm" hidden></div>
    <div id="gs-profile-list" class="gs-profile-list"></div>
    <button id="gs-profile-reset" type="button"></button>
    <output id="gs-profile-status" role="status"></output>`;
  options.append(panel);
  const currentText = panel.querySelector('#gs-profile-current');
  const warningText = panel.querySelector('#gs-profile-warning');
  const confirmBox = panel.querySelector('#gs-profile-confirm');
  const profileList = panel.querySelector('#gs-profile-list');
  const resetButton = panel.querySelector('#gs-profile-reset');
  const profileStatus = panel.querySelector('#gs-profile-status');

  let profileData = null;
  let profileSignature = '';
  let labels = {};
  let hidden = new Set();
  let previousLabels = {};
  let panelOpen = false;
  let pendingProfile = null;

  function paintProfile() {
    for (const piece of board.querySelectorAll('[data-piece]')) {
      const key = piece.dataset.piece;
      piece.classList.toggle('gs-hidden', hidden.has(key));
      const span = piece.querySelector('span');
      if (!span) continue;
      if (Object.prototype.hasOwnProperty.call(labels, key)) {
        if (span.textContent !== labels[key]) span.textContent = labels[key];
      } else if (Object.prototype.hasOwnProperty.call(previousLabels, key) &&
                 span.textContent === previousLabels[key]) {
        span.textContent = key;
      }
    }
  }

  let scheduled = false;
  function schedulePaint() {
    if (scheduled) return;
    scheduled = true;
    queueMicrotask(() => {
      scheduled = false;
      paintProfile();
    });
  }
  new MutationObserver(schedulePaint).observe(board, {
    subtree: true, childList: true, characterData: true,
  });

  function setProfileData(data) {
    const signature = JSON.stringify(data);
    if (signature === profileSignature) return;
    profileSignature = signature;
    profileData = data;
    const view = (data.views && data.views[data.active]) || { hidden: [], labels: {} };
    previousLabels = labels;
    labels = view.labels || {};
    hidden = new Set(view.hidden || []);
    board.dataset.gsProfile = data.active || '';
    paintProfile();
    if (panelOpen) renderPanel();
  }

  function renderConfirm() {
    confirmBox.replaceChildren();
    confirmBox.hidden = !pendingProfile || !profileData;
    if (!pendingProfile || !profileData) return;
    const text = document.createElement('p');
    text.textContent = `⚠ Vas a usar el perfil manual «${pendingProfile}». El perfil automático para este juego es «${profileData.auto}». Los controles pueden no coincidir.`;
    const row = document.createElement('div');
    row.className = 'gs-confirm-actions';
    const yes = document.createElement('button');
    yes.type = 'button';
    yes.textContent = `Usar «${pendingProfile}» de todos modos`;
    yes.onclick = () => { void applyProfile(pendingProfile); };
    const cancel = document.createElement('button');
    cancel.type = 'button';
    cancel.textContent = 'Cancelar';
    cancel.onclick = () => { pendingProfile = null; renderConfirm(); };
    row.append(yes, cancel);
    confirmBox.append(text, row);
  }

  function renderPanel() {
    if (!profileData) return;
    const active = profileData.active;
    const auto = profileData.auto;
    const manual = !!profileData.manual;
    currentText.textContent = `Perfil activo: ${active}${manual ? ' (manual)' : ' (automático)'} · Perfil automático: ${auto}`;
    warningText.hidden = !manual;
    warningText.textContent = manual
      ? `⚠ Perfil manual activo: los controles de «${active}» pueden no coincidir con el juego actual. El perfil automático es «${auto}» y se restaurará al iniciar otro juego.`
      : '';
    profileList.replaceChildren();
    for (const profile of profileData.profiles || []) {
      const button = document.createElement('button');
      button.type = 'button';
      button.setAttribute('aria-pressed', String(profile.id === active));
      button.textContent = profile.name || profile.id;
      if (profile.id === auto) {
        const small = document.createElement('small');
        small.textContent = 'Perfil automático para el juego actual';
        button.append(small);
      }
      button.onclick = () => {
        profileStatus.textContent = '';
        if (!profileData || profile.id === profileData.active) return;
        if (profile.id !== profileData.auto) {
          pendingProfile = profile.id;
          renderConfirm();
          return;
        }
        pendingProfile = null;
        renderConfirm();
        void applyProfile(profile.id);
      };
      profileList.append(button);
    }
    resetButton.hidden = !manual;
    resetButton.textContent = `Restablecer perfil automático (${auto})`;
    renderConfirm();
  }

  async function fetchProfiles() {
    const response = await fetch('/game-station/profiles', {
      method: 'GET', cache: 'no-store', headers: headers(),
    });
    if (!response.ok) throw new Error('No autorizado');
    return response.json();
  }

  async function refreshProfiles() {
    try {
      const data = await fetchProfiles();
      if (data && typeof data === 'object') setProfileData(data);
      return data;
    } catch {
      return null;
    }
  }

  async function applyProfile(name) {
    pendingProfile = null;
    profileStatus.textContent = 'Cambiando perfil…';
    try {
      const response = await fetch('/game-station/profile', {
        method: 'POST', cache: 'no-store',
        headers: { ...headers(), 'Content-Type': 'application/json' },
        body: JSON.stringify({ profile: name }),
      });
      if (!response.ok) throw new Error(await response.text());
      const data = await response.json();
      setProfileData(data);
      profileStatus.textContent = `Perfil activo: ${data.active}`;
    } catch {
      profileStatus.textContent = 'No se pudo cambiar el perfil.';
      renderConfirm();
      await refreshProfiles();
    }
  }

  function closePanel() {
    panel.hidden = true;
    panelOpen = false;
    pendingProfile = null;
    profileStatus.textContent = '';
    renderConfirm();
  }

  function openPanel() {
    panelOpen = true;
    panel.hidden = false;
    actions.hidden = true;
    const previous = document.querySelector('#previous');
    if (previous) previous.hidden = false;
    const title = document.querySelector('#title');
    if (title) title.textContent = 'Perfil de juego';
    profileStatus.textContent = '';
    renderPanel();
    void refreshProfiles();
  }

  resetButton.onclick = () => {
    if (!profileData) return;
    pendingProfile = null;
    renderConfirm();
    void applyProfile(profileData.auto);
  };

  const previousButton = document.querySelector('#previous');
  if (previousButton) previousButton.addEventListener('click', () => { if (panelOpen) closePanel(); });
  const backButton = document.querySelector('#back');
  if (backButton) backButton.addEventListener('click', closePanel);

  async function homeRequest(method) {
    return fetch('/game-station/home', {
      method, cache: 'no-store', headers: headers(),
    });
  }
  async function escapeRequest() {
    return fetch('/game-station/escape', {
      method: 'POST', cache: 'no-store', headers: headers(),
    });
  }

  async function checkSeat() {
    escapeButton.hidden = true;
    homeButton.hidden = true;
    profileButton.hidden = true;
    notice.textContent = '';
    if (options.hidden) {
      if (panelOpen) closePanel();
      return;
    }
    try {
      const allowed = (await homeRequest('GET')).ok;
      escapeButton.hidden = !allowed;
      homeButton.hidden = !allowed;
      profileButton.hidden = !allowed;
    } catch {
      notice.textContent = 'No se pudo conectar con Game-Station.';
    }
    const data = await refreshProfiles();
    if (data && data.host) {
      escapeButton.hidden = false;
      homeButton.hidden = false;
      profileButton.hidden = false;
    }
  }
  new MutationObserver(checkSeat).observe(options, { attributes: true, attributeFilter: ['hidden'] });
  new MutationObserver(() => { if (!game.hidden) void refreshProfiles(); })
    .observe(game, { attributes: true, attributeFilter: ['hidden'] });

  profileButton.onclick = openPanel;

  escapeButton.onclick = async () => {
    escapeButton.disabled = true;
    try {
      const response = await escapeRequest();
      if (response.ok) {
        closePanel();
        const back = document.querySelector('#back');
        if (back) back.click();
      } else notice.textContent = 'No se pudo pausar el juego. Comprueba la conexión de J1.';
    } catch {
      notice.textContent = 'No se pudo conectar con Game-Station.';
    } finally {
      escapeButton.disabled = false;
    }
  };

  homeButton.onclick = async () => {
    homeButton.disabled = true;
    try {
      const response = await homeRequest('POST');
      if (response.ok) {
        closePanel();
        const back = document.querySelector('#back');
        if (back) back.click();
      } else notice.textContent = 'No se pudo volver al inicio. Comprueba la conexión de J1.';
    } catch {
      notice.textContent = 'No se pudo conectar con Game-Station.';
    } finally {
      homeButton.disabled = false;
    }
  };

  setInterval(() => {
    if (!document.hidden && !game.hidden) void refreshProfiles();
  }, 1000);
  void refreshProfiles();
}
