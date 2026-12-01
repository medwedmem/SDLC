// ui-model.sysml — модель пользовательского интерфейса приложения «Вокзал: учёт поездов»
// на языке SysML v2 (текстовая нотация). Используется для прототипирования GUI.
package StationUI {
    private import ScalarValues::*;

    // ----- Базовые элементы интерфейса -----
    part def Window    { attribute title : String; attribute width : Integer; attribute height : Integer; }
    part def Button    { attribute caption : String; attribute enabled : Boolean; }
    part def TextField { attribute caption : String; attribute mandatory : Boolean; }
    part def ComboBox  { attribute caption : String; attribute items : String[*]; }
    part def Table     { attribute columns : String[*]; }
    part def Label     { attribute text : String; }
    part def Banner    { attribute title : String; attribute subtitle : String; }
    part def Ornament  { attribute colors : String[*] = ("красный", "белый", "зелёный"); }

    // ----- Главное окно -----
    part def MainWindow :> Window {
        attribute :>> title = "Вокзал — учёт прибытия и отправления поездов";
        part header : Banner { attribute :>> title = "ЖЕЛЕЗНОДОРОЖНЫЙ ВОКЗАЛ"; }
        part ornament : Ornament;
        part addButton : Button { attribute :>> caption = "Добавить рейс"; }
        part editButton : Button { attribute :>> caption = "Изменить"; }
        part deleteButton : Button { attribute :>> caption = "Удалить"; }
        part arrivedButton : Button { attribute :>> caption = "Прибыл"; }
        part departedButton : Button { attribute :>> caption = "Отправлен"; }
        part delayButton : Button { attribute :>> caption = "Задержка"; }
        part cancelButton : Button { attribute :>> caption = "Отменить рейс"; }
        part ticketsButton : Button { attribute :>> caption = "Касса"; }
        part boardButton : Button { attribute :>> caption = "Табло"; }
        part statsButton : Button { attribute :>> caption = "Статистика"; }
        part search : TextField { attribute :>> caption = "Поезд, станция"; }
        part statusFilter : ComboBox { attribute :>> caption = "Состояние"; }
        part typeFilter : ComboBox { attribute :>> caption = "Категория"; }
        part timetable : Table {
            attribute :>> columns = ("Поезд", "Маршрут", "Категория", "Прибытие", "Отправление",
                                     "Пл./путь", "Состояние", "Мест", "Продано", "Свободно");
        }
        part details : Label;
    }

    // ----- Карточка рейса -----
    part def TrainForm :> Window {
        attribute :>> title = "Рейс";
        part number : TextField { attribute :>> mandatory = true; }
        part from : TextField { attribute :>> mandatory = true; }
        part to : TextField { attribute :>> mandatory = true; }
        part type : ComboBox { attribute :>> items = ("Региональные линии", "Межрегиональные линии",
                                                     "Международные линии", "Городские линии"); }
        part arrival : TextField;      // пусто — поезд формируется на вокзале
        part departure : TextField;    // пусто — вокзал конечный
        part platform : TextField { attribute :>> mandatory = true; }
        part track : TextField { attribute :>> mandatory = true; }
        part seats : TextField { attribute :>> mandatory = true; }
        part save : Button { attribute :>> caption = "Сохранить"; }
        part cancel : Button { attribute :>> caption = "Отмена"; }
    }

    // ----- Задержка рейса -----
    part def DelayForm :> Window {
        part route : Label;
        part minutes : TextField;
        part apply : Button { attribute :>> caption = "Применить"; }
        part cancel : Button;
    }

    // ----- Касса -----
    part def TicketForm :> Window {
        part route : Label;
        part seatsInfo : Label;        // мест, продано, свободно, заполненность
        part count : TextField;
        part sell : Button { attribute :>> caption = "Продать"; }
        part refund : Button { attribute :>> caption = "Вернуть"; }
        part close : Button;
    }

    // ----- Табло прибытия и отправления -----
    part def BoardForm :> Window {
        part board : Table { attribute :>> columns = ("ПОЕЗД", "МАРШРУТ", "ПРИБ.", "ОТПР.", "ПЛ.", "СОСТОЯНИЕ"); }
        part close : Button;
    }

    // ----- Навигация между окнами -----
    part application {
        part main : MainWindow;
        part train : TrainForm;
        part delay : DelayForm;
        part tickets : TicketForm;
        part board : BoardForm;
        connect main.addButton to train;
        connect main.editButton to train;
        connect main.delayButton to delay;
        connect main.ticketsButton to tickets;
        connect main.boardButton to board;
    }
}
