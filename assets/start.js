import init from "./frontend.js";
import * as navigation from "./navigation.js";
window.stationNavigation = navigation;
const loading = document.getElementById("loading");
init().then(() => loading.remove()).catch(error => {
  loading.textContent = "No se pudo iniciar Game-Station. " + error + " ";
  const fallback = document.createElement("a");
  fallback.href = "/basico";
  fallback.textContent = "Abrir cliente ligero para TV";
  loading.appendChild(fallback);
});
