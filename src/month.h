#ifndef MONTH_H
#define MONTH_H

#include <windows.h>

#define WM_USER_SETFONTSIZE (WM_USER+1)
#define WM_USER_SETMONTH (WM_USER+2)

void register_month_calendar(HINSTANCE hInstance);
struct MonthCalendarData {
    HFONT hFont;
    int font_size;
    int month;
};

#endif
