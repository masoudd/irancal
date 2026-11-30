#ifndef MONTH_H
#define MONTH_H

#include <windows.h>

void register_month_calendar(HINSTANCE hInstance);
struct MonthCalendarData {
    HFONT hFont;
    int month;
};

#endif
