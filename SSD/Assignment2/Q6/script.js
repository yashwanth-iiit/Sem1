// Q6: Event and View Tracker
// Captures click events and view events (using IntersectionObserver).

(function () {
  const logs = []; // internal log store

  function nowTs() {
    return new Date().toISOString();
  }

  function sanitizeTarget(el) {
    if (!el) return null;
    const obj = { tag: el.tagName.toLowerCase() };
    if (el.id) obj.id = el.id;
    if (el.className) obj.class = el.className;
    if (el.tagName === 'IMG' && el.src) obj.src = el.src;
    if (el.tagName === 'A' && el.href) obj.href = el.href;
    if (el.tagName === 'INPUT' || el.tagName === 'SELECT' || el.tagName === 'BUTTON') {
      obj.type = el.type || el.tagName.toLowerCase();
      if (el.value !== undefined) obj.value = el.value;
    }
    return obj;
  }

  function logEvent(eventType, el, extra) {
    const entry = {
      ts: nowTs(),
      event: eventType,
      element: sanitizeTarget(el),
      extra: extra || null
    };
    logs.push(entry);
    console.log('[Q6]', entry);
  }

  // Global click listener
  document.addEventListener('click', (e) => {
    const target = e.target;
    logEvent('click', target, { x: e.clientX, y: e.clientY });
  }, { capture: true });

  // Global input change listener (captures dropdown/select changes and inputs)
  document.addEventListener('change', (e) => {
    const t = e.target;
    logEvent('change', t, { value: t.value });
  }, { capture: true });

  // IntersectionObserver for view tracking - tracks elements with class .track-view
  const seen = new WeakSet();
  const observer = new IntersectionObserver((entries) => {
    entries.forEach(ent => {
      if (ent.isIntersecting && ent.intersectionRatio > 0.5 && !seen.has(ent.target)) {
        seen.add(ent.target);
        logEvent('view', ent.target, { intersectionRatio: ent.intersectionRatio });
      }
    });
  }, { threshold: [0.5] });

  // Observe elements marked with .track-view
  function initViewTracking() {
    document.querySelectorAll('.track-view').forEach(el => observer.observe(el));
  }

  // Optional API: dump logs
  window.Q6 = {
    dump: () => console.table(logs),
    clear: () => { logs.length = 0; console.log('[Q6] logs cleared'); },
    getLogs: () => logs.slice()
  };

  // Buttons
  document.addEventListener('DOMContentLoaded', () => {
    initViewTracking();

    const clearBtn = document.getElementById('clearLog');
    if (clearBtn) clearBtn.addEventListener('click', () => { Q6.clear(); });

    const dumpBtn = document.getElementById('dumpLog');
    if (dumpBtn) dumpBtn.addEventListener('click', () => { Q6.dump(); });
  });
})();
