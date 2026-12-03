
#ifndef UNICODE
#define UNICODE
#endif
#define _POSIX_C_SOURCE 1
#define STRICT

#include "month.h"

const LPCTSTR months[][12] = {
        {TEXT("Farvardin (1)"), TEXT("Ordibehesht (2)"), TEXT("Khordaad (3)"),
        TEXT("Tir (4)"), TEXT("Mordaad (5)"), TEXT("Shahrivar (6)"),
        TEXT("Mehr (7)"), TEXT("Aabaan (8)"), TEXT("Aazar (9)"),
        TEXT("Dey (10)"), TEXT("Bahman (11)"), TEXT("Esfand (12)")},

        {TEXT("فروردین (۱)"), TEXT("اردیبهشت (۲)"), TEXT("خرداد (۳)"),
        TEXT("تیر (۴)"), TEXT("مرداد (۵)"), TEXT("شهریور (۶)"),
        TEXT("مهر (۷)"), TEXT("آبان (۸)"), TEXT("آذر (۹)"),
        TEXT("دی (۱۰)"), TEXT("بهمن (۱۱)"), TEXT("اسفند (۱۲)")}};
const LPCTSTR weeks[][7] = {{L"Sh", L"Ye", L"Do", L"Se", L"Ch", L"Pa", L"Jo"},
                            {L"ش", L"ی", L"د", L"س", L"چ", L"پ", L"ج"}};
const LPCTSTR days[][33] = {
    {L"0", L"1", L"2", L"3", L"4", L"5", L"6", L"7", L"8", L"9", L"10",
     L"11", L"12", L"13", L"14", L"15", L"16", L"17", L"18", L"19", L"20",
     L"21", L"22", L"23", L"24", L"25", L"26", L"27", L"28", L"29", L"30",
     L"31", L"32"},
    {L"۰", L"۱", L"۲", L"۳", L"۴", L"۵", L"۶", L"۷", L"۸", L"۹", L"۱۰",
     L"۱۱", L"۱۲", L"۱۳", L"۱۴", L"۱۵", L"۱۶", L"۱۷", L"۱۸", L"۱۹", L"۲۰",
     L"۲۱", L"۲۲", L"۲۳", L"۲۴", L"۲۵", L"۲۶", L"۲۷", L"۲۸", L"۲۹", L"۳۰",
     L"۳۱", L"۳۲"}};

extern int PERSIAN;

/* This is what I want it to look like at the end.
 * Same as what `jcal -y` prints:
                               1403

     Farvardin             Ordibehesht             Khordaad       
Sh Ye Do Se Ch Pa Jo   Sh Ye Do Se Ch Pa Jo   Sh Ye Do Se Ch Pa Jo
             1  2  3    1  2  3  4  5  6  7             1  2  3  4
 4  5  6  7  8  9 10    8  9 10 11 12 13 14    5  6  7  8  9 10 11
11 12 13 14 15 16 17   15 16 17 18 19 20 21   12 13 14 15 16 17 18
18 19 20 21 22 23 24   22 23 24 25 26 27 28   19 20 21 22 23 24 25
25 26 27 28 29 30 31   29 30 31               26 27 28 29 30 31   
                                                                  
        Tir                  Mordaad               Shahrivar      
Sh Ye Do Se Ch Pa Jo   Sh Ye Do Se Ch Pa Jo   Sh Ye Do Se Ch Pa Jo
                   1          1  2  3  4  5                   1  2
 2  3  4  5  6  7  8    6  7  8  9 10 11 12    3  4  5  6  7  8  9
 9 10 11 12 13 14 15   13 14 15 16 17 18 19   10 11 12 13 14 15 16
16 17 18 19 20 21 22   20 21 22 23 24 25 26   17 18 19 20 21 22 23
23 24 25 26 27 28 29   27 28 29 30 31         24 25 26 27 28 29 30
30 31                                         31                  
       Mehr                  Aabaan                  Aazar        
Sh Ye Do Se Ch Pa Jo   Sh Ye Do Se Ch Pa Jo   Sh Ye Do Se Ch Pa Jo
    1  2  3  4  5  6             1  2  3  4                   1  2
 7  8  9 10 11 12 13    5  6  7  8  9 10 11    3  4  5  6  7  8  9
14 15 16 17 18 19 20   12 13 14 15 16 17 18   10 11 12 13 14 15 16
21 22 23 24 25 26 27   19 20 21 22 23 24 25   17 18 19 20 21 22 23
28 29 30               26 27 28 29 30         24 25 26 27 28 29 30
                                                                  
        Dey                  Bahman                 Esfand        
Sh Ye Do Se Ch Pa Jo   Sh Ye Do Se Ch Pa Jo   Sh Ye Do Se Ch Pa Jo
 1  2  3  4  5  6  7          1  2  3  4  5                1  2  3
 8  9 10 11 12 13 14    6  7  8  9 10 11 12    4  5  6  7  8  9 10
15 16 17 18 19 20 21   13 14 15 16 17 18 19   11 12 13 14 15 16 17
22 23 24 25 26 27 28   20 21 22 23 24 25 26   18 19 20 21 22 23 24
29 30                  27 28 29 30            25 26 27 28 29      
*/

LRESULT CALLBACK MonthCalendarProc(
    HWND hwnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam)
{
    switch (msg) {
        case WM_PAINT:
        { 
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            struct MonthCalendarData *data = (struct MonthCalendarData *)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
            HFONT origFont;
            if (data->hFont) {
                origFont = (HFONT)SelectObject(hdc, data->hFont);
            }

            FillRect(hdc, &ps.rcPaint, (HBRUSH)(COLOR_WINDOW+0));
            RECT rect;
            GetClientRect(hwnd, &rect);
            SetBkMode(hdc, TRANSPARENT);
            //DrawEdge(hdc, &rect, BDR_SUNKENINNER|BDR_RAISEDOUTER, BF_RECT);
            DrawText(hdc, months[PERSIAN][data->month], -1, &rect, DT_CENTER);
            rect.top += data->font_size;
            int width = (rect.right - rect.left) - (2 * data->font_size);
            int height = rect.bottom - rect.top;
            int cell_width = width / 7;
            int cell_height = height / 7;
            int left = rect.left + data->font_size;

            RECT cell;
            cell.top = rect.top;
            cell.bottom = cell.top + cell_height;
            cell.left = left;
            cell.right = cell.left + cell_width;
            for (int i = 0; i < 7; i++) {
                //DrawEdge(hdc, &cell, BDR_SUNKENINNER|BDR_RAISEDOUTER, BF_RECT);
                DrawText(hdc, weeks[PERSIAN][i], -1, &cell, DT_RIGHT|DT_NOCLIP|DT_RTLREADING);
                cell.left += cell_width;
                cell.right += cell_width;
            }
            int day = 1;
            for (int row = 0; row < 6 && day <= data->month_length; row++) {
                cell.top += cell_height;
                cell.bottom += cell_height;
                for (int day_of_week = (row == 0) ? data->start_day_of_week : 0;
                       day_of_week < 7 && day <= data->month_length; day_of_week++, day++) {
                    cell.left = left + (day_of_week * cell_width);
                    cell.right = cell.left + cell_width;
                    //DrawEdge(hdc, &cell, BDR_SUNKENINNER|BDR_RAISEDOUTER, BF_RECT);
                    DrawText(hdc, days[PERSIAN][day], -1, &cell, DT_RIGHT|DT_NOCLIP|DT_RTLREADING);
                    if (data->current_day == day) {
                        DrawEdge(hdc, &cell, BDR_SUNKENINNER|BDR_RAISEDOUTER, BF_RECT);
                    }
                }
            }

            if (data->hFont) {
                SelectObject(hdc, origFont);
            }
            EndPaint(hwnd, &ps);
        }
        break;

        case WM_SETFONT:
        {
            struct MonthCalendarData *data = (struct MonthCalendarData *)GetWindowLongPtrW(hwnd, GWLP_USERDATA);

            data->hFont = (HFONT)wParam;

            if (LOWORD(lParam)) {
                InvalidateRect(hwnd, NULL, TRUE);
            }
            
        }
        break;

        case WM_GETFONT:
        {
            struct MonthCalendarData *data = (struct MonthCalendarData *)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
            return (LRESULT)data->hFont;
        }
        break;

        // Set font size
        case WM_USER_SETFONTSIZE:
        {
            struct MonthCalendarData *data = (struct MonthCalendarData *)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
            data->font_size = wParam;
        }
        break;

        // Set month
        case WM_USER_SETMONTH:
        {
            struct MonthCalendarData *data = (struct MonthCalendarData *)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
            data->month = wParam;
        }
        break;

        case WM_USER_SETMONTHLEN:
        {
            struct MonthCalendarData *data = (struct MonthCalendarData *)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
            data->month_length = wParam;
        }
        break;

        case WM_USER_SETSTARTWEEKDAY:
        {
            struct MonthCalendarData *data = (struct MonthCalendarData *)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
            data->start_day_of_week = wParam;
        }
        break;

        case WM_USER_SETCURRENTDAY:
        {
            struct MonthCalendarData *data = (struct MonthCalendarData *)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
            data->current_day = wParam;
        }
        break;

        case WM_LBUTTONDOWN:
            // Handle mouse clicks
        break;

        case WM_MOUSEMOVE:
            // Handle mouse movement
        break;

        case WM_KEYDOWN:
            // Handle keyboard navigation
        break;

        case WM_SIZE:
            // Recalculate layout
        break;

        case WM_DESTROY:
        {
            struct MonthCalendarData *data = (struct MonthCalendarData *)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
            free(data);
        }
        break;

        case WM_CREATE:
        {
            struct MonthCalendarData *data = malloc(sizeof(struct MonthCalendarData));
            data->hFont = NULL;
            data->font_size = 0;
            data->month_length = 30;
            data->start_day_of_week = 1;
            data->current_day = 0;
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)data);
        }
        break;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void register_month_calendar(HINSTANCE hInstance) {
    WNDCLASSEXW wc = {
        .cbSize = sizeof(WNDCLASSEXW),
        .lpfnWndProc = MonthCalendarProc,
        .hInstance = hInstance,
        .lpszClassName = L"IranCalMonthCalendar",
        .hCursor = LoadCursor(NULL, IDC_ARROW),
    };

    RegisterClassExW(&wc);
}
