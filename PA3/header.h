#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <math.h>

double read_double(FILE* file);

int read_integer(FILE* file);

double calculate_sum(double number1, double number2, double number3, double number4, double number5);

double calculate_mean(double sum, int number);

double calculate_deviation(double number, double mean);

double calculate_variance(double deviation1, double deviation2, double deviation3, double deviation4, double deviation5, int number);

double calculate_standard_deviation(double variance);

double find_max(double number1, double number2, double number3, double number4, double number5);

double find_min(double number1, double number2, double number3, double number4, double number5);