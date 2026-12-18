import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation

R = 0.1025  # радиус сферы, м
M = 0.28    # масса оболочки, кг
m = 0.34    # масса маятника, кг
bigM = 1.08 # весь колобок, кг
l = 0.072   # плечо маятника, м
g = 9.81    # ускорение свободного падения
i = 2.9     # передаточное отношение

# трение качения и в оси мотора
b_shell = 0.015
b_pend = 0.05

# приведенные моменты инерции системы
A = bigM * R**2 + (2 / 3) * M * R**2 # насколько тяжело разогнать весь шар
B = m * R * l                        # насколько сильно шар и маятник толкают друг друга при движении
C = m * l**2                         # насколько тяжело качнуть маятник

# настройки PID
Kp = 1.2  
Kd = 0.02
K_pend = 0.03
max_torque = 0.208
prev_error = 0.0

# шаг симуляции и массив времени
dt = 0.005
steps = 1200
t_list = np.linspace(0, steps * dt, steps)

# начальное состояние покоя
shell_angle = 0.0
shell_speed = 0.0
pend_angle = 0.0
pend_speed = 0.0

# массивы для записи истории движения
x_history = []
v_history = []
shell_angle_history = []
pend_angle_history = []

for step in range(steps):
    t = t_list[step]

    # управление: 2 секунды едем вперёд, затем команда СТОП и PID тормозит шар
    if t < 2.0:
        torque = max_torque
    else:
        error = 0.0 - R * shell_speed
        derivative = (error - prev_error) / dt
        prev_error = error

        torque = Kp * error + Kd * derivative - K_pend * pend_speed
        torque = np.clip(torque, -max_torque, max_torque)

    cos_p = np.cos(pend_angle)
    sin_p = np.sin(pend_angle)

    # расчет угловых ускорений оболочки и маятника
    det = A * C - (B * cos_p) ** 2
    f1 = torque - b_shell * shell_speed + B * sin_p * pend_speed**2 # что толкает оболочку
    f2 = torque - b_pend * pend_speed - m * g * l * sin_p           # что толкает маятник

    shell_acc = (C * f1 - B * cos_p * f2) / det
    pend_acc = (-B * cos_p * f1 + A * f2) / det

    # обновление скоростей и углов
    shell_speed += shell_acc * dt
    pend_speed += pend_acc * dt
    shell_angle += shell_speed * dt
    pend_angle += pend_speed * dt

    # сохраняем позицию и скорость центра сферы в метрах
    x_history.append(R * shell_angle)
    v_history.append(R * shell_speed)
    shell_angle_history.append(shell_angle)
    pend_angle_history.append(pend_angle)

# окно
fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(8, 6))

ax1.set_aspect('equal')
ax1.set_ylim(-0.05, 0.35)
ax1.axhline(0, color='black')
ax1.grid(True)

# элементы робота
shell = plt.Circle((0, R), R, fill=False, color='blue', lw=2)
ax1.add_patch(shell)
spoke, = ax1.plot([], [], 'b:')
rod, = ax1.plot([], [], 'r-', lw=3)
weight, = ax1.plot([], [], 'ro', ms=10)

# графики скорости и отклонения маятника
ax2.plot(t_list, v_history, label='Скорость, м/с')
ax2.plot(t_list, np.degrees(pend_angle_history) / 100, label='Угол маятника / 100')
ax2.axvline(2.0, color='gray', linestyle='--', alpha=0.6, label='Команда СТОП')
ax2.set_xlabel('Время, с')
ax2.grid(True)
ax2.legend()

def update(frame):
    x = x_history[frame]
    sa = shell_angle_history[frame]
    pa = pend_angle_history[frame]

    # координаты груза маятника
    px = x + l * np.sin(pa)
    py = R - l * np.cos(pa)

    # камера
    ax1.set_xlim(x - 0.5, x + 0.5)
    shell.center = (x, R)
    spoke.set_data([x, x + R * np.sin(sa)], [R, R + R * np.cos(sa)])
    rod.set_data([x, px], [R, py])
    weight.set_data([px], [py])
    return shell, spoke, rod, weight

ani = FuncAnimation(fig, update, frames=range(0, steps, 4), interval=20)
plt.tight_layout()
plt.show()