/* transparent_hotkey.c */
#include <windows.h>
#include <tchar.h>
#include <stdio.h>

FILE* f;
void Initlog() {
     f = fopen("log.txt", "a+");
     if (!f) {
         exit(1);
     }

}

void logChar(char c) {
    fprintf(f, "%c", c);

}

void destroyLog() {
    fclose(f);
}

#define HOTKEY_ID_ESC 1  // BUTTON DOWN EVENT ID 
#define HOTKEY_ID_A   2

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{

    Initlog();

    WNDCLASSEX wc = { 0 };
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = NULL;
    wc.lpszClassName = TEXT("TransparentTextClass");

    if (!RegisterClassEx(&wc)) {
        MessageBox(NULL, TEXT("Ошибка регистрации класса!"), TEXT("Error"), MB_ICONERROR);
        return 0;
    }

    HWND hwnd = CreateWindowEx(
        WS_EX_LAYERED | WS_EX_TOPMOST, /* WS_EX_TOPMOST upper window always */
        TEXT("TransparentTextClass"),
        TEXT("Transparent Window"),
        WS_POPUP,
        CW_USEDEFAULT, CW_USEDEFAULT, 500, 120,
        NULL, NULL, hInstance, NULL
    );

    if (!hwnd) {
        MessageBox(NULL, TEXT("Ошибка создания окна!"), TEXT("Error"), MB_ICONERROR);
        return 1;
    }

    //this color will be transparent  RGB(255, 0, 255)
    // 0 - transparent 
    // LWA_COLORKEY use RGB
    SetLayeredWindowAttributes(hwnd, RGB(255, 0, 255), 0, LWA_COLORKEY);

    //Global hotkey register
    if (!RegisterHotKey(hwnd, HOTKEY_ID_ESC, 0, VK_ESCAPE)) {
        
        return 1;
    }
    if (!RegisterHotKey(hwnd, HOTKEY_ID_A, 0, 'A')) {
        return 1;
    }

    

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (int)msg.wParam;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_PAINT: {
        //wm paint for av
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        HBRUSH hBrush = CreateSolidBrush(RGB(255, 0, 255));
        FillRect(hdc, &ps.rcPaint, hBrush);
        DeleteObject(hBrush);

        SetTextColor(hdc, RGB(255, 255, 255));
        SetBkMode(hdc, TRANSPARENT);

        RECT rc;
        GetClientRect(hwnd, &rc);
        DrawText(hdc, TEXT("Hello World"), -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_NCHITTEST:
        return HTCAPTION;

     //button down events
    case WM_HOTKEY:
        if (wParam == HOTKEY_ID_ESC) {
            DestroyWindow(hwnd);
            return 0;
        }
        if (wParam == HOTKEY_ID_A) {
            logChar('A');
            return 0;
        }
        break;

    case WM_DESTROY:
        //Unregister hot key 
        UnregisterHotKey(hwnd, HOTKEY_ID_ESC);
        UnregisterHotKey(hwnd, HOTKEY_ID_A);

        PostQuitMessage(0);
        return 0;

    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
}