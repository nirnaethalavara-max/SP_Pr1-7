// SP_Pr1-7.cpp : Определяет точку входа для приложения.
//

#include "pch.h"
#include "framework.h"
#include "SP_Pr1-7.h"

#define MAX_LOADSTRING 100

// Глобальные переменные:
HINSTANCE hInst;                                // текущий экземпляр
WCHAR szTitle[MAX_LOADSTRING];                  // Текст строки заголовка
WCHAR szWindowClass[MAX_LOADSTRING];            // имя класса главного окна

bool bShowMetafile = false; // Ці трэба паказваць малюнак?


// Отправить объявления функций, включенных в этот модуль кода:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: Разместите код здесь.

    // Инициализация глобальных строк
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_SPPR17, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Выполнить инициализацию приложения:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }


    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_SPPR17));

    MSG msg;

    // Цикл основного сообщения:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}



//
//  ФУНКЦИЯ: MyRegisterClass()
//
//  ЦЕЛЬ: Регистрирует класс окна.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_SPPR17));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_SPPR17);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   ФУНКЦИЯ: InitInstance(HINSTANCE, int)
//
//   ЦЕЛЬ: Сохраняет маркер экземпляра и создает главное окно
//
//   КОММЕНТАРИИ:
//
//        В этой функции маркер экземпляра сохраняется в глобальной переменной, а также
//        создается и выводится главное окно программы.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // Сохранить маркер экземпляра в глобальной переменной

   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

//
//  ФУНКЦИЯ: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  ЦЕЛЬ: Обрабатывает сообщения в главном окне.
//
//  WM_COMMAND  - обработать меню приложения
//  WM_PAINT    - Отрисовка главного окна
//  WM_DESTROY  - отправить сообщение о выходе и вернуться
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // Разобрать выбор в меню:
            switch (wmId)
            {

            case IDM_TEXT_DRAW:
            {
                HFONT hFont, hOldFont;
                HDC hDcText = GetDC(hWnd);
                //hFont = MyFontCreate2()(hWnd, hDcText);
                hFont = MyFontCreate();
                hOldFont = (HFONT)SelectObject(hDcText, hFont);
                LPCTSTR message = TEXT("Каханоўская Кацярына Юр'еўна");
                SetTextColor(hDcText, RGB(0, 191, 255));
                TextOut(hDcText, 50, 50, message, lstrlen(message));
                // ВЯРТАЕМ стары шрыфт на месца
                SelectObject(hDcText, hOldFont);

                // ВЫДАЛЯЕМ новы шрыфт з памяці 
                DeleteObject(hFont);

                ReleaseDC(hWnd, hDcText);
            }
            break;
            case IDM_FILE_DRAW:
            {
               
                MyDraw(hWnd);
            }break;
            case IDM_FILE_BMP:
            { 
                DialogBox(hInst, MAKEINTRESOURCE(IDD_IMAGE_DIALOG), hWnd, MyDialogProc);
               /* DrawBMP(hWnd); */
            } break;
            case IDM_CREATE_METAFILE:
            {
                HDC hdcRef = GetDC(hWnd);
                HDC hdcMeta = CreateEnhMetaFile(hdcRef, L"file.emf", NULL, NULL);
                MyDrawScene(hdcMeta); // Выклікаем агульную функцыю
                HENHMETAFILE hEmf = CloseEnhMetaFile(hdcMeta);
                DeleteEnhMetaFile(hEmf);
                ReleaseDC(hWnd, hdcRef);

            }
            break;
            case IDM_PLAY_METAFILE:
            {
                bShowMetafile = true; // Дазваляем маляванне
                InvalidateRect(hWnd, NULL, TRUE);
            }
            break;
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);

        if (bShowMetafile) {
            // Калі націснулі меню — прайграваем файл
            HENHMETAFILE hEmf = GetEnhMetaFile(L"file.emf");
            if (hEmf) {
                RECT rect = { 50, 50, 400, 400 };
                PlayEnhMetaFile(hdc, hEmf, &rect);
                DeleteEnhMetaFile(hEmf);
            }
        }
        else {
            
            MyDrawScene(hdc);
        }

        EndPaint(hWnd, &ps);
    }
    break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Обработчик сообщений для окна "О программе".
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
INT_PTR CALLBACK MyDialogProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;
       
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hDlg, &ps); // Гэта для агульнага малявання дыялогу

        // 1. Знаходзім наш кантрол (Picture Control)
        HWND hControl = GetDlgItem(hDlg, IDC_IMAGE_FRAME_CONTROL);

        if (hControl) {
            // 2. Атрымліваем DC менавіта ГЭТАГА кантрола
            HDC hdcControl = GetDC(hControl);

            // 3. Малюем у яго
            DrawBMP(hControl, hdcControl);

            // 4. ВЫЗВАЛЯЕМ DC кантрола (бо мы ўзялі яго праз GetDC)
            ReleaseDC(hControl, hdcControl);
        }

        EndPaint(hDlg, &ps);
    }
    return (INT_PTR)TRUE;


    return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}

