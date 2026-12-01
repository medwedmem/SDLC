# -*- coding: utf-8 -*-
"""Структура GUI по модели ui-model.sysml, нотация SysML v2 (srs/mockups/ui-structure.png)."""
import sys
from umldraw import Canvas

c = Canvas(1480, 640, size=14)
lbl = lambda x, y, t, a="mm": c.label(x, y, t, anchor=a, bg=False, size=12)


def part(x, y, name, parts):
    return c.classbox(x, y, None, name, [], parts, stereo="part def")


cx = lambda b, f=0.5: b[0] + b[2] * f
bot = lambda b: b[1] + b[3]

WIN = c.classbox(640, 20, None, "Window", ["title : String", "width : Integer", "height : Integer"], [],
                 stereo="part def")
MW = part(20, 230, "MainWindow", ["part header : Banner", "part ornament : Ornament",
                                  "part addButton, editButton,", "    deleteButton : Button",
                                  "part arrivedButton, departedButton,", "    delayButton, cancelButton : Button",
                                  "part ticketsButton, boardButton,", "    statsButton : Button",
                                  "part search : TextField", "part statusFilter, typeFilter : ComboBox",
                                  "part timetable : Table", "part details : Label"])
TF = part(370, 230, "TrainForm", ["part number : TextField", "part from, to : TextField",
                                   "part type : ComboBox", "part arrival, departure : TextField",
                                   "part platform, track : TextField", "part seats : TextField",
                                   "part save, cancel : Button"])
DF = part(700, 230, "DelayForm", ["part route : Label", "part minutes : TextField", "part apply, cancel : Button"])
KF = part(950, 230, "TicketForm", ["part route : Label", "part seatsInfo : Label", "part count : TextField",
                                    "part sell, refund : Button", "part close : Button"])
BF = part(1220, 230, "BoardForm", ["part board : Table", "part close : Button"])

busy = 190
for b in (MW, TF, DF, KF, BF):
    c.path([(cx(b), b[1]), (cx(b), busy)])
c.path([(cx(MW), busy), (cx(BF), busy)])
c.path([(cx(WIN), busy), (cx(WIN), bot(WIN))], end="tri")
lbl(cx(WIN) + 8, (busy + bot(WIN)) / 2, ":>", "lm")

cy = 610
c.path([(cx(MW), bot(MW)), (cx(MW), cy), (cx(BF), cy)], dash=True)
for b, t in ((TF, "addButton, editButton"), (DF, "delayButton"), (KF, "ticketsButton"), (BF, "boardButton")):
    c.path([(cx(b), cy), (cx(b), bot(b))], dash=True, end="open")
    lbl(cx(b) + 8, cy - 36, "«connect»\n" + t, "lm")

c.save(sys.argv[1] if len(sys.argv) > 1 else "ui-structure.png")
for n, b in (("MW", MW), ("TF", TF), ("DF", DF), ("KF", KF), ("BF", BF)):
    print(n, [round(v) for v in b], "right", round(b[0] + b[2]), "bottom", round(bot(b)))
