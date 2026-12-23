#include "equations.h"

double calculate_fuel_efficiency(double distance_travelled, double fuel_used) {
	return distance_travelled / fuel_used;
}

double calculate_total_sales_tax(double sales_tax_rate, double item_cost) {
	return item_cost * sales_tax_rate;
}

double calculate_parallel_resistance(int r1, int r2, int r3) {
	return 1.0 / (1.0 / r1 + 1.0 / r2 + 1.0 / r3);
}

double calculate_force(double mass1, double mass2, double distance) {
	return G * mass1 * mass2 / (distance * distance);
}

double calculate_distance_between_points(double x1, double y1, double x2, double y2) {
	return sqrt(((x2 - x1) * (x2 - x1)) + ((y2 - y1) * (y2 - y1)));
}

char calculate_character_encoding(char c, int offset) {
	return (char)((c - 'a') + 'A' - offset);
}

double calculate_general_equation(double x, double y, double z, int a) {
	return y / z - (33.0 / 89.0) * x / (double)(a % 2) + PI;
}