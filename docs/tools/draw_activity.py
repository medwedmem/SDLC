# -*- coding: utf-8 -*-
"""Диаграмма активности: обслуживание рейса на вокзале (sdd/diagrams/activity-train.png)."""
import sys
from umldraw import Canvas

c = Canvas(1010, 1050, size=14)
lbl = lambda x, y, t, a="mm": c.label(x, y, t, anchor=a, bg=False, size=13)
M, S, D = 175, 505, 835


def act(cx, cy, text, w=250, h=52):
    c.rect(cx - w / 2, cy - h / 2, w, h, radius=14)
    lines = text.split("\n")
    lh = c.size * 1.2
    top = cy - lh * len(lines) / 2
    for i, t in enumerate(lines):
        c.text(cx, top + i * lh, t, anchor="ma")


def dec(cx, cy, r=15):
    pts = [(cx, cy - r), (cx + r, cy), (cx, cy + r), (cx - r, cy)]
    c.d.polygon([c.P(*p) for p in pts], outline="black", fill="white", width=int(1.4 * c.s))


for x in (10, 340, 670, 1000):
    c.path([(x, 10), (x, 1040)], width=1.4)
c.path([(10, 10), (1000, 10)], width=1.4)
c.path([(10, 50), (1000, 50)], width=1.4)
for x, t in ((M, "Менеджер вокзала"), (S, "Система"), (D, "Дежурный по вокзалу")):
    c.text(x, 20, t, "b", anchor="ma")

c.initial(M, 80)
act(M, 140, "Внести рейс\nв расписание")
act(S, 140, "Проверить данные рейса")
dec(S, 220)
c.text(S + 22, 205, "данные", "r", 13)
c.text(S + 22, 222, "корректны?", "r", 13)
act(S, 300, "Сохранить рейс со статусом\n«По расписанию»")
dec(D, 400)
c.text(D + 22, 385, "поезд", "r", 13)
c.text(D + 22, 402, "опаздывает?", "r", 13)
act(D, 470, "Задать задержку, мин", w=220, h=44)
act(S, 470, "Пересчитать время,\nобновить табло")
dec(S, 560)
act(D, 640, "Отметить прибытие", w=220, h=44)
act(S, 640, "Установить статус\n«Прибыл»")
dec(S, 720)
c.text(S + 22, 697, "транзитный", "r", 13)
c.text(S + 22, 714, "поезд?", "r", 13)
act(D, 800, "Отметить отправление", w=220, h=44)
act(S, 800, "Статус «Отправлен»,\nзакрыть продажу билетов")
dec(S, 880)
act(S, 945, "Обновить табло,\nсохранить расписание")
c.final(S, 1012)

c.path([(M, 90), (M, 114)], end="open")
c.path([(M + 125, 140), (S - 125, 140)], end="open")
c.path([(S, 166), (S, 205)], end="open")
c.path([(S - 15, 220), (M, 220), (M, 166)], end="open")
lbl(255, 216, "[нет] — исправить", "mb")
c.path([(S, 235), (S, 274)], end="open")
lbl(S + 8, 254, "[да]", "lm")
c.path([(S, 326), (S, 360), (D, 360), (D, 385)], end="open")
c.path([(D, 415), (D, 448)], end="open")
lbl(D + 8, 432, "[да]", "lm")
c.path([(D - 110, 470), (S + 125, 470)], end="open")
c.path([(S, 496), (S, 545)], end="open")
c.path([(D + 15, 400), (975, 400), (975, 560), (S + 15, 560)], end="open")
lbl(967, 522, "[нет]", "rm")
c.path([(S, 575), (S, 600), (D, 600), (D, 618)], end="open")
c.path([(D - 110, 640), (S + 125, 640)], end="open")
c.path([(S, 666), (S, 705)], end="open")
c.path([(S, 735), (S, 760), (D, 760), (D, 778)], end="open")
lbl(S + 8, 748, "[да]", "lm")
c.path([(D - 110, 800), (S + 125, 800)], end="open")
c.path([(S, 826), (S, 865)], end="open")
c.path([(S - 15, 720), (360, 720), (360, 880), (S - 15, 880)], end="open")
lbl(328, 800, "[нет] — конечная" + chr(10) + "станция", "rm")
c.path([(S, 895), (S, 919)], end="open")
c.path([(S, 971), (S, 1000)], end="open")

c.save(sys.argv[1] if len(sys.argv) > 1 else "activity-train.png")
