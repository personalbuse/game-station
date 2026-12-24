/* Cliente ligero de Game-Station sin WebAssembly.
 * Reutiliza la API HTTP, el SSE de Controller y el WebSocket del servidor
 * (vídeo JPEG y audio PCM16). Pensado para navegadores de Smart TV. */
(function () {
  'use strict';

  var CONFIG = window.GS_CONFIG || {
    cores: {}, keys: [], retroKeys: {}, gamepad: [], retroGamepad: [],
    phone: [], retroPhone: []
  };
  var KEYS = CONFIG.keys || [];
  var GAMEPAD = CONFIG.gamepad || [];
  var RETRO_KEYS = CONFIG.retroKeys || {};
  var RETRO_GAMEPAD = CONFIG.retroGamepad || [];
  var GAME_KEYS = {};
  for (var keyIndex = 0; keyIndex < KEYS.length; keyIndex++) {
    GAME_KEYS[KEYS[keyIndex]] = true;
  }
  for (var retroKey in RETRO_KEYS) {
    if (Object.prototype.hasOwnProperty.call(RETRO_KEYS, retroKey)) GAME_KEYS[retroKey] = true;
  }
  var DEFAULT_STATUS = {
    active: false, paused: false, error: null, fps: 0, frame_ms: 0,
    backend: null, core: null, game_id: null, unsupported: 0,
    input_words: [0, 0, 0, 0], input_layout: 'n64',
    disc_index: 0, disc_count: 0
  };
  var PLAYER_OPTIONS = [
    ['off', 'Sin asignar'],
    ['keyboard', 'Teclado'],
    ['phone0', 'Celular 1'],
    ['phone1', 'Celular 2'],
    ['phone2', 'Celular 3'],
    ['phone3', 'Celular 4'],
    ['pad0', 'Mando 1'],
    ['pad1', 'Mando 2'],
    ['pad2', 'Mando 3'],
    ['pad3', 'Mando 4']
  ];
  var VIEWS = {
    inicio: 'view-inicio',
    library: 'view-library',
    players: 'view-players',
    settings: 'view-settings'
  };

  function $(id) {
    return document.getElementById(id);
  }

  function setText(element, value) {
    if (element && element.textContent !== value) element.textContent = value;
  }

  function setHidden(element, hidden) {
    if (element && element.hidden !== !!hidden) element.hidden = !!hidden;
  }

  function setClass(element, value) {
    if (element && element.className !== value) element.className = value;
  }

  function setDisabled(element, disabled) {
    if (element && element.disabled !== !!disabled) element.disabled = !!disabled;
  }

  function setAttribute(element, name, value) {
    if (element && element.getAttribute(name) !== value) element.setAttribute(name, value);
  }

  function setValue(element, value) {
    if (element && element.value !== value) element.value = value;
  }

  function readStore(key, fallback) {
    try {
      var raw = window.localStorage.getItem(key);
      return raw === null ? fallback : JSON.parse(raw);
    } catch (error) {
      return fallback;
    }
  }

  function writeStore(key, value) {
    try {
      window.localStorage.setItem(key, JSON.stringify(value));
    } catch (error) {}
  }

  function defaultPorts() {
    return [
      { source: 'keyboard', strength: 80, deadzone: 5 },
      { source: 'phone1', strength: 80, deadzone: 5 },
      { source: 'phone2', strength: 80, deadzone: 5 },
      { source: 'phone3', strength: 80, deadzone: 5 }
    ];
  }

  function validSource(source) {
    for (var i = 0; i < PLAYER_OPTIONS.length; i++) {
      if (PLAYER_OPTIONS[i][0] === source) return true;
    }
    return false;
  }

  function sanitizePorts(value) {
    if (!Array.isArray(value) || value.length !== 4) return null;
    var result = [];
    for (var i = 0; i < value.length; i++) {
      var item = value[i];
      if (!item || typeof item !== 'object' || !validSource(item.source)) return null;
      var strength = typeof item.strength === 'number' ? Math.round(item.strength) : 80;
      var deadzone = typeof item.deadzone === 'number' ? Math.round(item.deadzone) : 5;
      result.push({
        source: item.source,
        strength: Math.max(1, Math.min(85, strength)),
        deadzone: Math.max(0, Math.min(50, deadzone))
      });
    }
    return result;
  }

  function samePorts(a, b) {
    for (var i = 0; i < 4; i++) {
      if (a[i].source !== b[i].source || a[i].strength !== b[i].strength || a[i].deadzone !== b[i].deadzone) {
        return false;
      }
    }
    return true;
  }

  function sanitizeIds(value) {
    if (!Array.isArray(value)) return [];
    var result = [];
    for (var i = 0; i < value.length; i++) {
      if (typeof value[i] === 'string' && result.indexOf(value[i]) < 0) result.push(value[i]);
    }
    return result;
  }

  function offlinePhones() {
    return {
      running: false,
      address: '',
      connected: [false, false, false, false],
      controls: [[], [], [], []],
      qr: ['', '', '', ''],
      home_request: 0,
      escape_request: 0
    };
  }

  var state = {
    games: [],
    gamesSignature: null,
    settings: { backends: {} },
    status: DEFAULT_STATUS,
    lastCore: null,
    view: 'inicio',
    busy: false,
    ws: null,
    connected: false,
    socketTimer: null,
    playing: false,
    held: {},
    awaitRelease: true,
    lastInput: [0, 0, 0, 0],
    lastRight: [0, 0, 0, 0],
    layout: 'n64',
    lastInputAt: 0,
    slot: 1,
    lastError: null,
    loadingImage: false,
    pendingImage: null,
    imageUrl: null,
    imageGeneration: 0,
    loadingUrl: null,
    loader: null,
    away: false,
    modal: null,
    modalReturnFocus: null,
    favorites: [],
    recent: [],
    query: '',
    filter: '',
    ports: defaultPorts(),
    custom: false,
    mappingTimer: null,
    volume: 0.75,
    phones: offlinePhones(),
    phoneError: '',
    lastHomeRequest: null,
    lastEscapeRequest: null,
    phoneWaitRelease: false,
    inputEvents: null,
    catalogEvents: null
  };

  function request(method, path, body) {
    var options = { method: method, headers: {} };
    if (body !== undefined) {
      options.headers['Content-Type'] = 'application/json';
      options.body = JSON.stringify(body);
    }
    return fetch(path, options).then(function (response) {
      return response.text().then(function (text) {
        if (!response.ok) {
          var detail = text || response.statusText || 'Error';
          throw new Error(response.status + ' · ' + detail);
        }
        if (!text) return null;
        try {
          return JSON.parse(text);
        } catch (error) {
          throw new Error('Respuesta inválida del servidor');
        }
      });
    }, function () {
      throw new Error('Sin conexión con el servidor');
    });
  }

  function friendlyError(error) {
    var message = error && error.message ? error.message : String(error);
    return message.replace(/^\d+ · /, '');
  }

  function coreMeta(core) {
    return core && CONFIG.cores && Object.prototype.hasOwnProperty.call(CONFIG.cores, core)
      ? CONFIG.cores[core] : null;
  }

  function coreName(core) {
    var id = core || state.lastCore;
    var meta = coreMeta(id);
    if (meta && meta.name) return meta.name;
    return id ? String(id) : 'Núcleo desconocido';
  }

  function runningLabel(core) {
    var id = core || state.lastCore;
    return id ? coreName(id) + ' en ejecución' : 'Partida en ejecución';
  }

  function notice(text) {
    var value = text ? String(text) : '';
    var top = $('notice');
    var inGame = $('game-status');
    if (top) top.textContent = value;
    if (inGame) inGame.textContent = value;
  }

  /* ---------- Audio PCM16 por Web Audio ---------- */

  function AudioEngine() {
    this.context = null;
    this.gain = null;
    this.next = 0;
    this.nodes = [];
    this.volume = 0.75;
  }
  AudioEngine.prototype.setVolume = function (value) {
    this.volume = Math.max(0, Math.min(1, value));
    if (this.gain) this.gain.gain.value = this.volume;
  };
  AudioEngine.prototype.ensure = function () {
    var Context = window.AudioContext || window.webkitAudioContext;
    if (!Context) return false;
    if (!this.context) {
      try {
        this.context = new Context();
        this.gain = this.context.createGain();
        this.gain.gain.value = this.volume;
        this.gain.connect(this.context.destination);
      } catch (error) {
        this.context = null;
        this.gain = null;
        return false;
      }
    }
    if (this.context.state === 'suspended' && this.context.resume) {
      try {
        var promise = this.context.resume();
        if (promise && promise.catch) promise.catch(function () {});
      } catch (error) {}
    }
    return true;
  };
  AudioEngine.prototype.running = function () {
    return !!this.context && (!this.context.state || this.context.state === 'running');
  };
  AudioEngine.prototype.flush = function () {
    for (var i = 0; i < this.nodes.length; i++) {
      try { this.nodes[i].node.stop(); } catch (error) {}
    }
    this.nodes = [];
    this.next = 0;
  };
  AudioEngine.prototype.push = function (rate, buffer, offset) {
    if (!this.context || !this.running()) return;
    var length = buffer.byteLength - offset;
    if (!(rate >= 8000 && rate <= 192000) || length <= 0 || length % 4 !== 0 || length > rate * 4) return;
    var now = this.context.currentTime;
    while (this.nodes.length && this.nodes[0].end <= now) {
      this.nodes.shift();
    }
    if (this.next - now > 0.18) return;
    var frames = length / 4;
    try {
      var audioBuffer = this.context.createBuffer(2, frames, rate);
      var view = new DataView(buffer);
      var left = audioBuffer.getChannelData(0);
      var right = audioBuffer.getChannelData(1);
      for (var i = 0; i < frames; i++) {
        var base = offset + i * 4;
        left[i] = view.getInt16(base, true) / 32768;
        right[i] = view.getInt16(base + 2, true) / 32768;
      }
      var node = this.context.createBufferSource();
      node.buffer = audioBuffer;
      node.connect(this.gain);
      if (this.next < now) this.next = now + 0.035;
      node.start(this.next);
      this.next += frames / rate;
      this.nodes.push({ end: this.next, node: node });
    } catch (error) {}
  };
  var audio = new AudioEngine();

  function activateAudio() {
    var ok = audio.ensure();
    if (!ok) {
      notice('Audio no disponible en este navegador');
      return;
    }
    window.setTimeout(function () {
      if (audio.running()) notice('Audio activado');
    }, 120);
  }

  function updateVolumeUi() {
    var percent = Math.round(state.volume * 100);
    var range = $('volume-range');
    var value = $('volume-value');
    var pauseRange = $('pause-volume');
    var pauseValue = $('pause-volume-value');
    if (range) range.value = String(percent);
    if (value) value.textContent = String(percent);
    if (pauseRange) pauseRange.value = String(percent);
    if (pauseValue) pauseValue.textContent = String(percent);
  }

  function setVolume(percent, persist) {
    var value = Math.max(0, Math.min(100, Math.round(Number(percent) || 0)));
    state.volume = value / 100;
    audio.setVolume(state.volume);
    if (persist) writeStore('volume', state.volume);
    updateVolumeUi();
  }

  /* ---------- Vídeo JPEG ---------- */

  function showImage(buffer) {
    if (state.loadingImage) {
      state.pendingImage = buffer;
      return;
    }
    var image = $('screen');
    if (!image) return;
    var blob;
    var url;
    try {
      blob = new Blob([new Uint8Array(buffer, 9)], { type: 'image/jpeg' });
      url = URL.createObjectURL(blob);
    } catch (error) {
      return;
    }
    var loader = new Image();
    state.loadingImage = true;
    state.loadingUrl = url;
    state.loader = loader;
    var generation = state.imageGeneration;
    var settled = false;
    function finish(ok) {
      if (settled) return;
      settled = true;
      loader.onload = null;
      loader.onerror = null;
      if (state.loader === loader) state.loader = null;
      if (state.loadingUrl === url) state.loadingUrl = null;
      state.loadingImage = false;
      if (generation !== state.imageGeneration) {
        try { URL.revokeObjectURL(url); } catch (error) {}
        return;
      }
      if (ok && $('screen')) {
        var screen = $('screen');
        var previous = state.imageUrl;
        screen.src = url;
        state.imageUrl = url;
        if (previous && previous !== url) {
          try { URL.revokeObjectURL(previous); } catch (error) {}
        }
      } else {
        try { URL.revokeObjectURL(url); } catch (error) {}
      }
      if (state.pendingImage) {
        var next = state.pendingImage;
        state.pendingImage = null;
        showImage(next);
      }
    }
    loader.onload = function () { finish(true); };
    loader.onerror = function () { finish(false); };
    loader.src = url;
  }

  function clearImage() {
    state.imageGeneration++;
    state.loadingImage = false;
    state.pendingImage = null;
    if (state.loader) {
      state.loader.onload = null;
      state.loader.onerror = null;
      try { state.loader.src = ''; } catch (error) {}
      state.loader = null;
    }
    if (state.loadingUrl) {
      try { URL.revokeObjectURL(state.loadingUrl); } catch (error) {}
      state.loadingUrl = null;
    }
    var image = $('screen');
    if (image) {
      image.onload = null;
      image.onerror = null;
      image.removeAttribute('src');
    }
    if (state.imageUrl) {
      try { URL.revokeObjectURL(state.imageUrl); } catch (error) {}
      state.imageUrl = null;
    }
  }

  /* ---------- WebSocket de estado, vídeo y audio ---------- */

  function handleBinary(buffer) {
    if (!buffer || buffer.byteLength < 1) return;
    var type = new DataView(buffer).getUint8(0);
    if (type === 1) {
      showImage(buffer);
    } else if (type === 2 && buffer.byteLength >= 9) {
      if (state.status.active && !state.status.paused && !state.away) {
        var rate = new DataView(buffer).getUint32(5, true);
        audio.push(rate, buffer, 9);
      }
    }
  }

  function updateConnection() {
    var element = $('connection');
    if (!element) return;
    if (state.connected) {
      element.textContent = 'Servidor conectado';
      element.className = 'conn ok';
    } else {
      element.textContent = 'Sin conexión · reintentando…';
      element.className = 'conn';
    }
  }

  function scheduleSocket() {
    if (state.socketTimer) return;
    state.socketTimer = window.setTimeout(function () {
      state.socketTimer = null;
      connectSocket();
    }, 1000);
  }

  function streamFps() {
    try {
      var match = /[?&]fps=(\d+)/.exec(window.location.search || '');
      if (match) {
        var value = parseInt(match[1], 10);
        if (value >= 5 && value <= 60) return value;
      }
    } catch (error) {}
    return 30;
  }

  function connectSocket() {
    if (state.ws && (state.ws.readyState === 0 || state.ws.readyState === 1)) return;
    if (state.ws && state.ws.close) {
      try { state.ws.close(); } catch (error) {}
    }
    state.ws = null;
    var protocol = window.location.protocol === 'https:' ? 'wss://' : 'ws://';
    var ws;
    try {
      ws = new WebSocket(protocol + window.location.host + '/api/stream?fps=' + streamFps());
    } catch (error) {
      scheduleSocket();
      return;
    }
    ws.binaryType = 'arraybuffer';
    state.ws = ws;
    ws.onopen = function () {
      if (state.ws !== ws) return;
      state.connected = true;
      updateConnection();
    };
    ws.onclose = function () {
      if (state.ws !== ws) return;
      state.ws = null;
      state.connected = false;
      updateConnection();
      scheduleSocket();
    };
    ws.onerror = function () {};
    ws.onmessage = function (event) {
      if (state.ws !== ws) return;
      if (typeof event.data === 'string') {
        try { applyStatus(JSON.parse(event.data)); } catch (error) {}
        return;
      }
      if (event.data instanceof ArrayBuffer) {
        handleBinary(event.data);
        return;
      }
      if (typeof Blob !== 'undefined' && event.data instanceof Blob) {
        var reader = new FileReader();
        reader.onload = function () {
          if (reader.result instanceof ArrayBuffer && state.ws === ws) handleBinary(reader.result);
        };
        reader.readAsArrayBuffer(event.data);
      }
    };
  }

  /* ---------- Foco y navegación para TV ---------- */

  function blurFocus() {
    var active = document.activeElement;
    if (active && active.blur) {
      try { active.blur(); } catch (error) {}
    }
  }

  function focusElement(element) {
    if (!element) return;
    try {
      element.focus({ preventScroll: true });
    } catch (error) {
      try { element.focus(); } catch (ignored) {}
    }
    if (element.scrollIntoView) {
      try {
        element.scrollIntoView({ block: 'nearest', inline: 'nearest' });
      } catch (error) {
        try { element.scrollIntoView(false); } catch (ignored) {}
      }
    }
  }

  function visibleControls(root) {
    if (!root) return [];
    var nodes = root.querySelectorAll('button, select, input, a[href], [tabindex="0"]');
    var result = [];
    for (var i = 0; i < nodes.length; i++) {
      var element = nodes[i];
      if (element.disabled || element.hidden) continue;
      if (element.closest && element.closest('[hidden]')) continue;
      var rect = element.getBoundingClientRect();
      if (rect.width > 2 && rect.height > 2) result.push(element);
    }
    return result;
  }

  function currentRoot() {
    if (state.modal) return $('modal-box');
    if (state.status.active && !state.away) {
      if (state.status.paused) return $('pause-overlay');
      return $('game-stage');
    }
    return VIEWS[state.view] ? $(VIEWS[state.view]) : document;
  }

  function focusCurrentView() {
    if (state.status.active && !state.away) return;
    var root = state.modal ? $('modal-box') : $(VIEWS[state.view]);
    var items = visibleControls(root);
    if (items.length) focusElement(items[0]);
  }

  function focusPause() {
    var button = $('resume-button');
    if (button) focusElement(button);
  }

  function focusStage() {
    var stage = $('game-stage');
    if (stage && stage.focus) {
      try { stage.focus(); } catch (error) {}
    }
  }

  function focusLibrary() {
    if ((state.status.active && !state.away) || state.view !== 'library') return;
    var first = document.querySelector('#games .open');
    if (first) focusElement(first);
    else focusCurrentView();
  }

  function moveFocus(key) {
    var directions = {
      ArrowLeft: [-1, 0], ArrowRight: [1, 0], ArrowUp: [0, -1], ArrowDown: [0, 1]
    };
    var direction = directions[key];
    if (!direction) return;
    var root = currentRoot();
    var items = visibleControls(root);
    if (!items.length) return;
    var current = document.activeElement;
    if (items.indexOf(current) < 0) {
      focusElement(items[0]);
      return;
    }
    var origin = current.getBoundingClientRect();
    var ox = origin.left + origin.width / 2;
    var oy = origin.top + origin.height / 2;
    var best = null;
    var bestCost = Infinity;
    for (var i = 0; i < items.length; i++) {
      var item = items[i];
      if (item === current) continue;
      var rect = item.getBoundingClientRect();
      var dx = rect.left + rect.width / 2 - ox;
      var dy = rect.top + rect.height / 2 - oy;
      var along = dx * direction[0] + dy * direction[1];
      var across = Math.abs(dx * direction[1] - dy * direction[0]);
      if (along <= 2) continue;
      if (direction[0] !== 0 && across > Math.max(rect.height, origin.height) * 0.7) continue;
      var cost = along + 3 * across;
      if (cost < bestCost) {
        best = item;
        bestCost = cost;
      }
    }
    if (best) focusElement(best);
  }

  function activateFocused() {
    var element = document.activeElement;
    if (!element) {
      focusCurrentView();
      return;
    }
    var tag = element.tagName;
    if (tag === 'BUTTON' || tag === 'A') {
      element.click();
    } else if (tag === 'SELECT' || tag === 'INPUT') {
      focusElement(element);
    } else {
      focusCurrentView();
    }
  }

  /* ---------- Estado de sesión e interfaz ---------- */

  function updatePlayingFlag() {
    state.playing = !!(state.status.active && !state.status.paused && !state.away);
  }

  function renderSlotButtons() {
    var buttons = document.querySelectorAll('#slot-options button');
    for (var i = 0; i < buttons.length; i++) {
      var slot = parseInt(buttons[i].getAttribute('data-slot'), 10);
      setAttribute(buttons[i], 'aria-pressed', slot === state.slot ? 'true' : 'false');
    }
  }

  function renderStatusUi() {
    var status = state.status;
    var active = !!status.active;
    var paused = active && !!status.paused;
    var showStage = active && !state.away;
    setHidden($('topbar'), showStage);
    setHidden($('main'), showStage);
    setHidden($('game-stage'), !showStage);
    setHidden($('pause-overlay'), !(showStage && paused));
    setHidden($('nav-game'), !active || showStage);
    for (var name in VIEWS) {
      if (!Object.prototype.hasOwnProperty.call(VIEWS, name)) continue;
      setHidden($(VIEWS[name]), state.view !== name);
      setClass($('nav-' + name), state.view === name ? 'active' : '');
    }
    if (active) {
      var label = runningLabel(status.core || state.lastCore);
      var title = label + ' · Game-Station';
      if (document.title !== title) document.title = title;
      var info = label;
      if (status.backend) info += ' · ' + status.backend;
      if (status.fps > 0) info += ' · ' + status.fps.toFixed(1) + ' FPS';
      setText($('game-info'), info);
    } else if (document.title !== 'Game-Station · Cliente ligero') {
      document.title = 'Game-Station · Cliente ligero';
    }
    var discCount = status.disc_count || 0;
    var discIndex = status.disc_index || 0;
    setHidden($('disc-options'), !(showStage && paused && discCount > 1));
    setText($('disc-status'), discCount > 0 ? 'Disco ' + (discIndex + 1) + ' de ' + discCount : '');
    setDisabled($('disc-prev'), discIndex <= 0);
    setDisabled($('disc-next'), discIndex + 1 >= discCount);
    renderSlotButtons();
  }

  function applyStatus(next) {
    if (!next || typeof next !== 'object') return;
    var previous = state.status;
    var wasActive = !!previous.active;
    var wasPaused = !!previous.paused;
    var wasPlaying = !!(wasActive && !wasPaused && !state.away);
    var previousGame = previous.game_id;
    var gameChanged = next.game_id !== previousGame;
    if (next.core) state.lastCore = next.core;
    if (!next.active || next.paused || gameChanged) {
      audio.flush();
    }
    if (!next.active || gameChanged) {
      clearImage();
    }
    if (!next.active || next.paused || gameChanged) {
      state.held = {};
      state.lastInput = [0, 0, 0, 0];
      state.lastRight = [0, 0, 0, 0];
      state.lastInputAt = 0;
    }
    if (next.input_layout) state.layout = next.input_layout;
    state.status = next;
    if (!next.active || gameChanged) {
      state.away = false;
    }
    updatePlayingFlag();
    if (state.playing && !wasPlaying) {
      state.awaitRelease = true;
      state.held = {};
      blurFocus();
      focusStage();
      if (next.game_id) recordRecent(next.game_id);
    }
    if (!next.active && wasActive) {
      state.view = 'library';
      state.busy = false;
    }
    if (next.error && next.error !== previous.error && next.error !== state.lastError) {
      state.lastError = next.error;
      notice(next.error);
    }
    renderStatusUi();
    if (next.active && next.paused && !state.away && !(wasActive && wasPaused)) {
      focusPause();
    }
    if (next.active && next.paused && state.away && !(wasActive && wasPaused)) {
      // El menú sigue visible tras pausar desde el celular.
      focusCurrentView();
    }
    if (!next.active && wasActive) {
      window.setTimeout(focusLibrary, 0);
    }
  }

  function setView(view) {
    if (!VIEWS[view]) return;
    if (state.modal) closeModal();
    state.view = view;
    if (view === 'inicio') renderInicioShelves();
    if (view === 'players') updatePhonesUI();
    if (view === 'settings') renderSettings();
    renderStatusUi();
    window.setTimeout(focusCurrentView, 0);
  }

  function goBack() {
    if (state.busy) return;
    if (state.modal) {
      closeModal();
      return;
    }
    var active = !!state.status.active;
    if (active && !state.away) {
      setPaused(!state.status.paused);
      return;
    }
    if (active && state.away) {
      if (state.view !== 'inicio') setView('inicio');
      return;
    }
    if (state.view !== 'inicio') setView('inicio');
  }

  function returnToGame() {
    if (!state.status.active) return;
    state.away = false;
    updatePlayingFlag();
    renderStatusUi();
    if (state.status.paused) focusPause();
    else focusStage();
  }

  /* ---------- Comandos de sesión ---------- */

  function runCommand(path, body, loadingText, doneText) {
    if (state.busy) return Promise.resolve();
    state.busy = true;
    if (loadingText) notice(loadingText);
    return request('POST', path, body).then(function (status) {
      state.busy = false;
      if (status && typeof status === 'object' && typeof status.active === 'boolean') {
        applyStatus(status);
      }
      if (status && status.error) {
        state.lastError = status.error;
        notice(status.error);
      } else {
        state.lastError = null;
        notice(typeof doneText === 'function' ? doneText() : doneText);
      }
    }, function (error) {
      state.busy = false;
      notice(friendlyError(error));
    });
  }

  function setPaused(paused) {
    if (!state.status.active) return;
    runCommand(
      '/api/session/pause',
      { paused: paused },
      paused ? 'Pausando…' : 'Reanudando…',
      function () {
        return paused ? 'Partida en pausa' : runningLabel(state.status.core || state.lastCore);
      }
    );
  }

  function saveBattery() {
    runCommand('/api/session/save', undefined, 'Guardando…', 'Guardado de cartucho completado');
  }

  function swapDisc(index) {
    runCommand('/api/session/disc', { index: index }, 'Cambiando disco…', 'Disco cambiado');
  }

  function saveState(action) {
    runCommand(
      '/api/session/state/' + state.slot,
      { action: action },
      action === 'save' ? 'Guardando estado…' : 'Cargando estado…',
      action === 'save' ? 'Estado guardado' : 'Estado recuperado'
    );
  }

  function stopGame() {
    runCommand('/api/session/stop', undefined, 'Cerrando partida…', 'Partida cerrada');
  }

  function toggleFullscreen() {
    try {
      var doc = document;
      var element = doc.documentElement;
      if (doc.fullscreenElement || doc.webkitFullscreenElement) {
        var exit = doc.exitFullscreen || doc.webkitExitFullscreen;
        if (exit) exit.call(doc);
      } else {
        var enter = element.requestFullscreen || element.webkitRequestFullscreen || element.msRequestFullscreen;
        if (enter) {
          var result = enter.call(element);
          if (result && result.catch) result.catch(function () {});
        }
      }
    } catch (error) {}
  }

  /* ---------- Biblioteca, favoritos y búsqueda ---------- */

  function sortedGames() {
    return state.games.slice().sort(function (a, b) {
      return String(a.name || '').toLowerCase().localeCompare(String(b.name || '').toLowerCase());
    });
  }

  function gameById(id) {
    for (var i = 0; i < state.games.length; i++) {
      if (state.games[i].id === id) return state.games[i];
    }
    return null;
  }

  function recordRecent(id) {
    if (!id || !gameById(id)) return;
    state.recent = state.recent.filter(function (item) { return item !== id; });
    state.recent.unshift(id);
    if (state.recent.length > 12) state.recent.length = 12;
    writeStore('recent', state.recent);
    renderInicioShelves();
  }

  function placeholderFor(game) {
    var box = document.createElement('div');
    box.className = 'placeholder';
    var name = document.createElement('span');
    name.textContent = game.name || 'Juego';
    box.appendChild(name);
    return box;
  }

  function createGameCard(game, withStar) {
    var article = document.createElement('article');
    article.className = 'game';
    var button = document.createElement('button');
    button.type = 'button';
    button.className = 'open';
    button.setAttribute('data-game', game.id);
    button.setAttribute('aria-label', 'Jugar ' + game.name);
    var media;
    if (game.cover) {
      media = document.createElement('img');
      media.className = 'cover';
      media.alt = '';
      media.src = '/api/cover/' + encodeURIComponent(game.id);
      media.onerror = function () {
        if (media.parentNode) media.parentNode.replaceChild(placeholderFor(game), media);
      };
    } else {
      media = placeholderFor(game);
    }
    button.appendChild(media);
    var strong = document.createElement('strong');
    strong.textContent = game.name;
    button.appendChild(strong);
    var small = document.createElement('small');
    small.textContent = String(game.system || 'n64').toUpperCase() + ' · ' + (game.region || '');
    button.appendChild(small);
    button.onclick = function () { startGame(game); };
    article.appendChild(button);
    if (withStar) {
      var favorite = state.favorites.indexOf(game.id) >= 0;
      var star = document.createElement('button');
      star.type = 'button';
      star.className = 'star';
      star.setAttribute('data-fav-game', game.id);
      star.setAttribute('aria-label', 'Favorito · ' + game.name);
      star.setAttribute('aria-pressed', favorite ? 'true' : 'false');
      star.textContent = favorite ? '★' : '☆';
      star.onclick = function (event) {
        if (event && event.stopPropagation) event.stopPropagation();
        toggleFavorite(game.id);
      };
      article.appendChild(star);
    }
    return article;
  }

  function matchesFilters(game) {
    var query = state.query.toLowerCase();
    if (query && String(game.name || '').toLowerCase().indexOf(query) < 0) return false;
    if (state.filter === 'fav') return state.favorites.indexOf(game.id) >= 0;
    if (state.filter === 'PAL' || state.filter === 'NTSC') return game.region === state.filter;
    if (state.filter) return game.system === state.filter;
    return true;
  }

  function filteredGames() {
    return sortedGames().filter(matchesFilters);
  }

  function toggleFavorite(id) {
    var index = state.favorites.indexOf(id);
    if (index >= 0) state.favorites.splice(index, 1);
    else state.favorites.push(id);
    writeStore('favorites', state.favorites);
    renderGames();
    renderInicioShelves();
    if (state.view === 'library') {
      var target = document.querySelector('#games .star[data-fav-game="' + id + '"]');
      if (target) focusElement(target);
      else focusCurrentView();
    }
  }

  function renderGames() {
    var root = $('games');
    if (!root) return;
    while (root.firstChild) root.removeChild(root.firstChild);
    var total = state.games.length;
    var list = filteredGames();
    for (var i = 0; i < list.length; i++) {
      root.appendChild(createGameCard(list[i], true));
    }
    $('library-empty').hidden = total > 0;
    $('library-no-match').hidden = !(total > 0 && list.length === 0);
  }

  function fillShelf(containerId, shelfId, games) {
    var root = $(containerId);
    var shelf = $(shelfId);
    if (!root || !shelf) return;
    while (root.firstChild) root.removeChild(root.firstChild);
    for (var i = 0; i < games.length; i++) {
      root.appendChild(createGameCard(games[i], false));
    }
    shelf.hidden = games.length === 0;
  }

  function renderInicioShelves() {
    var recentGames = [];
    for (var i = 0; i < state.recent.length; i++) {
      var game = gameById(state.recent[i]);
      if (game) recentGames.push(game);
    }
    var favoriteGames = sortedGames().filter(function (game) {
      return state.favorites.indexOf(game.id) >= 0;
    });
    var all = sortedGames();
    fillShelf('games-recent', 'shelf-recent', recentGames);
    fillShelf('games-favorites', 'shelf-favorites', favoriteGames);
    fillShelf('games-inicio', 'shelf-library', all);
    if ($('inicio-empty')) $('inicio-empty').hidden = all.length > 0;
  }

  function updateSearchButton() {
    var button = $('open-search');
    if (!button) return;
    button.textContent = state.query ? 'Buscar · ' + state.query : 'Buscar por nombre';
  }

  function onSearchChanged() {
    updateSearchButton();
    var display = $('search-query');
    if (display) display.textContent = state.query || '(escribe o elige letras)';
    renderGames();
  }

  function loadGames(showStatus, refocus) {
    if (showStatus) notice('Actualizando biblioteca…');
    return request('GET', '/api/games').then(function (games) {
      var list = Array.isArray(games) ? games : [];
      var signature = JSON.stringify(list);
      state.games = list;
      if (signature !== state.gamesSignature) {
        state.gamesSignature = signature;
        renderGames();
        renderInicioShelves();
      }
      if (showStatus) notice(list.length ? '' : 'La biblioteca está vacía.');
      if (refocus) window.setTimeout(focusCurrentView, 0);
    }, function (error) {
      if (showStatus) notice(friendlyError(error));
    });
  }

  function startGame(game) {
    if (state.busy || !game) return;
    if (state.status.active && state.status.game_id === game.id) {
      state.away = false;
      updatePlayingFlag();
      renderStatusUi();
      if (state.status.paused) setPaused(false);
      else focusStage();
      return;
    }
    audio.ensure();
    if (state.modal) closeModal();
    var backends = state.settings && state.settings.backends ? state.settings.backends : {};
    var core = backends[game.system] || game.core || 'gopher64';
    var meta = coreMeta(core);
    state.layout = (meta && meta.layout) || game.input_layout || 'n64';
    state.busy = true;
    state.lastError = null;
    notice('Cargando en el servidor…');
    request('POST', '/api/session/start', {
      game_id: game.id, core: core, ports: state.ports
    }).then(function (status) {
      state.busy = false;
      applyStatus(status);
      notice(runningLabel(status && status.core ? status.core : core));
    }, function (error) {
      state.busy = false;
      notice(friendlyError(error));
    });
  }

  /* ---------- Ajustes de backend ---------- */

  function renderSettings() {
    var backends = state.settings && state.settings.backends ? state.settings.backends : {};
    var selected = backends.n64 || 'gopher64';
    var buttons = document.querySelectorAll('#backend-options button');
    for (var i = 0; i < buttons.length; i++) {
      var id = buttons[i].getAttribute('data-backend');
      buttons[i].setAttribute('aria-pressed', id === selected ? 'true' : 'false');
    }
  }

  function loadSettings() {
    return request('GET', '/api/settings').then(function (settings) {
      state.settings = settings && settings.backends ? settings : { backends: {} };
      renderSettings();
      var current = state.settings.backends && state.settings.backends.n64 ? state.settings.backends.n64 : 'gopher64';
      writeStore('n64.backend', current);
    }, function () {});
  }

  function selectBackend(id) {
    if (state.busy) return;
    var current = state.settings && state.settings.backends ? state.settings.backends : {};
    var next = {};
    for (var key in current) {
      if (Object.prototype.hasOwnProperty.call(current, key)) next[key] = current[key];
    }
    next.n64 = id;
    state.busy = true;
    notice('Guardando backend…');
    request('PUT', '/api/settings', { backends: next }).then(function (saved) {
      state.busy = false;
      state.settings = saved && saved.backends ? saved : { backends: {} };
      renderSettings();
      notice('Backend guardado');
    }, function (error) {
      state.busy = false;
      renderSettings();
      notice(friendlyError(error));
    });
  }

  /* ---------- Módulos y Controller (QR de jugadores) ---------- */

  function buildPlayers() {
    var root = $('players');
    if (!root) return;
    while (root.firstChild) root.removeChild(root.firstChild);
    for (var n = 0; n < 4; n++) {
      var article = document.createElement('article');
      article.className = 'game';
      var html = '<small>JUGADOR 0' + (n + 1) + '</small>';
      html += '<label>Dispositivo J' + (n + 1) + '<select id="device-' + n + '" data-player="' + n + '" aria-label="Dispositivo J' + (n + 1) + '">';
      for (var o = 0; o < PLAYER_OPTIONS.length; o++) {
        html += '<option value="' + PLAYER_OPTIONS[o][0] + '">' + PLAYER_OPTIONS[o][1] + '</option>';
      }
      html += '</select></label>';
      html += '<p id="phone-status-' + n + '">Celular ' + (n + 1) + ' · Disponible</p>';
      html += '<img id="qr-player-' + n + '" class="qr" alt="Invitación J' + (n + 1) + '" hidden>';
      html += '<label>Palanca digital <span id="strength-value-' + n + '">80</span>';
      html += '<input id="strength-' + n + '" data-player="' + n + '" data-field="strength" type="range" min="1" max="85" value="80"></label>';
      html += '<label>Zona muerta (%) <span id="deadzone-value-' + n + '">5</span>';
      html += '<input id="deadzone-' + n + '" data-player="' + n + '" data-field="deadzone" type="range" min="0" max="50" value="5"></label>';
      article.innerHTML = html;
      root.appendChild(article);
    }
    for (var p = 0; p < 4; p++) {
      (function (index) {
        var device = $('device-' + index);
        if (device) {
          device.onchange = function () {
            state.ports[index].source = device.value;
            state.custom = true;
            writeStore('n64.custom', true);
            writeStore('n64.ports', state.ports);
            scheduleMappingSync();
          };
        }
        var strength = $('strength-' + index);
        if (strength) {
          strength.oninput = function () {
            var value = Math.max(1, Math.min(85, parseInt(strength.value, 10) || 80));
            state.ports[index].strength = value;
            $('strength-value-' + index).textContent = String(value);
            state.custom = true;
            writeStore('n64.custom', true);
            writeStore('n64.ports', state.ports);
            scheduleMappingSync();
          };
        }
        var deadzone = $('deadzone-' + index);
        if (deadzone) {
          deadzone.oninput = function () {
            var value = Math.max(0, Math.min(50, parseInt(deadzone.value, 10) || 0));
            state.ports[index].deadzone = value;
            $('deadzone-value-' + index).textContent = String(value);
            state.custom = true;
            writeStore('n64.custom', true);
            writeStore('n64.ports', state.ports);
            scheduleMappingSync();
          };
        }
      })(p);
    }
    updatePhonesUI();
  }

  function scheduleMappingSync() {
    if (!state.status.active) return;
    if (state.mappingTimer) window.clearTimeout(state.mappingTimer);
    state.mappingTimer = window.setTimeout(function () {
      state.mappingTimer = null;
      request('POST', '/api/session/mapping', { ports: state.ports }).then(function () {}, function (error) {
        notice(friendlyError(error));
      });
    }, 150);
  }

  function setImageSource(element, source) {
    if (!element) return;
    if (source) {
      if (element.getAttribute('src') !== source) element.src = source;
      setHidden(element, false);
    } else {
      if (element.hasAttribute('src')) element.removeAttribute('src');
      setHidden(element, true);
    }
  }

  function updatePhonesUI() {
    var phones = state.phones;
    var connected = phones.connected || [];
    setHidden($('inicio-phone'), !!connected[0]);
    setHidden($('j1-connected'), !connected[0]);
    setImageSource($('qr-j1'), phones.qr && phones.qr[0]);
    var heroText;
    if (state.phoneError) heroText = state.phoneError;
    else if (phones.running && !(phones.qr && phones.qr[0])) heroText = 'Preparando invitaciones de Controller…';
    else heroText = 'Conecta tu celular a la misma red que la TV.';
    setText($('hero-text'), heroText);
    setHidden($('retry-phones'), !state.phoneError);
    setText($('players-error'), state.phoneError || '');
    setText($('toggle-phones'), phones.running ? 'Desconectar celulares' : 'Conectar celulares');
    for (var n = 0; n < 4; n++) {
      setText($('phone-status-' + n), 'Celular ' + (n + 1) + ' · ' + (connected[n] ? 'Conectado' : 'Disponible'));
      setImageSource($('qr-player-' + n), phones.qr && phones.qr[n]);
      setValue($('device-' + n), state.ports[n].source);
      setValue($('strength-' + n), String(state.ports[n].strength));
      setValue($('deadzone-' + n), String(state.ports[n].deadzone));
      setText($('strength-value-' + n), String(state.ports[n].strength));
      setText($('deadzone-value-' + n), String(state.ports[n].deadzone));
    }
  }

  function phonesUiChanged(previous, next, previousError) {
    if (state.phoneError !== previousError) return true;
    if (previous.running !== next.running || previous.address !== next.address) return true;
    for (var i = 0; i < 4; i++) {
      if (previous.connected[i] !== next.connected[i]) return true;
      if ((previous.qr && previous.qr[i] || '') !== (next.qr && next.qr[i] || '')) return true;
    }
    return false;
  }

  function updatePhones(snapshot, fromSse) {
    if (!snapshot || typeof snapshot !== 'object') return;
    var prev = state.phones;
    var previousError = state.phoneError;
    var running = snapshot.running === true;
    var next = {
      running: running,
      address: typeof snapshot.address === 'string' ? snapshot.address : prev.address,
      connected: Array.isArray(snapshot.connected) && snapshot.connected.length === 4
        ? snapshot.connected.map(Boolean) : prev.connected.slice(),
      controls: Array.isArray(snapshot.controls) && snapshot.controls.length === 4
        ? snapshot.controls.map(function (list) { return Array.isArray(list) ? list.slice() : []; })
        : prev.controls.map(function (list) { return list.slice(); }),
      qr: Array.isArray(snapshot.qr) && snapshot.qr.length === 4
        ? snapshot.qr.slice() : (running ? prev.qr.slice() : ['', '', '', '']),
      home_request: typeof snapshot.home_request === 'number' ? snapshot.home_request : prev.home_request,
      escape_request: typeof snapshot.escape_request === 'number' ? snapshot.escape_request : prev.escape_request
    };
    if (!fromSse) state.phoneError = '';
    if (next.running && !prev.running) state.phoneError = '';
    if (!running) next.qr = ['', '', '', ''];
    if (prev.running && !next.running && fromSse) {
      state.phoneError = 'Se perdió la conexión con Controller.';
    }
    var uiChanged = phonesUiChanged(prev, next, previousError);
    state.phones = next;

    if (next.connected[0] && !prev.connected[0]) {
      state.phoneWaitRelease = true;
      if (!state.custom && state.ports[0].source !== 'phone0') {
        state.ports[0].source = 'phone0';
        writeStore('n64.ports', state.ports);
        scheduleMappingSync();
      }
      if (state.view === 'inicio') window.setTimeout(focusCurrentView, 0);
    }

    if (uiChanged) updatePhonesUI();

    var homeRequested = false;
    if (next.running && state.lastHomeRequest !== null && next.home_request > state.lastHomeRequest) {
      homeRequested = true;
    }
    state.lastHomeRequest = next.running ? next.home_request : null;
    if (homeRequested) handlePhoneHome();

    var escapeRequested = false;
    if (next.running && state.lastEscapeRequest !== null && next.escape_request > state.lastEscapeRequest) {
      escapeRequested = true;
    }
    state.lastEscapeRequest = next.running ? next.escape_request : null;
    if (escapeRequested) handlePhoneEscape();

    var held = next.controls[0] || [];
    var before = prev.controls[0] || [];
    var isPlaying = !!(state.status.active && !state.status.paused && !state.away);
    if (next.connected[0] && !state.phoneWaitRelease) {
      if (held.indexOf('Start') >= 0 && held.indexOf('Select') >= 0 && isPlaying) {
        state.phoneWaitRelease = true;
        setPaused(true);
      } else if (!isPlaying) {
        var directions = [
          ['up', 'ArrowUp'], ['down', 'ArrowDown'], ['left', 'ArrowLeft'], ['right', 'ArrowRight']
        ];
        var handled = false;
        for (var d = 0; d < directions.length; d++) {
          if (held.indexOf(directions[d][0]) >= 0 && before.indexOf(directions[d][0]) < 0) {
            moveFocus(directions[d][1]);
            handled = true;
            break;
          }
        }
        if (!handled) {
          if (held.indexOf('A') >= 0 && before.indexOf('A') < 0) {
            activateFocused();
          } else if (held.indexOf('B') >= 0 && before.indexOf('B') < 0) {
            goBack();
          }
        }
      }
    }
    if (held.length === 0) state.phoneWaitRelease = false;
  }

  function startPhones() {
    state.phoneError = '';
    updatePhonesUI();
    return request('POST', '/api/phones', undefined).then(function (snapshot) {
      updatePhones(snapshot, false);
    }, function (error) {
      state.phoneError = friendlyError(error);
      updatePhonesUI();
    });
  }

  function togglePhones() {
    if (state.phones.running) {
      request('DELETE', '/api/phones', undefined).then(function () {
        state.phones = offlinePhones();
        state.phoneError = '';
        state.lastHomeRequest = null;
        state.lastEscapeRequest = null;
        updatePhonesUI();
      }, function (error) {
        state.phoneError = friendlyError(error);
        updatePhonesUI();
      });
    } else {
      startPhones();
    }
  }

  function handlePhoneHome() {
    try {
      if (document.exitFullscreen) document.exitFullscreen();
      else if (document.webkitExitFullscreen) document.webkitExitFullscreen();
    } catch (error) {}
    if (state.status.active) {
      state.away = true;
      state.view = 'inicio';
      updatePlayingFlag();
      state.held = {};
      renderStatusUi();
      renderInicioShelves();
      updatePhonesUI();
      window.setTimeout(focusCurrentView, 0);
      if (!state.status.paused) setPaused(true);
    } else {
      closeModal();
      state.view = 'inicio';
      renderStatusUi();
      renderInicioShelves();
      window.setTimeout(focusCurrentView, 0);
    }
  }

  function handlePhoneEscape() {
    if (state.status.active && !state.status.paused) setPaused(true);
  }

  function connectInputEvents() {
    if (!window.EventSource) return;
    try {
      var events = new EventSource('/api/inputs');
      events.onmessage = function (event) {
        var data;
        try { data = JSON.parse(event.data); } catch (error) { return; }
        updatePhones(data, true);
      };
      events.onerror = function () {
        if (state.phones.running) {
          state.phoneError = 'Canal de mandos interrumpido. Reconectando…';
          updatePhonesUI();
        }
      };
      events.onopen = function () {
        if (state.phones.running && state.phoneError === 'Canal de mandos interrumpido. Reconectando…') {
          state.phoneError = '';
          updatePhonesUI();
        }
      };
      state.inputEvents = events;
    } catch (error) {}
  }

  function connectCatalogEvents() {
    if (!window.EventSource) return;
    try {
      var events = new EventSource('/api/catalog-events');
      events.onmessage = function () { loadGames(false, false); };
      state.catalogEvents = events;
    } catch (error) {}
  }

  function uploadFiles(files) {
    if (!files || !files.length || state.busy) return;
    var list = [];
    for (var i = 0; i < files.length; i++) list.push(files[i]);
    state.busy = true;
    var added = 0;
    var duplicates = 0;
    var failed = [];
    function next(index) {
      if (index >= list.length) {
        state.busy = false;
        var suffix = failed.length ? ' · Error en ' + failed.join(', ') : '';
        notice('Importados ' + added + ' · Duplicados ' + duplicates + suffix);
        loadGames(false, false);
        return;
      }
      var file = list[index];
      var name = file.name || 'archivo';
      notice('Importando ' + name + '…');
      var archive = /\.zip$/i.test(name);
      var route = (archive ? '/api/import-archive/' : '/api/import/') + encodeURIComponent(name);
      fetch(route, {
        method: 'POST',
        headers: { 'Content-Type': 'application/octet-stream' },
        body: file
      }).then(function (response) {
        return response.text().then(function (text) { return { ok: response.ok, text: text }; });
      }).then(function (result) {
        if (!result.ok) {
          failed.push(name);
        } else {
          var data = {};
          try { data = result.text ? JSON.parse(result.text) : {}; } catch (error) { data = {}; }
          if (Array.isArray(data.imported)) {
            added += data.imported.length;
            duplicates += Array.isArray(data.duplicates) ? data.duplicates.length : 0;
            if (Array.isArray(data.failed)) {
              for (var f = 0; f < data.failed.length; f++) {
                failed.push((data.failed[f] && data.failed[f].name) || name);
              }
            }
          } else if (data.duplicate === true) {
            duplicates += 1;
          } else {
            added += 1;
          }
        }
        next(index + 1);
      }, function () {
        failed.push(name);
        next(index + 1);
      });
    }
    next(0);
  }

  /* ---------- Modales: importar juegos y buscar ---------- */

  function openModal(kind) {
    state.modalReturnFocus = document.activeElement;
    state.modal = kind;
    var box = $('modal-box');
    var overlay = $('modal-overlay');
    if (kind === 'import') {
      box.innerHTML = '<h2 id="modal-title">Importar juegos</h2>' +
        '<img class="pair-qr" alt="QR de carga móvil" src="/api/import-qr">' +
        '<p>Escanea para elegir archivos en tu celular. La TV actualizará la biblioteca al terminar la importación.</p>' +
        '<p>Para importar muchos juegos o discos PS1 CUE/BIN/M3U, sube un único archivo .zip. PlayStation 1 necesita tu propia BIOS (scph5501.bin, scph5500.bin o scph5502.bin) en la carpeta bios/ del servidor.</p>' +
        '<label>Archivos para subir <input type="file" id="import-files" multiple></label>' +
        '<div class="row"><button type="button" id="modal-upload">Subir archivos</button>' +
        '<button type="button" id="modal-done" class="primary">Listo</button></div>';
      $('modal-done').onclick = function () { closeModal(); };
      $('modal-upload').onclick = function () {
        var picker = $('import-files');
        if (picker && picker.files) uploadFiles(picker.files);
      };
      overlay.hidden = false;
      focusElement($('modal-done'));
    } else if (kind === 'search') {
      box.innerHTML = '<h2 id="modal-title">Buscar por nombre</h2>' +
        '<p id="search-query" class="search-query"></p>' +
        '<div id="search-keyboard" class="keyboard"></div>' +
        '<div class="row"><button type="button" id="search-space">Espacio</button>' +
        '<button type="button" id="search-back">Borrar</button>' +
        '<button type="button" id="search-done" class="primary">Listo</button></div>';
      var letters = 'ABCDEFGHIJKLMNÑOPQRSTUVWXYZ0123456789';
      var keyboard = $('search-keyboard');
      for (var i = 0; i < letters.length; i++) {
        (function (character) {
          var key = document.createElement('button');
          key.type = 'button';
          key.textContent = character;
          key.setAttribute('data-letter', character);
          key.onclick = function () {
            state.query += character;
            onSearchChanged();
          };
          keyboard.appendChild(key);
        })(letters.charAt(i));
      }
      $('search-space').onclick = function () {
        state.query += ' ';
        onSearchChanged();
      };
      $('search-back').onclick = function () {
        state.query = state.query.slice(0, -1);
        onSearchChanged();
      };
      $('search-done').onclick = function () { closeModal(); };
      overlay.hidden = false;
      onSearchChanged();
      var first = keyboard.querySelector('button');
      if (first) focusElement(first);
    }
  }

  function closeModal() {
    if (!state.modal) return;
    state.modal = null;
    var overlay = $('modal-overlay');
    var box = $('modal-box');
    if (overlay) overlay.hidden = true;
    if (box) box.innerHTML = '';
    var target = state.modalReturnFocus;
    state.modalReturnFocus = null;
    if (target && document.body.contains(target) && (!target.closest || !target.closest('[hidden]'))) {
      focusElement(target);
    } else {
      focusCurrentView();
    }
  }

  /* ---------- Entrada de teclado, mando y celular ---------- */

  function eventCode(event) {
    if (event.code) return event.code;
    var key = event.key || '';
    if (key === ' ' || key === 'Spacebar') return 'Space';
    if (key.length === 1) {
      var upper = key.toUpperCase();
      if (upper >= 'A' && upper <= 'Z') return 'Key' + upper;
    }
    return key;
  }

  function zeroInput() {
    return { buttons: 0, x: 0, y: 0, rx: 0, ry: 0 };
  }

  function clampStrength(port) {
    var value = port && typeof port.strength === 'number' ? Math.round(port.strength) : 80;
    return Math.max(1, Math.min(85, value));
  }

  function deadzoneFraction(port) {
    var value = port && typeof port.deadzone === 'number' ? Math.round(port.deadzone) : 5;
    return Math.max(0, Math.min(99, value)) / 100;
  }

  function keyboardInput(port) {
    if (state.layout === 'n64') {
      var strength = clampStrength(port);
      var held = function (index) {
        var code = KEYS[index];
        return !!(code && state.held[code]);
      };
      var buttons = 0;
      for (var i = 0; i < 14; i++) {
        if (held(i)) buttons |= (1 << i);
      }
      var x = ((held(14) ? 1 : 0) - (held(15) ? 1 : 0)) * strength;
      var y = ((held(17) ? 1 : 0) - (held(16) ? 1 : 0)) * strength;
      var length = Math.sqrt(x * x + y * y);
      var scale = length > 0 ? Math.min(70 * Math.SQRT2 / length, 1) : 1;
      return {
        buttons: buttons & 0xffff,
        x: Math.round(x * scale),
        y: Math.round(y * scale),
        rx: 0,
        ry: 0
      };
    }
    var retroButtons = 0;
    for (var code in RETRO_KEYS) {
      if (Object.prototype.hasOwnProperty.call(RETRO_KEYS, code) && state.held[code]) {
        retroButtons |= (1 << RETRO_KEYS[code]);
      }
    }
    return { buttons: retroButtons & 0xffff, x: 0, y: 0, rx: 0, ry: 0 };
  }

  function padAt(pads, index) {
    if (!pads) return null;
    for (var i = 0; i < pads.length; i++) {
      var candidate = pads[i];
      if (candidate && candidate.index === index && candidate.connected !== false &&
          candidate.buttons && candidate.buttons.length) {
        return candidate;
      }
    }
    var direct = pads[index];
    if (direct && direct.connected !== false && direct.buttons && direct.buttons.length &&
        (direct.index === undefined || direct.index === index)) {
      return direct;
    }
    return null;
  }

  function gamepadInput(port, pad) {
    if (!pad || !pad.buttons) return zeroInput();
    var buttons = pad.buttons;
    var axes = pad.axes || [];
    var pressed = function (index) {
      var button = buttons[index];
      return !!(button && (button.pressed || button.value > 0.5));
    };
    var axis = function (index) {
      var value = axes[index];
      return typeof value === 'number' ? Math.max(-1, Math.min(1, value)) : 0;
    };
    if (state.layout === 'n64') {
      var dz = deadzoneFraction(port);
      var ax = axis(0);
      var ay = -axis(1);
      var length = Math.sqrt(ax * ax + ay * ay);
      var scale = length > dz ? 85 * (length - dz) / (length * (1 - dz)) : 0;
      var x = ax * scale;
      var y = ay * scale;
      var bits = 0;
      for (var bit = 0; bit < 14; bit++) {
        var on = pressed(GAMEPAD[bit]);
        if (!on && bit === 8) on = axis(2) > 0.5;
        if (!on && bit === 9) on = axis(2) < -0.5;
        if (!on && bit === 10) on = axis(3) > 0.5;
        if (!on && bit === 11) on = axis(3) < -0.5;
        if (on) bits |= (1 << bit);
      }
      var magnitude = Math.sqrt(x * x + y * y);
      var packScale = magnitude > 0 ? Math.min(70 * Math.SQRT2 / magnitude, 1) : 1;
      return {
        buttons: bits & 0xffff,
        x: Math.round(x * packScale),
        y: Math.round(y * packScale),
        rx: 0,
        ry: 0
      };
    }
    var dual = state.layout === 'dual-analog';
    var retroBits = 0;
    for (var retroBit = 0; retroBit < 16; retroBit++) {
      var active = pressed(RETRO_GAMEPAD[retroBit]);
      if (!active && dual && retroBit === 12) active = axis(5) > 0.5;
      if (!active && dual && retroBit === 13) active = axis(4) > 0.5;
      if (active) retroBits |= (1 << retroBit);
    }
    var result = { buttons: retroBits & 0xffff, x: 0, y: 0, rx: 0, ry: 0 };
    if (dual) {
      var deadzone = deadzoneFraction(port);
      var stick = function (xi, yi) {
        var sx = axis(xi);
        var sy = axis(yi);
        var len = Math.sqrt(sx * sx + sy * sy);
        if (len <= deadzone || len === 0) return [0, 0];
        var amount = 100 * (len - deadzone) / (len * (1 - deadzone));
        return [
          Math.max(-100, Math.min(100, Math.round(sx / len * amount))),
          Math.max(-100, Math.min(100, Math.round(sy / len * amount)))
        ];
      };
      var left = stick(0, 1);
      var right = stick(2, 3);
      result.x = left[0];
      result.y = left[1];
      result.rx = right[0];
      result.ry = right[1];
    }
    return result;
  }

  function localInputs() {
    var pads = null;
    if (navigator.getGamepads) {
      try { pads = navigator.getGamepads(); } catch (error) { pads = null; }
    }
    var words = [0, 0, 0, 0];
    var right = [0, 0, 0, 0];
    var active = false;
    for (var i = 0; i < 4; i++) {
      var port = state.ports[i] || defaultPorts()[i];
      var input = zeroInput();
      if (port.source === 'keyboard') {
        input = keyboardInput(port);
      } else if (port.source && port.source.indexOf('pad') === 0) {
        var padIndex = parseInt(port.source.slice(3), 10);
        if (pads && isFinite(padIndex) && padIndex >= 0) {
          var pad = padAt(pads, padIndex);
          if (pad) input = gamepadInput(port, pad);
        }
      }
      if (input.buttons !== 0 || input.x !== 0 || input.y !== 0 ||
          input.rx !== 0 || input.ry !== 0) {
        active = true;
      }
      words[i] = ((input.buttons & 0xffff) |
        ((input.x & 0xff) << 16) |
        ((input.y & 0xff) << 24)) >>> 0;
      right[i] = (((input.rx & 0xff)) | ((input.ry & 0xff) << 8)) & 0xffff;
    }
    return { words: words, right: right, active: active };
  }

  function sendInputWords(words, right) {
    var ws = state.ws;
    if (!ws || ws.readyState !== 1) return false;
    if (ws.bufferedAmount && ws.bufferedAmount > 1024) return false;
    // Four RetroPad words plus right-stick bytes for each player.
    var buffer = new ArrayBuffer(24);
    var view = new DataView(buffer);
    for (var i = 0; i < 4; i++) {
      view.setUint32(i * 4, words[i] >>> 0, true);
      view.setUint16(16 + i * 2, right[i] & 0xffff, true);
    }
    try {
      ws.send(buffer);
      return true;
    } catch (error) {
      return false;
    }
  }

  function sendInputNow(force) {
    if (!state.playing) return;
    var local = localInputs();
    if (state.awaitRelease) {
      if (!local.active) {
        state.awaitRelease = false;
      } else {
        local.words = [0, 0, 0, 0];
        local.right = [0, 0, 0, 0];
      }
    }
    var now = window.performance && window.performance.now ? window.performance.now() : Date.now();
    var changed = !!force || now - state.lastInputAt >= 250;
    if (!changed) {
      for (var i = 0; i < 4; i++) {
        if (local.words[i] !== state.lastInput[i] || local.right[i] !== state.lastRight[i]) {
          changed = true;
          break;
        }
      }
    }
    if (changed && sendInputWords(local.words, local.right)) {
      state.lastInput = local.words.slice();
      state.lastRight = local.right.slice();
      state.lastInputAt = now;
    }
  }

  function inputTick() {
    sendInputNow(false);
    if (window.requestAnimationFrame) {
      window.requestAnimationFrame(inputTick);
    } else {
      window.setTimeout(inputTick, 16);
    }
  }

  function isField(target) {
    if (!target) return false;
    var tag = target.tagName;
    return tag === 'INPUT' || tag === 'SELECT' || tag === 'TEXTAREA';
  }

  function onKeyDown(event) {
    var key = event.key || '';
    var code = eventCode(event);
    var field = isField(event.target);
    var active = !!state.status.active;
    var away = !!state.away;
    var showStage = active && !away;
    var paused = active && !!state.status.paused;

    if (state.modal === 'search' && !field) {
      if (key === 'Escape' || key === 'GoBack' || key === 'BrowserBack' || key === 'ContextMenu') {
        event.preventDefault();
        if (!event.repeat) closeModal();
        return;
      }
      if (key === 'Backspace') {
        event.preventDefault();
        if (!event.repeat) {
          state.query = state.query.slice(0, -1);
          onSearchChanged();
        }
        return;
      }
      if (key.length === 1 && /^[a-zA-Z0-9ñÑ ]$/.test(key)) {
        event.preventDefault();
        if (!event.repeat) {
          state.query += key.toUpperCase();
          onSearchChanged();
        }
        return;
      }
    }

    var back = key === 'Escape' || key === 'Backspace' || key === 'GoBack' ||
      key === 'BrowserBack' || key === 'ContextMenu';
    if (back && !field) {
      event.preventDefault();
      if (event.repeat) return;
      goBack();
      return;
    }
    if (state.modal) {
      if (!field && (key === 'ArrowLeft' || key === 'ArrowRight' || key === 'ArrowUp' || key === 'ArrowDown')) {
        event.preventDefault();
        if (!event.repeat) moveFocus(key);
      }
      return;
    }
    if (!showStage) {
      if (!field && (key === 'ArrowLeft' || key === 'ArrowRight' || key === 'ArrowUp' || key === 'ArrowDown')) {
        event.preventDefault();
        if (!event.repeat) moveFocus(key);
      }
      return;
    }
    if (paused) {
      if (!field && (key === 'ArrowLeft' || key === 'ArrowRight' || key === 'ArrowUp' || key === 'ArrowDown')) {
        event.preventDefault();
        if (!event.repeat) moveFocus(key);
      }
      return;
    }
    if (field) return;
    if (GAME_KEYS[code] || key === ' ') {
      event.preventDefault();
      if (event.repeat) return;
      if (!state.held[code]) {
        state.held[code] = true;
        sendInputNow(true);
      }
    }
  }

  function onKeyUp(event) {
    var code = eventCode(event);
    if (state.held[code]) {
      delete state.held[code];
      if (state.playing) {
        event.preventDefault();
        sendInputNow(true);
      }
    }
  }

  function onBlur() {
    state.held = {};
    if (state.playing) {
      state.awaitRelease = true;
      var now = window.performance && window.performance.now ? window.performance.now() : Date.now();
      if (sendInputWords([0, 0, 0, 0], [0, 0, 0, 0])) {
        state.lastInput = [0, 0, 0, 0];
        state.lastRight = [0, 0, 0, 0];
        state.lastInputAt = now;
      }
    }
  }

  /* ---------- Inicialización ---------- */

  function loadStoredState() {
    state.favorites = sanitizeIds(readStore('favorites', []));
    state.recent = sanitizeIds(readStore('recent', []));
    var savedPorts = sanitizePorts(readStore('n64.ports', null));
    state.ports = savedPorts || defaultPorts();
    var savedCustom = readStore('n64.custom', null);
    state.custom = savedCustom === true || (savedPorts !== null && !samePorts(savedPorts, defaultPorts()));
    var savedVolume = readStore('volume', 0.75);
    if (typeof savedVolume === 'number' && savedVolume >= 0 && savedVolume <= 1) {
      state.volume = savedVolume;
    }
    audio.setVolume(state.volume);
  }

  function refreshSession() {
    request('GET', '/api/session').then(function (status) {
      if (status && typeof status === 'object') applyStatus(status);
    }, function () {});
  }

  function bind() {
    $('nav-inicio').onclick = function () { setView('inicio'); };
    $('nav-library').onclick = function () { setView('library'); };
    $('nav-players').onclick = function () { setView('players'); };
    $('nav-settings').onclick = function () { setView('settings'); };
    $('nav-game').onclick = returnToGame;
    $('refresh-games').onclick = function () { loadGames(true, true); };
    $('refresh-covers').onclick = function () {
      notice('Buscando portadas…');
      request('POST', '/api/covers/refresh', undefined).then(function () {}, function (error) {
        notice(friendlyError(error));
      });
    };
    $('open-search').onclick = function () { openModal('search'); };
    $('import-games').onclick = function () { openModal('import'); };
    $('import-games-main').onclick = function () { openModal('import'); };
    $('filter').onchange = function () {
      state.filter = $('filter').value;
      renderGames();
    };
    $('retry-phones').onclick = startPhones;
    $('toggle-phones').onclick = togglePhones;
    var backendButtons = document.querySelectorAll('#backend-options button');
    for (var i = 0; i < backendButtons.length; i++) {
      (function (button) {
        button.onclick = function () { selectBackend(button.getAttribute('data-backend')); };
      })(backendButtons[i]);
    }
    $('volume-range').oninput = function () { setVolume($('volume-range').value, true); };
    $('pause-volume').oninput = function () { setVolume($('pause-volume').value, true); };
    var slotButtons = document.querySelectorAll('#slot-options button');
    for (var j = 0; j < slotButtons.length; j++) {
      (function (button) {
        button.onclick = function () {
          state.slot = parseInt(button.getAttribute('data-slot'), 10) || 1;
          renderSlotButtons();
        };
      })(slotButtons[j]);
    }
    $('pause-button').onclick = function () { setPaused(true); };
    $('resume-button').onclick = function () { setPaused(false); };
    $('save-battery-button').onclick = saveBattery;
    $('audio-button').onclick = activateAudio;
    $('fullscreen-button').onclick = toggleFullscreen;
    $('save-state-button').onclick = function () { saveState('save'); };
    $('load-state-button').onclick = function () { saveState('load'); };
    $('disc-prev').onclick = function () {
      if ((state.status.disc_index || 0) > 0) swapDisc((state.status.disc_index || 0) - 1);
    };
    $('disc-next').onclick = function () {
      if ((state.status.disc_index || 0) + 1 < (state.status.disc_count || 0)) {
        swapDisc((state.status.disc_index || 0) + 1);
      }
    };
    $('stop-button').onclick = stopGame;
    $('modal-overlay').onclick = function (event) {
      if (event.target === $('modal-overlay')) closeModal();
    };
    window.addEventListener('keydown', onKeyDown);
    window.addEventListener('keyup', onKeyUp);
    window.addEventListener('blur', onBlur);
    document.addEventListener('visibilitychange', function () {
      if (document.hidden) onBlur();
    });
    var stage = $('game-stage');
    if (stage) {
      stage.addEventListener('click', function (event) {
        if (event.target === stage) blurFocus();
      });
    }
  }

  function init() {
    loadStoredState();
    buildPlayers();
    bind();
    renderSettings();
    renderSlotButtons();
    updateVolumeUi();
    updateSearchButton();
    updatePhonesUI();
    renderStatusUi();
    updateConnection();
    loadSettings();
    loadGames(false, false).then(function () {
      renderInicioShelves();
      window.setTimeout(focusCurrentView, 0);
    });
    refreshSession();
    connectSocket();
    connectInputEvents();
    connectCatalogEvents();
    startPhones();
    window.setTimeout(inputTick, 30);
  }

  if (document.readyState === 'loading') {
    document.addEventListener('DOMContentLoaded', init);
  } else {
    init();
  }
})();
