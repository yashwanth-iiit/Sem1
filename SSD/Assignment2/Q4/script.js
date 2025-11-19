// Payoff matrix: maps humanChoice -> computerChoice -> [humanPayoff, computerPayoff]
const payoffs = {
  // human = red: computer red => (-1,-1), computer green => (0,3)
  red: { red: [-1,-1], green: [0,3] },
  // human = green: computer red => (3,0), computer green => (-5,-5)
  green: { red: [3,0], green: [-5,-5] }
};

// Operational mode: either 'responsive' (opposite) or 'random' (click-advance)
let mode = 'responsive';

// Placeholder / legacy timer variable (not used in click-advance)
let randomTimer = null;

// setLights: update the DOM lights (add/remove 'active' classes)
function setLights(humanChoice, computerChoice){
  // remove 'active' class from all four light elements
  ['light1-red','light1-green','light2-red','light2-green'].forEach(id => {
    const el = document.getElementById(id); // get element by id
    if(el) el.classList.remove('active');   // remove active if present
  });
  // set the appropriate human light active
  if(humanChoice === 'red') document.getElementById('light1-red').classList.add('active');
  if(humanChoice === 'green') document.getElementById('light1-green').classList.add('active');
  // set the appropriate computer light active
  if(computerChoice === 'red') document.getElementById('light2-red').classList.add('active');
  if(computerChoice === 'green') document.getElementById('light2-green').classList.add('active');
}

// highlightTable: clear previous highlights and highlight the matching table cell
function highlightTable(humanChoice, computerChoice){
  // remove highlight from all td cells in payoff table
  document.querySelectorAll('#payoff-table td').forEach(td => td.classList.remove('highlight'));
  // find the specific td with matching data attributes
  const cell = document.querySelector(`#payoff-table td[data-human="${humanChoice}"][data-computer="${computerChoice}"]`);
  if(cell) cell.classList.add('highlight'); // add highlight class if found
}

// opposite: return the opposite colour for responsive mode
function opposite(choice){
  return choice === 'red' ? 'green' : 'red';
}

// showResult: used in responsive mode when human clicks a button
function showResult(humanChoice){
  // ignore human clicks while in random mode
  if(mode === 'random') return;
  // in responsive mode, computer picks the opposite of human
  const comp = opposite(humanChoice);
  // update the visual lights and table highlight
  setLights(humanChoice, comp);
  highlightTable(humanChoice, comp);
  // prepare and show textual result in the result div
  const res = document.getElementById('result');
  const tuple = payoffs[humanChoice][comp]; // [humanPay, compPay]
  const nash = isNash(humanChoice, comp);    // check Nash equilibrium property
  // write result and a small explanation about Nash
  res.innerHTML = `Computer chose <b>${comp}</b>. Payoffs: (Human ${tuple[0]}, Computer ${tuple[1]})<br>` +
    (nash ? '<span class="reason">This is a Nash equilibrium: neither player can improve by deviating.</span>' : '<span class="reason">Not a Nash equilibrium.</span>');
}

// isNash: determine if no player can unilaterally improve their payoff
function isNash(humanChoice, computerChoice){
  // payoff values at the chosen pair
  const humanPay = payoffs[humanChoice][computerChoice][0];
  const compPay = payoffs[humanChoice][computerChoice][1];

  // compute the best payoff human could get if computerChoice stays fixed
  let humanBestPay = -Infinity;
  for(const h of Object.keys(payoffs)){
    const p = payoffs[h][computerChoice][0]; // human's payoff if switching to h
    if(p > humanBestPay) humanBestPay = p;
  }

  // compute the best payoff computer could get if humanChoice stays fixed
  let compBestPay = -Infinity;
  for(const c of Object.keys(payoffs[humanChoice])){
    const p = payoffs[humanChoice][c][1]; // computer's payoff if switching to c
    if(p > compBestPay) compBestPay = p;
  }

  // it's a Nash equilibrium if both players are already at their best responses
  return humanPay === humanBestPay && compPay === compBestPay;
}

// Random mode sequence (click-advance) definitions
const randomSeq = [ ['red','red'], ['red','green'], ['green','red'], ['green','green'] ];
let randomIndex = 0; // current index in the sequence

// startRandomMode: initialize random mode by showing the first state
function startRandomMode(){
  randomIndex = 0;                      // reset to first element
  const [h,c] = randomSeq[randomIndex]; // destructure human/computer choices
  setLights(h,c);                       // update lights
  highlightTable(h,c);                  // update table highlight
  const tuple = payoffs[h][c];          // get payoffs
  const res = document.getElementById('result');
  const nash = isNash(h,c);             // check Nash
  // display the state and Nash info
  res.innerHTML = `Showing <b>${h}</b> / <b>${c}</b>. Payoffs: (Human ${tuple[0]}, Computer ${tuple[1]})<br>` +
    (nash ? '<span class="reason">Nash equilibrium<br>Neither can improve by changing their strategy</span>' : '<span class="reason">Not a Nash equilibrium<br>Both lose when they chose similar strategy</span>');
}

// advanceRandom: move to the next state in sequence and update UI
function advanceRandom(){
  randomIndex = (randomIndex + 1) % randomSeq.length; // increment index with wrap
  const [h,c] = randomSeq[randomIndex];               // get new pair
  setLights(h,c);                                     // lights
  highlightTable(h,c);                                // table highlight
  const tuple = payoffs[h][c];                        // payoffs
  const res = document.getElementById('result');
  const nash = isNash(h,c);                           // Nash check
  // update result area with new state info
  res.innerHTML = `Showing <b>${h}</b> / <b>${c}</b>. Payoffs: (Human ${tuple[0]}, Computer ${tuple[1]})<br>` +
    (nash ? '<span class="reason">Nash equilibrium<br>Neither can improve by changing their strategy</span>' : '<span class="reason">Not a Nash equilibrium<br>Both lose when they chose similar strategy</span>');
}

// stopRandomMode: placeholder for symmetry with prior design (no timers here)
function stopRandomMode(){
  // no timers to clear in click-advance design
}

// After DOM ready, wire controls to handlers
document.addEventListener('DOMContentLoaded', () => {
  // cache DOM elements for buttons and mode toggles
  const redBtn = document.getElementById('choose-red');
  const greenBtn = document.getElementById('choose-green');
  const modeResp = document.getElementById('mode-responsive');
  const modeRand = document.getElementById('mode-random');

  // attach click handlers for human choice buttons
  redBtn.addEventListener('click', () => showResult('red'));
  greenBtn.addEventListener('click', () => showResult('green'));

  // responsive mode button: switch mode and reset UI
  modeResp.addEventListener('click', () => {
    mode = 'responsive';
    modeResp.classList.add('active');
    modeRand.classList.remove('active');
    stopRandomMode();
    showResult('red'); // default responsive display
  });

  // random mode button: if already in random, advance; otherwise initialize
  modeRand.addEventListener('click', () => {
    if(mode === 'random'){
      advanceRandom(); // already random: advance step
      return;          // exit handler
    }
    mode = 'random';            // switch to random mode
    modeRand.classList.add('active');
    modeResp.classList.remove('active');
    startRandomMode();          // initialize view for random mode
  });

  // initial UI state: show responsive 'red'
  showResult('red');
});