# -*- coding: utf-8 -*-
"""Диаграмма вариантов использования (sdd/diagrams/use-case.png)."""
import sys
from umldraw import Canvas

c = Canvas(1490, 900)
c.rect(175, 20, 1145, 860, width=1.6)
c.text(747, 32, "Вокзал: учёт прибытия и отправления поездов", "b", anchor="ma")

A, B, C = 380, 760, 1120
W, H = 250, 62
# Менеджер вокзала — колонка A
ucA = [(100, "UC-01 Добавить рейс\nв расписание"), (195, "UC-02 Изменить\nрейс"),
       (290, "UC-03 Удалить\nрейс"), (385, "UC-04 Найти и\nотфильтровать рейсы"),
       (480, "UC-12 Просмотреть\nстатистику")]
for y, t in ucA:
    c.usecase(A, y, W, H, t)
c.usecase(B, 147, W, H, "Проверить\nвведённые данные")
c.usecase(B, 560, W, H, "Сохранить\nрасписание в файл")
# Дежурный по вокзалу — колонка C
ucC = [(100, "UC-05 Отметить\nприбытие"), (195, "UC-06 Отметить\nотправление"),
       (290, "UC-07 Задать\nзадержку"), (385, "UC-08 Отменить\nрейс")]
for y, t in ucC:
    c.usecase(C, y, W, H, t)
# Кассир — нижний ряд
c.usecase(A, 680, W, H, "UC-09 Продать\nбилеты")
c.usecase(A, 790, W, H, "UC-10 Вернуть\nбилеты")
c.usecase(B, 790, W, H, "Отказать в продаже\n(нет мест)")
# Пассажир — табло
c.usecase(C, 680, W, H, "UC-11 Просмотреть\nтабло")

# Менеджер вокзала: шина слева
bus = 215
c.actor(70, 222, "Менеджер\nвокзала")
c.path([(92, 262), (bus, 262)])
c.path([(bus, 100), (bus, 480)])
for y, _ in ucA:
    c.path([(bus, y), (A - W / 2, y)], end="open")
# Кассир: шина слева внизу
c.actor(70, 695, "Кассир")
c.path([(92, 735), (bus, 735)])
c.path([(bus, 680), (bus, 790)])
c.path([(bus, 680), (A - W / 2, 680)], end="open")
c.path([(bus, 790), (A - W / 2, 790)], end="open")
# Дежурный по вокзалу: шина справа
bus2 = 1290
c.actor(1420, 205, "Дежурный\nпо вокзалу")
c.path([(1398, 245), (bus2, 245)])
c.path([(bus2, 100), (bus2, 385)])
for y, _ in ucC:
    c.path([(bus2, y), (C + W / 2, y)], end="open")
# Пассажир
c.actor(1420, 640, "Пассажир")
c.path([(1398, 680), (C + W / 2, 680)], end="open")

lbl = lambda x, y, t, a: c.label(x, y, t, anchor=a, bg=False)
# include
c.path([(A + W / 2, 100), (B, 100), (B, 147 - H / 2)], dash=True, end="open")
lbl(590, 100, "«include»", "mb")
c.path([(A + W / 2, 195), (B, 195), (B, 147 + H / 2)], dash=True, end="open")
lbl(590, 195, "«include»", "mt")
c.path([(A + W / 2, 680), (565, 680), (565, 560), (B - W / 2, 560)], dash=True, end="open")
lbl(573, 620, "«include»", "lm")
c.path([(C - W / 2, 385), (940, 385), (940, 560), (B + W / 2, 560)], dash=True, end="open")
lbl(948, 470, "«include»", "lm")
c.path([(B - W / 2, 790), (600, 790), (600, 745), (A, 745), (A, 680 + H / 2)], dash=True, end="open")
lbl(490, 741, "«extend»", "mb")

c.save(sys.argv[1] if len(sys.argv) > 1 else "use-case.png")
