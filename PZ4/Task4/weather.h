#pragma once

void inputTemps(double* arr, int size);
double avgTemp(const double* arr, int size);
double minTemp(const double* arr, int size);
double maxTemp(const double* arr, int size);
int countBelowZero(const double* arr, int size);
void analyzeWeather(const double* lastYear, int lastSize, const double* curYear, int curSize);