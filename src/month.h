#ifndef MONTH_H
#define MONTH_H

#include <windows.h>

#define WM_USER_SETFONTSIZE (WM_USER+1)
#define WM_USER_SETMONTH (WM_USER+2)
#define WM_USER_SETMONTHLEN (WM_USER+3)
#define WM_USER_SETSTARTWEEKDAY (WM_USER+4)
#define WM_USER_SETCURRENTDAY (WM_USER+5)

void register_month_calendar(HINSTANCE hInstance);
struct MonthCalendarData {
    HFONT hFont;
    int font_size;
    int month;
    int month_length; //How many days are in this month;
    int start_day_of_week; // 0 - 6 day of week of 1st day
    int current_day; // 0 if this is not the current month, 1-31 if this is the current month
};

#endif
