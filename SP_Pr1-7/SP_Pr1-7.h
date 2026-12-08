#pragma once
#include"framework.h"
#include <commdlg.h>
#include "resource.h"


HFONT APIENTRY MyFontCreate(void);
void APIENTRY MyDraw(HWND hWnd);
void APIENTRY DrawBMP(HWND hWnd, HDC hDC);

void APIENTRY MyDrawScene(HDC);
INT_PTR CALLBACK MyDialogProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);