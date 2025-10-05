/*
Это главный файл 
Окно windows, график и его настройка
*/


#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>
#include <math.h>
#include "Header.h"

char fname[] = { "xy.txt" }; //начальный файл точечных значений функции - по умолчанию (находится в папке проекта)
double xtab[10], ytab[10];
int n;

void loadFile(char* fileName, double* x, double* y, int* n); //Функция чтения данных с текстового файла
void app(double* x, double* y, int n);//Рассчет коэффициентов аппроксимации
double sigma(double* x, double* y, int n);//Рассчет погрешности
double f(double t);//Экспоненциальная функция, принимает коэффициенты из app

double xmin = -5, xmax = 5, xstep = 1;
double ymin = 0, ymax = 120, ystep = 10;
HINSTANCE g_hInstance;

void DrawGrid(HDC hdc, int left, int top, int right, int bottom);
void DrawGraph(HDC hdc, int left, int top, int right, int bottom);
void DrawPoints(HDC hdc, int left, int top, int right, int bottom);
LRESULT CALLBACK WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK SetupDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	loadFile(fname, xtab, ytab, &n);
	WNDCLASS wc;
	MSG msg;
	HWND hWnd;
	g_hInstance = hInstance;

	wc.style = CS_HREDRAW | CS_VREDRAW;
	wc.lpfnWndProc = WindowProc;
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hInstance = hInstance;
	wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);
	wc.hbrBackground = GetStockObject(WHITE_BRUSH);
	wc.lpszMenuName = "MainMenu";
	wc.lpszClassName = "HelloClass";

	RegisterClass(&wc);
	hWnd = CreateWindow("HelloClass", "Approximation EXP",
		WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT,
		CW_USEDEFAULT,
		CW_USEDEFAULT,
		CW_USEDEFAULT,
		NULL,
		NULL, hInstance, NULL);
	ShowWindow(hWnd, nCmdShow);
	UpdateWindow(hWnd);
	while (GetMessage(&msg, NULL, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	return msg.wParam;
}

LRESULT CALLBACK WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	HDC hdc;
	PAINTSTRUCT ps;
	RECT r;
	static HPEN pGrid, pGraph, pPoint;
	char str[256];
	static CHOOSECOLOR cc;
	static COLORREF CustColors[16];
	static OPENFILENAME ofn;
	static char FileName[MAX_PATH];
	switch (uMsg)
	{
	case WM_CREATE:
		pGrid = CreatePen(PS_DOT, 1, RGB(100, 100, 100));
		pGraph = CreatePen(PS_SOLID, 3, RGB(255, 0, 0));
		pPoint = CreatePen(PS_SOLID, 3, RGB(0, 0, 255));
		cc.lStructSize = sizeof(CHOOSECOLOR);
		cc.hwndOwner = hWnd;
		cc.lpCustColors = CustColors;

		ofn.lStructSize = sizeof(OPENFILENAME);
		ofn.hwndOwner = hWnd;
		ofn.lpstrFile = FileName;
		ofn.nMaxFile = MAX_PATH;
		return 0;
	case WM_COMMAND:
		switch (LOWORD(wParam))
		{
		case IDM_EXIT:
			DestroyWindow(hWnd);
			break;
		case IDM_OPEN:
			if (GetOpenFileName(&ofn))
			{
				loadFile(FileName, xtab, ytab, &n);
				InvalidateRect(hWnd, NULL, TRUE);
				UpdateWindow(hWnd);
			}
			break;
		case IDM_COLOR:
			if (ChooseColor(&cc))
			{
				DeleteObject(pGraph);
				pGraph = CreatePen(PS_SOLID, 3, cc.rgbResult);
				InvalidateRect(hWnd, NULL, TRUE);
				UpdateWindow(hWnd);
			}
			break;
		case IDM_SETUP:

			DialogBox(g_hInstance, "SetupDialog", hWnd, SetupDlgProc);
			InvalidateRect(hWnd, NULL, TRUE);
			UpdateWindow(hWnd);
			break;
		case IDM_ABOUT:
			MessageBox(hWnd, "Вывод графика", "О программе", MB_OK);
		}
		return 0;
	case WM_PAINT:
		hdc = BeginPaint(hWnd, &ps);
		GetClientRect(hWnd, &r);
		SelectObject(hdc, pGrid);
		DrawGrid(hdc, 50, 10, r.right - 10, r.bottom - 50);
		SelectObject(hdc, pGraph);
		DrawGraph(hdc, 50, 10, r.right - 10, r.bottom - 50);
		SelectObject(hdc, pPoint);
		DrawPoints(hdc, 50, 10, r.right - 10, r.bottom - 50);
		EndPaint(hWnd, &ps);
		return 0;
	case WM_DESTROY:
		DeleteObject(pGrid);
		DeleteObject(pGraph);
		DeleteObject(pPoint);
		PostQuitMessage(0);
		return 0;
	default:
		DefWindowProc(hWnd, uMsg, wParam, lParam);
	}
}

BOOL CALLBACK SetupDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	char str[256];
	switch (uMsg)
	{
	case WM_INITDIALOG:
		sprintf(str, "%g", xmin);
		SetDlgItemText(hWnd, IDC_XMIN, str);
		sprintf(str, "%g", xmax);
		SetDlgItemText(hWnd, IDC_XMAX, str);
		sprintf(str, "%g", xstep);
		SetDlgItemText(hWnd, IDC_XSTEP, str);
		sprintf(str, "%g", ymin);
		SetDlgItemText(hWnd, IDC_YMIN, str);
		sprintf(str, "%g", ymax);
		SetDlgItemText(hWnd, IDC_YMAX, str);
		sprintf(str, "%g", ystep);
		SetDlgItemText(hWnd, IDC_YSTEP, str);
		return TRUE;
	case WM_COMMAND:
		switch (LOWORD(wParam))
		{
		case IDOK:
			GetDlgItemText(hWnd, IDC_XMIN, str, 256);
			xmin = atof(str);
			GetDlgItemText(hWnd, IDC_XMAX, str, 256);
			xmax = atof(str);
			GetDlgItemText(hWnd, IDC_XSTEP, str, 256);
			xstep = atof(str);
			GetDlgItemText(hWnd, IDC_YMIN, str, 256);
			ymin = atof(str);
			GetDlgItemText(hWnd, IDC_YMAX, str, 256);
			ymax = atof(str);
			GetDlgItemText(hWnd, IDC_YSTEP, str, 256);
			ystep = atof(str);
		case IDCANCEL:
			EndDialog(hWnd, wParam);
		}
		return TRUE;
	}
	return FALSE;
}

void DrawGrid(HDC hdc, int left, int top, int right, int bottom)
{
	double pStep = (right - left) / (xmax - xmin) * xstep;
	double m, p;
	char str[256];
	SetTextAlign(hdc, TA_CENTER | TA_TOP);
	for (p = left, m = xmin; m <= xmax; m += xstep, p += pStep)
	{
		MoveToEx(hdc, p, top, NULL);
		LineTo(hdc, p, bottom);
		TextOut(hdc, p, bottom + 5, str, sprintf(str, "%g", m));
	}

	pStep = (bottom - top) / (ymax - ymin) * ystep;
	SetTextAlign(hdc, TA_RIGHT | TA_TOP);
	for (p = bottom, m = ymin; m <= ymax; m += ystep, p -= pStep)
	{
		MoveToEx(hdc, left, p, NULL);
		LineTo(hdc, right, p);
		TextOut(hdc, left - 5, p - 5, str, sprintf(str, "%g", m));
	}
}

void DrawGraph(HDC hdc, int left, int top, int right, int bottom)
{
	char str[256];
	app(xtab, ytab, n);
	double x, kx = (xmax - xmin) / (right - left), ky = (bottom - top) / (ymax - ymin);
	int px;
	MoveToEx(hdc, left, bottom - (f(xmin) - ymin) * ky, NULL);
	for (x = xmin, px = left; px < right; px++, x += kx)
	{
		if ((f(x) < ymin) || (f(x) > ymax)) continue;
		LineTo(hdc, px, bottom - (f(x) - ymin) * ky);
	}
	double s = sigma(xtab, ytab, n);
	TextOut(hdc, (right - left) / 2, 40, str, sprintf(str, "sigma = %lg", s));
}

void DrawPoints(HDC hdc, int left, int top, int right, int bottom)
{
	double kx = (right - left) / (xmax - xmin), ky = (bottom - top) / (ymax - ymin);
	for (int i = 0; i < n; i++)
	{
		if (((xtab[i] < xmin) || (xtab[i] > xmax)) || ((ytab[i] < ymin) || (ytab[i] > ymax))) continue;
		Ellipse(hdc,
			right + (xtab[i] - xmax) * kx + 2,
			bottom - (ytab[i] - ymin) * ky + 2,
			right + (xtab[i] - xmax) * kx - 2,
			bottom - (ytab[i] - ymin) * ky - 2);
	}
}