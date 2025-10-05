/*
Файл для открытия данных, рассчета коэффициентов и значения погрешности
*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>

double b0 = 0, b1 = 0;

void loadFile(char* fileName, double* x, double* y, int* n)//Функция чтения данных с текстового фай
{
	FILE* txt = fopen(fileName, "r");
	*n = 0;
	for (int i = 0; fscanf(txt, "%lg %lg", &x[i], &y[i]) != EOF; i++)
		(*n)++;
	fclose(txt);
}

void app(double* x, double* y, int n)//Рассчет коэффициентов аппроксимации
{
	double summx = 0, summlny = 0, summxsq = 0, summxlny = 0, summsigma = 0;
	for (int i = 0; i < n; i++)
	{
		summx += x[i];
		summlny += log(y[i]);
		summxsq += pow(x[i], 2);
		summxlny += x[i] * log(y[i]);
	}

	b0 = exp((summlny * summxsq - summxlny * summx) / (summxsq * n - pow(summx, 2)));
	b1 = (summlny + summxlny - log(b0) * (summx + n)) / (summx + summxsq);
}

double sigma(double* x, double* y, int n)//Рассчет погрешности
{
	double summs = 0, s;
	for (int i = 0; i < n; i++)
	{
		summs += pow(y[i] - (b0 * exp(b1 * x[i])), 2);
	}
	s = pow(summs / n, 0.5);
	return s;
}

double f(double t)//Экспоненциальная функция, принимает коэффициенты из app
{
	return b0 * exp(b1 * t);
}