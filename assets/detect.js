(function () {
  'use strict';
  var supported = false;
  try {
    supported = typeof WebAssembly === 'object' &&
      typeof WebAssembly.Module === 'function' &&
      !!new WebAssembly.Module(new Uint8Array([0, 97, 115, 109, 1, 0, 0, 0]));
  } catch (error) {}
  if (!supported) window.location.replace('/basico');
})();
