const lastModified = new Date(document.lastModified);
 
  const formattedDate = lastModified.toLocaleString('en-US', {
    year: 'numeric',
    month: 'long',
    day: 'numeric',
    hour: '2-digit',
    minute: '2-digit'
  });

  document.getElementById("lastUpdated").innerHTML += formattedDate;
  // Use textContent instead of innerHTML to avoid accidental markup concatenation
  const lastUpdatedEl = document.getElementById("lastUpdated");
  if (lastUpdatedEl) lastUpdatedEl.textContent = formattedDate;
  function startTime() {
  const today = new Date();
  let h = today.getHours();
  let m = today.getMinutes();
  let s = today.getSeconds();
  m = checkTime(m);
  s = checkTime(s);
    // show a human-friendly time string
    const clockEl = document.getElementById('txt');
    if (clockEl) clockEl.textContent = today.toLocaleTimeString();
  setTimeout(startTime, 1000);
}

function checkTime(i) {
  if (i < 10) {i = "0" + i};  // add zero in front of numbers < 10
  return i;
}


document.addEventListener('DOMContentLoaded', function(){
  const navLinks = document.querySelectorAll('nav a, .nav-link');
  const sections = document.querySelectorAll('section[id]');

  function clearActive() {
    navLinks.forEach(l => {
      l.classList.remove('active');
      l.removeAttribute('aria-current');
      l.style.fontWeight = '';
    });
  }

  const observerOptions = { root: null, rootMargin: '-40% 0px -40% 0px', threshold: 0.01 };

  const observer = new IntersectionObserver((entries) => {
    entries.forEach(entry => {
      if (entry.isIntersecting) {
        const id = entry.target.getAttribute('id');
        const activeLink = document.querySelector(`nav a[href="#${id}"], .nav-link[href="#${id}"]`);
        if (activeLink) {
          clearActive();
          activeLink.classList.add('active');
          activeLink.setAttribute('aria-current', 'true');
          activeLink.style.fontWeight = '600';
        }
      }
    });
  }, observerOptions);

  sections.forEach(s => observer.observe(s));

  // When a nav link is clicked, set it active immediately (helps when clicking links)
  navLinks.forEach(link => {
    link.addEventListener('click', () => {
      clearActive();
      link.classList.add('active');
      link.setAttribute('aria-current','true');
      link.style.fontWeight = '600';
    });
  });
});