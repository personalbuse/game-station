// Loaded after Controller mounts its phone UI, only on the Game-Station instance.
const options = document.querySelector('#options');
const actions = document.querySelector('#actions');
if (options && actions && document.querySelector('#board')) {
  const button = document.createElement('button');
  button.textContent = 'Volver al menú principal';
  button.hidden = true;
  actions.prepend(button);
  const notice = document.createElement('output');
  notice.setAttribute('role', 'status');
  button.after(notice);

  function homeRequest(method) {
    return fetch('/game-station/home', {
      method, cache: 'no-store',
      headers: {'X-Controller-Code': sessionStorage.getItem('puesto') || ''}
    });
  }
  async function checkSeat() {
    button.hidden = true;
    notice.textContent = '';
    if (!options.hidden) {
      try {
        button.hidden = !(await homeRequest('GET')).ok;
      } catch {
        notice.textContent = 'No se pudo conectar con Game-Station.';
      }
    }
  }
  new MutationObserver(checkSeat).observe(options, {attributes: true, attributeFilter: ['hidden']});
  button.onclick = async () => {
    button.disabled = true;
    try {
      const response = await homeRequest('POST');
      if (response.ok) document.querySelector('#back').click();
      else notice.textContent = 'No se pudo volver al inicio. Comprueba la conexión de J1.';
    } catch {
      notice.textContent = 'No se pudo conectar con Game-Station.';
    } finally {
      button.disabled = false;
    }
  };
}
