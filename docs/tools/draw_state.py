# -*- coding: utf-8 -*-
"""Диаграмма состояний рейса (sdd/diagrams/state-train.png)."""
import sys
from umldraw import Canvas

c = Canvas(1160, 620)
lbl = lambda x, y, t, a: c.label(x, y, t, anchor=a, bg=False)

# Составное состояние «Ожидается»
c.rect(40, 130, 720, 170, radius=14)
c.text(400, 138, "Ожидается", "b", anchor="ma")
c.hline(40, 760, 162)
c.initial(75, 213, r=8)
c.state(110, 190, 230, 46, "По расписанию")
c.state(500, 190, 230, 70, "Задерживается", ["setDelay(m) / пересчитать время"])
c.path([(83, 213), (110, 213)], end="open")
c.path([(340, 203), (500, 203)], end="open")
lbl(420, 199, "setDelay(m) [m > 0]", "mb")
c.path([(500, 240), (340, 240)], end="open")
lbl(420, 244, "setDelay(0)", "mt")

# Начальный переход
c.initial(100, 70)
c.path([(100, 80), (100, 130)], end="open")
lbl(108, 105, "add()", "lm")

# Состояния после «Ожидается»
c.state(40, 400, 230, 70, "Прибыл", ["setDelay(m) / задержка отпр."])
c.state(500, 400, 230, 70, "Отправлен", ["продажа билетов закрыта"])
c.state(880, 200, 230, 70, "Отменён", ["продажа билетов закрыта"])

c.path([(155, 300), (155, 400)], end="open")
lbl(163, 350, "markArrived()\n[поезд прибывает]", "lm")
c.path([(615, 300), (615, 400)], end="open")
lbl(623, 350, "markDeparted()\n[формируется на вокзале]", "lm")
c.path([(270, 435), (500, 435)], end="open")
lbl(385, 431, "markDeparted()\n[транзитный поезд]", "mb")
c.path([(760, 235), (880, 235)], end="open")
lbl(820, 231, "cancel()", "mb")

# Удаление записи
for x, y0 in ((155, 470), (615, 470), (995, 270)):
    c.path([(x, y0), (x, 556)], end="open")
    c.final(x, 568)
lbl(163, 512, "remove()", "lm")
lbl(623, 512, "remove()", "lm")
lbl(1003, 412, "remove()", "lm")

c.save(sys.argv[1] if len(sys.argv) > 1 else "state-train.png")
