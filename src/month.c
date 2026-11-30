
#ifndef UNICODE
#define UNICODE
#endif
#define _POSIX_C_SOURCE 1
#define STRICT

#include "month.h"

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

            HFONT hFont = (HFONT)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
            if (hFont) {
                SelectObject(hdc, hFont);
            }
            FillRect(hdc, &ps.rcPaint, (HBRUSH)(COLOR_WINDOW+0));
            RECT rect = ps.rcPaint;
            DrawText(hdc, L"hello سلام", -1, &rect, DT_CENTER);
            rect.top += 100;
            DrawText(hdc, L"next line", -1, &rect, DT_CENTER);

            EndPaint(hwnd, &ps);
            
                
                
        }
        break;

        case WM_SETFONT:
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)wParam);

            if (LOWORD(lParam)) {
                InvalidateRect(hwnd, NULL, TRUE);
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
            // Release resources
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
