#pragma once
#include "pch.h"

#include "SP_Pr1-7.h"

//void APIENTRY DrawBMP(HWND hWndForImage, HDC hDC)
//{
//	HDC hDC1 = hDC;
//	HDC hCompDC;
//	HANDLE hBmp;
//	HANDLE hOldBmp;
//	BITMAP Bmp;
//	HINSTANCE hInst = (HINSTANCE)GetWindowLongPtr(hWndForImage, GWLP_HINSTANCE);
//
//	hBmp = LoadImage(hInst, MAKEINTRESOURCE(IDB_BITMAP1), IMAGE_BITMAP, 0, 0, LR_DEFAULTSIZE);
//	
//	hCompDC = CreateCompatibleDC(hDC1);
//	GetObject(hBmp, sizeof(BITMAP), &Bmp);
//	hOldBmp = SelectObject(hCompDC, hBmp);
//	RECT rct;
//	GetClientRect(hWndForImage, &rct);
//	StretchBlt(hDC, 0, 0, rct.right - 100, rct.bottom - 100,
//		hCompDC, 0, 0, Bmp.bmWidth, Bmp.bmHeight, SRCCOPY);
//	SelectObject(hCompDC, hOldBmp);
//	DeleteDC(hCompDC);
//	DeleteObject(hBmp);
//	
//}

void APIENTRY DrawBMP(HWND hWndControl, HDC hDC)
{
    HDC hCompDC;
    HBITMAP hBmp;
    HBITMAP hOldBmp;
    BITMAP Bmp;

    HINSTANCE hInst = (HINSTANCE)GetWindowLongPtr(hWndControl, GWLP_HINSTANCE);

    // 1. Загружаем бітмап
    hBmp = (HBITMAP)LoadImage(hInst, MAKEINTRESOURCE(IDB_BITMAP1), IMAGE_BITMAP, 0, 0, LR_DEFAULTSIZE);

    if (hBmp) {
        hCompDC = CreateCompatibleDC(hDC);
        hOldBmp = (HBITMAP)SelectObject(hCompDC, hBmp);

        // 2. Атрымліваем рэальныя памеры бітмапа
        GetObject(hBmp, sizeof(BITMAP), &Bmp);

        // 3. Капіруем малюнак 1:1 (BitBlt замест StretchBlt)
        // Параметры: куды (hDC), каардынаты (0,0), памеры арыгінала, адкуль (hCompDC)
        BitBlt(hDC, 0, 0, Bmp.bmWidth, Bmp.bmHeight, hCompDC, 0, 0, SRCCOPY);

        // 4. Ачыстка
        SelectObject(hCompDC, hOldBmp);
        DeleteDC(hCompDC);
        DeleteObject(hBmp);
    }
}

