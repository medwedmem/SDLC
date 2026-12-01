# -*- coding: utf-8 -*-
"""Диаграммы классов: ui — представление (class-ui.png), model — модель (class-model.png)."""
import sys
from umldraw import Canvas

MODE = sys.argv[2] if len(sys.argv) > 2 else "ui"
c = Canvas(1460, 760, size=14) if MODE == "ui" else Canvas(1640, 930, size=14)


def cls(x, y, name, attrs=(), ops=(), stereo=None, abstract=False, static=False, compact=False, h=None):
    if compact:
        lh = c.size * 1.25
        h = h or (2 if stereo else 1) * lh + 14
        w = c.class_size(name, (), (), stereo)[0] + 20
        c.rect(x, y, w, h)
        ty = y + 7
        if stereo:
            c.text(x + w / 2, ty, "«" + stereo + "»", "r", c.size - 1, anchor="ma")
            ty += lh
        c.text(x + w / 2, ty + (h - lh - 14) / 2, name, "b", anchor="ma")
        return (x, y, w, h)
    return c.classbox(x, y, None, name, attrs, ops, stereo, abstract, static_ops=ops if static else ())


cx = lambda b, f=0.5: b[0] + b[2] * f
top = lambda b: b[1]
bot = lambda b: b[1] + b[3]
lft = lambda b: b[0]
rgt = lambda b: b[0] + b[2]
lbl = lambda x, y, t, a="mm": c.label(x, y, t, anchor=a, bg=False, size=12)
P = c.path

if MODE == "ui":
    MD = cls(560, 20, "ModalDialog", ["# hwnd_ : HWND"],
             ["+ run(owner : HWND, title : wchar_t*, w : int, h : int) : bool", "~# onCreate() : void",
              "~# onCommand(id : int, code : int) : void", "# onCtlColor(msg, wp, lp) : LRESULT",
              "# close(accepted : bool) : void"], abstract=True)
    MW = cls(20, 280, "MainWindow",
             ["- model_ : Timetable&", "- storage_ : CsvStorage&", "- hwnd_ : HWND", "- list_ : HWND"],
             ["+ create(inst : HINSTANCE, show : int) : bool", "+ onTimetableChanged() : void",
              "- refreshList() : void", "- updateButtons() : void", "- onAdd() : void", "- onArrived() : void",
              "- onDelay() : void", "- onTickets() : void", "- onBoard() : void"])
    TD = cls(360, 280, "TrainDialog", ["- t_ : Train&"],
             ["+ show(owner : HWND, isNew : bool) : bool", "- validateAndSave() : bool"])
    DD = cls(680, 280, "DelayDialog", ["- t_ : const Train&", "- minutes_ : int"],
             ["+ show(owner : HWND) : bool", "+ minutes() : int"])
    KD = cls(940, 280, "TicketDialog", ["- t_ : const Train&", "- count_ : int", "- sale_ : bool"],
             ["+ show(owner : HWND) : bool", "+ count() : int", "+ isSale() : bool"])
    BD = cls(1200, 280, "BoardDialog", ["- trains_ : vector<const Train*>", "- brush_ : HBRUSH"],
             ["+ show(owner : HWND) : void", "# onCtlColor(msg, wp, lp) : LRESULT"])
    dl = (TD, DD, KD, BD)
    busy = 240
    for b in dl:
        P([(cx(b), top(b)), (cx(b), busy)])
    P([(cx(TD), busy), (cx(BD), busy)])
    P([(cx(MD), busy), (cx(MD), bot(MD))], end="tri")
    cyy = 470
    P([(rgt(MW), cyy), (cx(BD), cyy)], dash=True)
    for b in dl:
        P([(cx(b), cyy), (cx(b), bot(b))], dash=True, end="open")
    lbl(rgt(MW) + 40, cyy - 3, "«create»", "mb")
    IRL = cls(20, 640, "ITimetableListener", [], ["~+ onTimetableChanged() : void"], stereo="interface")
    TT = cls(430, 640, "Timetable", compact=True, h=90)
    CSV = cls(1200, 640, "CsvStorage", compact=True, h=60)
    P([(cx(IRL), bot(MW)), (cx(IRL), top(IRL))], dash=True, end="tri")
    P([(rgt(MW) - 30, bot(MW)), (rgt(MW) - 30, 662), (lft(TT), 662)], end="open")
    lbl(lft(TT) - 6, 658, "model_", "rb")
    P([(lft(TT), 702), (rgt(IRL), 702)], start="dia", end="open")
    lbl(rgt(IRL) + 6, 698, "0..*", "lb")
    P([(rgt(MW), 510), (cx(CSV), 510), (cx(CSV), top(CSV))], end="open")
    lbl(cx(CSV) + 6, 580, "storage_", "lm")
    c.save(sys.argv[1])
    for n, b in (("MW", MW), ("TD", TD), ("DD", DD), ("KD", KD), ("BD", BD), ("IRL", IRL), ("MD", MD)):
        print(n, [round(v) for v in b], "right", round(rgt(b)), "bottom", round(bot(b)))
else:
    IRL = cls(30, 20, "ITimetableListener", [], ["~+ onTimetableChanged() : void"], stereo="interface")
    TT = cls(430, 20, "Timetable",
             ["- items_ : vector<Train>", "- listeners_ : vector<ITimetableListener*>", "- nextId_ : int"],
             ["+ addListener(l : ITimetableListener*) : void", "+ add(t : Train) : int", "+ update(t : Train) : bool",
              "+ remove(id : int) : bool", "+ findById(id : int) : Train*", "+ markArrived(id : int) : bool",
              "+ markDeparted(id : int) : bool", "+ setDelay(id : int, minutes : int) : bool",
              "+ cancel(id : int) : bool", "+ sellTickets(id : int, count : int) : bool",
              "+ refundTickets(id : int, count : int) : bool", "+ query(f : Filter) : vector<const Train*>",
              "+ board() : vector<const Train*>", "+ countByStatus() : map<TrainStatus, int>",
              "+ totalSold() : int", "- notify() : void"])
    CSV = cls(1150, 20, "CsvStorage", ["- path_ : wstring"],
              ["+ load(out : vector<Train>&) : bool", "+ save(items : vector<Train>) : bool",
               "+ demoData() : vector<Train>"])
    FLT = cls(30, 250, "Filter", ["+ text : wstring", "+ status : int", "+ type : int"], [], stereo="struct")
    TR = cls(30, 520, "TrainRules", [],
             ["+ canArrive(t : Train) : bool", "+ canDepart(t : Train) : bool", "+ canDelay(t : Train) : bool",
              "+ canCancel(t : Train) : bool", "+ expectedArrival(t : Train) : wstring",
              "+ stopMinutes(t : Train) : int"], stereo="utility", static=True)
    TO = cls(520, 520, "TicketOffice", [],
             ["+ canSell(t : Train, count : int) : bool", "+ canRefund(t : Train, count : int) : bool",
              "+ occupancy(t : Train) : int", "+ reason(t : Train, count : int, sell : bool) : wstring"],
             stereo="utility", static=True)
    TRN = cls(1060, 470, "Train",
              ["+ id : int", "+ number : wstring", "+ from, to : wstring", "+ type : TrainType",
               "+ arrival, departure : wstring", "+ platform, track : int", "+ seats, sold : int",
               "+ delay : int", "+ status : TrainStatus"],
              ["+ route() : wstring", "+ arrivesHere() : bool", "+ departsHere() : bool",
               "+ freeSeats() : int"])
    TS = cls(1500, 470, "TrainStatus", ["Scheduled", "Delayed", "Arrived", "Departed", "Cancelled"], [],
             stereo="enumeration")
    TY = cls(1500, 700, "TrainType", ["Regional", "Interregional", "International", "City"], [],
             stereo="enumeration")
    VAL = cls(30, 790, "Validator", [],
              ["+ isValidTime(text : wstring) : bool", "+ isValidNumber(text : wstring) : bool",
               "+ addMinutes(time : wstring, delta : int) : wstring"], stereo="utility", static=True)
    # связи
    P([(lft(TT), 70), (rgt(IRL), 70)], start="dia", end="open")
    lbl(rgt(IRL) + 6, 66, "0..*", "lb")
    P([(lft(TT), 300), (rgt(FLT), 300)], dash=True, end="open")
    P([(470, bot(TT)), (470, 480), (cx(TR), 480), (cx(TR), top(TR))], dash=True, end="open")
    P([(cx(TO), bot(TT)), (cx(TO), top(TO))], dash=True, end="open")
    P([(rgt(TT), 380), (cx(TRN, 0.3), 380), (cx(TRN, 0.3), top(TRN))], start="dia", end="open")
    lbl(cx(TRN, 0.3) + 6, 452, "0..*", "lm")
    P([(cx(TRN, 0.75), bot(CSV)), (cx(TRN, 0.75), top(TRN))], dash=True, end="open")
    P([(rgt(TRN), 520), (lft(TS), 520)], end="open")
    P([(rgt(TRN), bot(TRN) - 30), (1450, bot(TRN) - 30), (1450, 750), (lft(TY), 750)], end="open")
    P([(cx(TR), bot(TR)), (cx(TR), top(VAL))], dash=True, end="open")
    c.save(sys.argv[1])
    for n, b in (("TT", TT), ("CSV", CSV), ("TR", TR), ("TO", TO), ("TRN", TRN), ("TS", TS), ("TY", TY), ("VAL", VAL)):
        print(n, [round(v) for v in b], "right", round(rgt(b)), "bottom", round(bot(b)))
