const CONFIG = {
  SERVO_CENTER: 94,
  SERVO_RANGE: 45,
  DEADZONE: 0.10,
  SEND_INTERVAL_MS: 40,
  INVERT_MOTOR: false,
  INVERT_SERVO: false
};

const statusBadge = document.getElementById('statusBadge');
const statusText  = document.getElementById('statusText');
const mVal        = document.getElementById('mVal');
const sVal        = document.getElementById('sVal');
const joyBase     = document.getElementById('joyBase');
const joyKnob     = document.getElementById('joyKnob');
const speedLimit  = document.getElementById('speedLimit');
const limitVal    = document.getElementById('limitVal');
const ledBtn      = document.getElementById('ledBtn');
const stopBtn     = document.getElementById('stopBtn');

let ws = null;
let activePointerId = null;
let lastSendTime = 0;
let lastM = 0;
let lastS = CONFIG.SERVO_CENTER;
let ledState = false;
let maxPwm = Math.round(255 * (Number(speedLimit.value) / 100));

function connect() {
  ws = new WebSocket(`ws://${location.hostname}/ws`);

  ws.onopen = () => {
    statusBadge.classList.replace('offline', 'online');
    statusText.textContent = 'Подключено';
  };

  ws.onclose = () => {
    statusBadge.classList.replace('online', 'offline');
    statusText.textContent = 'Переподключение...';
    setTimeout(connect, 1500);
  };

  ws.onerror = () => ws.close();
}

function sendDrive(m, s, force = false) {
  m = Math.round(m);
  s = Math.round(s);

  mVal.textContent = m;
  sVal.textContent = `${s}°`;

  const now = performance.now();
  if (!force) {
    if (m === lastM && s === lastS) return;
    if (now - lastSendTime < CONFIG.SEND_INTERVAL_MS) return;
  }

  lastM = m;
  lastS = s;
  lastSendTime = now;

  if (ws && ws.readyState === WebSocket.OPEN) {
    ws.send(JSON.stringify({ cmd: 'drive', m, s }));
  }
}

function emergencyStop() {
  activePointerId = null;
  joyKnob.classList.add('returning');
  joyKnob.style.transform = 'translate(0px, 0px)';

  lastM = 0;
  lastS = CONFIG.SERVO_CENTER;
  mVal.textContent = '0';
  sVal.textContent = `${CONFIG.SERVO_CENTER}°`;

  if (ws && ws.readyState === WebSocket.OPEN) {
    ws.send(JSON.stringify({ cmd: 'stop' }));
  }
}

function applyDeadzone(val) {
  const abs = Math.abs(val);
  if (abs < CONFIG.DEADZONE) return 0;
  return Math.sign(val) * ((abs - CONFIG.DEADZONE) / (1 - CONFIG.DEADZONE));
}

function updateFromNormalized(nx, ny, force = false) {
  const x = applyDeadzone(nx) * (CONFIG.INVERT_SERVO ? -1 : 1);
  const y = applyDeadzone(ny) * (CONFIG.INVERT_MOTOR ? -1 : 1);

  const motor = y * maxPwm;
  const servo = CONFIG.SERVO_CENTER + x * CONFIG.SERVO_RANGE;
  sendDrive(motor, servo, force);
}

function handlePointerMove(clientX, clientY) {
  const rect = joyBase.getBoundingClientRect();
  const cx = rect.left + rect.width / 2;
  const cy = rect.top + rect.height / 2;
  const maxR = (rect.width - joyKnob.offsetWidth) / 2;

  let dx = clientX - cx;
  let dy = clientY - cy;
  const dist = Math.hypot(dx, dy);

  if (dist > maxR) {
    dx = (dx / dist) * maxR;
    dy = (dy / dist) * maxR;
  }

  joyKnob.style.transform = `translate(${dx}px, ${dy}px)`;
  updateFromNormalized(dx / maxR, -dy / maxR);
}

function resetJoystick() {
  activePointerId = null;
  joyKnob.classList.add('returning');
  joyKnob.style.transform = 'translate(0px, 0px)';
  updateFromNormalized(0, 0, true);
}

joyBase.addEventListener('pointerdown', (e) => {
  e.preventDefault();
  activePointerId = e.pointerId;
  joyBase.setPointerCapture(e.pointerId);
  joyKnob.classList.remove('returning');
  handlePointerMove(e.clientX, e.clientY);
});

joyBase.addEventListener('pointermove', (e) => {
  if (e.pointerId !== activePointerId) return;
  handlePointerMove(e.clientX, e.clientY);
});

joyBase.addEventListener('pointerup', (e) => {
  if (e.pointerId === activePointerId) resetJoystick();
});

joyBase.addEventListener('pointercancel', (e) => {
  if (e.pointerId === activePointerId) resetJoystick();
});

window.addEventListener('blur', emergencyStop);
document.addEventListener('visibilitychange', () => {
  if (document.hidden) emergencyStop();
});

speedLimit.addEventListener('input', () => {
  limitVal.textContent = `${speedLimit.value}%`;
  maxPwm = Math.round(255 * (Number(speedLimit.value) / 100));
});

ledBtn.addEventListener('click', () => {
  ledState = !ledState;
  ledBtn.classList.toggle('active', ledState);
  ledBtn.textContent = ledState ? 'СВЕТОДИОД: ВКЛ' : 'СВЕТОДИОД: ВЫКЛ';

  if (ws && ws.readyState === WebSocket.OPEN) {
    ws.send(JSON.stringify({ cmd: 'led', state: ledState }));
  }
});

stopBtn.addEventListener('click', emergencyStop);

connect();