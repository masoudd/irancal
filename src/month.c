
#ifndef UNICODE
#define UNICODE
#endif
#define _POSIX_C_SOURCE 1
#define STRICT

#include "month.h"

extern LPCTSTR jalali_months_en[];
extern LPCTSTR jalali_months_fa[];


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
            if (data->hFont) {
                SelectObject(hdc, data->hFont);
            }
            FillRect(hdc, &ps.rcPaint, (HBRUSH)(COLOR_WINDOW+0));
            RECT rect;
            GetClientRect(hwnd, &rect);
            SetBkMode(hdc, TRANSPARENT);
            DrawText(hdc, jalali_months_fa[data->month], -1, &rect, DT_CENTER);
            rect.top += data->font_size;
            DrawText(hdc, L"next line", -1, &rect, DT_CENTER);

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
