let container = document.getElementById("joystick-container");
let stick = document.getElementById("joystick-stick");
let statusText = document.getElementById("status");
let sosBtn = document.getElementById("sos-btn");

let angleXText = document.getElementById("angle-x-display");
let angleYText = document.getElementById("angle-y-display");
let tempText = document.getElementById("temp-display");

let kpInput = document.getElementById("kp-input");
let kdInput = document.getElementById("kd-input");
let kiInput = document.getElementById("ki-input");
let pidSendBtn = document.getElementById("pid-send-btn");

let isDragging = false;
let lastSend = 0;

// Значения по умолчанию при загрузке страницы
kpInput.value = 0;
kdInput.value = 0;
kiInput.value = 0;

// График 
const chart = new Chart(document.getElementById("c"), {
  type: "line",
  data: {
    labels: [],
    datasets: [
      { label: "Угол X", data: [], borderColor: "#00e676", pointRadius: 0 },
      { label: "Угол Y", data: [], borderColor: "#00b0ff", pointRadius: 0 }
    ]
  },
  options: {
    animation: false,
    scales: {
      y: { min: -90, max: 90 }
    },
    responsive: true,
    maintainAspectRatio: false
  }
});

function addData(x, y) {
  if (Number.isNaN(x) || Number.isNaN(y)) return;

  chart.data.labels.push("");
  chart.data.datasets[0].data.push(x);
  chart.data.datasets[1].data.push(y);

  if (chart.data.labels.length > 40) {
    chart.data.labels.shift();
    chart.data.datasets[0].data.shift();
    chart.data.datasets[1].data.shift();
  }

  chart.update("none");
}

// ОПРОС ТЕЛЕМЕТРИИ
function pollTelemetry() {
  fetch("/getAllData")
    .then(r => r.text())
    .then(data => {
      let parts = data.split(",");

      let x = parseInt(parts[0]);
      let y = parseInt(parts[1]);
      let temp = parseInt(parts[2]);

      addData(x, y);
      
      angleXText.innerHTML = "Угол X: " + x + "&deg;";
      angleXText.style.color =
        Math.abs(x) < 25 ? "#00e676" : "#ff3d00";

      angleYText.innerHTML = "Угол Y: " + y + "&deg;";
      angleYText.style.color =
        Math.abs(y) < 25 ? "#00e676" : "#ff3d00";

      tempText.innerHTML = "Температура: " + temp + "&deg;";
      tempText.style.color =
        temp > 50 ? "#ff3d00" : "#00e676";

      statusText.innerText = "КОМАНДЫ ДОХОДЯТ";
      statusText.style.color = "#555";
    })
    .catch(() => {
      statusText.innerText = "СВЯЗЬ ПОТЕРЯНА";
      statusText.style.color = "#ff3d00";
    })
    .finally(() => {
      setTimeout(pollTelemetry, 150);
    });
}
pollTelemetry();
// PID
pidSendBtn.onclick = () => {
  let kp = kpInput.value;
  let kd = kdInput.value;
  let ki = kiInput.value;

  if (kp === "" || kd === "" || ki === "") {
    return alert("Заполните все значения!");
  }

  fetch(`/setPid?kp=${kp}&ki=${ki}&kd=${kd}`)
    .then(r => {
      if (r.ok) {
        pidSendBtn.style.background = "#00e676";
      } else {
        pidSendBtn.style.background = "#ff3d00";
      }
    })
    .catch(() => {
      pidSendBtn.style.background = "#ff3d00";
    });
};

// SOS
sosBtn.onchange = () => {
  fetch("/action?sos=" + (sosBtn.checked ? 1 : 0));
};

// ОТПРАВКА КОМАНД
function sendAction(s, t, force = false) {
  let now = Date.now();

  if (force || now - lastSend > 60) {
    fetch(`/action?speed=${s}&turn=${t}`);
    lastSend = now;
  }
}

// ДЖОЙСТИК
function move(e) {
  if (!isDragging || sosBtn.checked) {
    return;
  }

  let rect = container.getBoundingClientRect();
  let maxR = rect.width / 2;

  let x =
    (e.touches
      ? e.touches[0].clientX
      : e.clientX) - rect.left - rect.width / 2

  let y =
    (e.touches
      ? e.touches[0].clientY
      : e.clientY) - rect.top - rect.height / 2

  let dist = Math.sqrt(x * x + y * y);

  if (dist > maxR) {
    x *= maxR / dist;
    y *= maxR / dist;
  }

  stick.style.transform = `translate(${x}px, ${y}px)`;

  sendAction(
    Math.round(y / -maxR * 255),
    Math.round(x / maxR * 90 + 90)
  );
}

container.onmousedown =
  container.ontouchstart = (e) => {
    isDragging = true;
    move(e);
  };

window.onmousemove =
  window.ontouchmove = move;

window.onmouseup =
  window.ontouchend = () => {
    if (!isDragging) {
      return;
    }

    isDragging = false;

    stick.style.transform = "translate(0,0)";

    sendAction(0, 90, true);
};