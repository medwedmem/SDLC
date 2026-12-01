# -*- coding: utf-8 -*-
"""Диаграммы последовательности: продажа билетов и задержка с табло (sdd/diagrams/sequence-*.png).

Подписи сообщений размещаются в промежутке между соседними линиями жизни,
поэтому линии не пересекают текст.
"""
import sys
from umldraw import Canvas

MODE = sys.argv[2] if len(sys.argv) > 2 else "sell"
NAMES = {"MW": ":MainWindow", "TD": ":TicketDialog", "TO": ":TicketOffice", "TT": ":Timetable",
         "CSV": ":CsvStorage", "DD": ":DelayDialog", "TR": ":TrainRules", "BD": ":BoardDialog"}
STEP = 40
FS = 13
HEAD_H = 34
LOOP = None

if MODE == "sell":
    ACTOR = "Кассир"
    X = {"A": 50, "MW": 280, "TD": 490, "TO": 700, "TT": 910, "CSV": 1110}
    script = [
        ("msg", "A", "MW", "1: выбор рейса, «Касса»"),
        ("msg", "MW", "TT", "2: findById(id)"),
        ("ret", "TT", "MW", "3: Train"),
        ("create", "MW", "TD", "4: TicketDialog(t)"),
        ("msg", "MW", "TD", "5: show(hwnd)"),
        ("msg", "A", "TD", "6: число, «Продать»"),
        ("msg", "TD", "TO", "7: canSell(t, n)"),
        ("ret", "TO", "TD", "8: true"),
        ("ret", "TD", "MW", "9: true, count()"),
        ("msg", "MW", "TT", "10: sellTickets(id, n)"),
        ("msg", "TT", "TO", "11: canSell(t, n)"),
        ("ret", "TO", "TT", "12: true"),
        ("self", "TT", None, "13: sold += n"),
        ("msg", "TT", "MW", "14: onTimetableChanged()"),
        ("msg", "MW", "CSV", "15: save(all())"),
        ("ret", "CSV", "MW", "16: true"),
        ("self", "MW", None, "17: refreshList()"),
        ("ret", "TT", "MW", "18: true"),
        ("ret", "MW", "A", "19: «Продано: n»"),
    ]
    ACTS = [("MW", "1:", "19:"), ("TT", "2:", "3:"), ("TD", "5:", "9:"), ("TO", "7:", "8:"),
            ("TT", "10:", "18:"), ("TO", "11:", "12:"), ("CSV", "15:", "16:")]
    W = 1220
else:
    ACTOR = "Дежурный"
    X = {"A": 50, "MW": 280, "DD": 490, "TT": 700, "TR": 910, "BD": 1110}
    script = [
        ("msg", "A", "MW", "1: выбор рейса, «Задержка»"),
        ("create", "MW", "DD", "2: DelayDialog(t)"),
        ("msg", "MW", "DD", "3: show(hwnd)"),
        ("msg", "A", "DD", "4: минуты, «Применить»"),
        ("ret", "DD", "MW", "5: true, minutes()"),
        ("msg", "MW", "TT", "6: setDelay(id, m)"),
        ("msg", "TT", "TR", "7: canDelay(t)"),
        ("ret", "TR", "TT", "8: true"),
        ("self", "TT", None, "9: status = Delayed"),
        ("msg", "TT", "MW", "10: onTimetableChanged()"),
        ("ret", "TT", "MW", "11: true"),
        ("msg", "A", "MW", "12: нажатие «Табло»"),
        ("msg", "MW", "TT", "13: board()"),
        ("ret", "TT", "MW", "14: vector<Train*>"),
        ("create", "MW", "BD", "15: BoardDialog(trains)"),
        ("msg", "MW", "BD", "16: show(hwnd)"),
        ("loop_start", None, None, None),
        ("msg", "BD", "TR", "17: expectedArrival(t)"),
        ("ret", "TR", "BD", "18: время с задержкой"),
        ("loop_end", None, None, None),
        ("ret", "BD", "MW", "19: табло закрыто"),
    ]
    ACTS = [("MW", "1:", "19:"), ("DD", "3:", "5:"), ("TT", "6:", "11:"), ("TR", "7:", "8:"),
            ("TT", "13:", "14:"), ("BD", "16:", "19:"), ("TR", "17:", "18:")]
    LOOP = (820, 1200, "loop [для каждого рейса]")
    W = 1220
order = list(X)
created = {p: None for p in X}

# ---- расчёт вертикальных позиций ----
y = 160
ys = []
for kind, a, b, t in script:
    if kind in ("loop_start",):
        y += 14
    ys.append(y)
    if kind == "create":
        created[b] = y
    y += STEP + (18 if kind == "self" else 0) + (14 if kind in ("sep", "loop_end") else 0)
END = y + 10

def _idx(prefix):
    return next(i for i, row in enumerate(script) if row[3] and row[3].startswith(prefix))
acts = [(p, ys[_idx(a1)], ys[_idx(a2)]) for p, a1, a2 in ACTS]
c = Canvas(W, END + 20, size=14)

def active(p, yy):
    return any(q == p and y1 <= yy <= y2 for q, y1, y2 in acts)

def edge(p, yy, toward):
    """Координата x конца сообщения у линии жизни p (с учётом активации)."""
    off = 6 if active(p, yy) or p in ("A",) and False else 0
    return X[p] + (off if toward > X[p] else -off)

# ---- заголовки и линии жизни ----
c.actor(X["A"], 14, ACTOR)
for p in order[1:]:
    w = c.tw(NAMES[p], "r")[0] + 20
    top = 40 if created.get(p) is None else created[p] - HEAD_H / 2
    c.rect(X[p] - w / 2, top, w, HEAD_H)
    c.text(X[p], top + 9, NAMES[p], "r", anchor="ma")
    c.d.line([c.P(X[p] - w / 2 + 8, top + HEAD_H - 7), c.P(X[p] + w / 2 - 8, top + HEAD_H - 7)], fill="white")
    c.path([(X[p], top + HEAD_H), (X[p], END)], dash=True, width=1)
c.path([(X["A"], 124), (X["A"], END)], dash=True, width=1)
for p, y1, y2 in acts:
    c.rect(X[p] - 6, y1 - 4, 12, y2 - y1 + 8, width=1.2)

def place_label(xa, xb, yy, text):
    """Подпись над стрелкой в первом промежутке между линиями жизни, где она помещается."""
    lo, hi = min(xa, xb), max(xa, xb)
    lines = [X[p] for p in order if lo <= X[p] <= hi]
    w = c.tw(text, "r", FS)[0]
    gaps = list(zip(lines, lines[1:]))
    if xa > xb:
        gaps = gaps[::-1]
    for g1, g2 in gaps:
        if g2 - g1 - 20 >= w:
            x0 = g1 + 10 if xa < xb else g2 - 10 - w
            c.text(x0, yy - FS - 5, text, "r", FS)
            return
    raise SystemExit("подпись не помещается: " + text)

loop_top = None
for (kind, a, b, t), yy in zip(script, ys):
    if kind in ("msg", "ret", "create"):
        xa = edge(a, yy, X[b])
        if kind == "create":
            wbox = c.tw(NAMES[b], "r")[0] + 20
            xb = X[b] - wbox / 2
        else:
            xb = edge(b, yy, X[a])
        c.path([(xa, yy), (xb, yy)], dash=(kind == "ret"), end="open")
        place_label(X[a], X[b], yy, t)
    elif kind == "self":
        x0 = X[a] + 6
        c.path([(x0, yy), (x0 + 34, yy), (x0 + 34, yy + 18), (x0 + 6, yy + 18)], end="open")
        c.text(x0 + 42, yy - 2, t, "r", FS)
    elif kind == "loop_start":
        loop_top = yy - 30
    elif kind == "loop_end":
        x1, x2, lab = LOOP
        c.rect(x1, loop_top, x2 - x1, yy - loop_top - 18, fill=None, width=1.3)
        tw = c.tw(lab, "r", FS)[0] + 16
        c.d.polygon([c.P(x1, loop_top), c.P(x1 + tw, loop_top), c.P(x1 + tw, loop_top + 14),
                     c.P(x1 + tw - 8, loop_top + 22), c.P(x1, loop_top + 22)], outline="black",
                    fill="white", width=int(1.3 * c.s))
        c.text(x1 + 6, loop_top + 4, lab, "r", FS)
    elif kind == "sep":
        c.path([(10, yy - 2), (W - 10, yy - 2)], width=1.2)
        c.path([(10, yy + 2), (W - 10, yy + 2)], width=1.2)
        g1, g2 = X["MB"], X["REP"]
        tw = c.tw(t, "b", FS)[0] + 16
        bx = (g1 + g2) / 2 - tw / 2
        c.rect(bx, yy - 12, tw, 24, width=1.3)
        c.text(bx + 8, yy - 8, t, "b", FS)

c.save(sys.argv[1] if len(sys.argv) > 1 else "sequence.png")
print("END", END)
