#pragma once
#include "pch.h"

#include "SP_Pr1-7.h"
void APIENTRY MyDraw(HWND hWnd)
{
    HDC hDraw = GetDC(hWnd);

    int A = 120;
    int R = A / 3;
    int Offset = A / 6;
    int x = 150, y = 150;

    // Ствараем агульныя рэсурсы
    HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 51, 102));
    HPEN hOldPen = (HPEN)SelectObject(hDraw, hPen);
    HBRUSH hBrush, hOldBrush;  

    // 1. ЛЕВАЕ ВУШКА(Гарызантальная штрыхоўка)
       // 1. Ствараем інструмент
    hBrush = CreateHatchBrush(HS_CROSS, RGB(0, 0, 0));

    // 2. Выбіраем інструмент і ЗАХОЎВАЕМ стары (адзін раз!)
    hOldBrush = (HBRUSH)SelectObject(hDraw, hBrush);

    // 3. Настройка рэжыму фону (калі трэба для штрыхоўкі)
    SetBkMode(hDraw, OPAQUE);
    SetBkColor(hDraw, RGB(6, 204, 113));
    // 4. Маляванне
    Chord(hDraw, x - R, y + Offset, x + R, y + Offset + 2 * R, x, y + Offset, x, y + Offset + 2 * R);

    // 5. Вяртаем стары інструмент на месца
    SelectObject(hDraw, hOldBrush);

    // 6. Выдаляем створаны інструмент, каб вызваліць памяць
    DeleteObject(hBrush);

    // 1. Ствараем масіў бітаў для шахматнага ўзору 8x8
// 0xAA = 10101010 у двайковай сістэме
// 0x55 = 01010101 у двайковай сістэме
    WORD checkerBits[] = { 0xAA, 0x55, 0xAA, 0x55, 0xAA, 0x55, 0xAA, 0x55 };

    // 2. Ствараем бітмап (малюнак) на аснове гэтых бітаў
    HBITMAP hCheckerBitmap = CreateBitmap(8, 8, 1, 1, checkerBits);

    // 3. Ствараем шчотку на аснове гэтага малюнка
    hBrush = CreatePatternBrush(hCheckerBitmap);

    // --- МАЛЯВАННЕ ---

    hOldBrush = (HBRUSH)SelectObject(hDraw, hBrush);

    // Задаем колеры для шахматкі:
    SetBkMode(hDraw, OPAQUE);
    SetBkColor(hDraw, RGB(6, 204, 113));    // Колер фону (светлыя клеткі)
    SetTextColor(hDraw, RGB(0, 0, 0));      // Колер тэксту/ліній (цёмныя клеткі)

    Rectangle(hDraw, x, y, x + A, y + A);

    // --- АЧЫСТКА ---

    SelectObject(hDraw, hOldBrush);
    DeleteObject(hBrush);         // Выдаляем шчотку
    DeleteObject(hCheckerBitmap); // ВАЖНА: выдаляем таксама і бітмап

    // 3. ПРАВАЕ ВУШКА (Крыжаваная штрыхоўка)
    hBrush = CreateHatchBrush(HS_DIAGCROSS, RGB(0, 0, 0));
    SelectObject(hDraw, hBrush);
    SelectObject(hDraw, hBrush);
    SetBkMode(hDraw, OPAQUE);
    // Малюем правую дугу (пункты пачатку і канца памяняліся месцамі для развароту)
    Chord(hDraw,
        x + A - R, y + Offset,           // Левы кут вобласці
        x + A + R, y + Offset + 2 * R,   // Правы кут вобласці
        x + A, y + Offset + 2 * R,       // ПАЧАТАК (ніз)
        x + A, y + Offset);              // КАНЕЦ (верх)

    SelectObject(hDraw, hOldBrush);
    DeleteObject(hBrush);

    // Выдаляем агульнае пяро
    SelectObject(hDraw, hOldPen);
    DeleteObject(hPen);
    ReleaseDC(hWnd, hDraw);

}