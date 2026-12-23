#include "header.h";

double read_double(FILE* file) {
	double n;
	fscanf(file, "%lf", &n);
	return n;
}

int read_integer(FILE* file) {
	int n;
	fscanf(file, "%d", &n);
	return n;
}

double calculate_sum(double number1, double number2, double number3, double number4, double number5) {
	return (number1 + number2 + number3 + number4 + number5);
}

double calculate_mean(double sum, int number) {
	return sum / number;
}

double calculate_deviation(double number, double mean) {
	return mean - number;
}

double calculate_variance(double deviation1, double deviation2, double deviation3, double deviation4, double deviation5, int number) {
	// ((deviation1)^2 + (deviation2)^2 + (deviation3)^2 + (deviation4) ^ 2 + (deviation5) ^ 2) / number
	return ((deviation1 * deviation1) + (deviation2 * deviation2) + (deviation3 * deviation3) + (deviation4 * deviation4) + (deviation5 * deviation5)) / number;
}

double calculate_standard_deviation(double variance) {
	return sqrt(variance);
}

double find_max(double number1, double number2, double number3, double number4, double number5) {
	double max;
	max = number1;
	if (number2 > max) { max = number2; }
	if (number3 > max) { max = number3; }
	if (number4 > max) { max = number4; }
	if (number5 > max) { max = number5; }

	return max;
}

double find_min(double number1, double number2, double number3, double number4, double number5) {
	double min;
	min = number1;
	if (number2 < min) { min = number2; }
	if (number3 < min) { min = number3; }
	if (number4 < min) { min = number4; }
	if (number5 < min) { min = number5; }

	return min;
}