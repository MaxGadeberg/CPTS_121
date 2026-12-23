/*
Author: Max Gadeberg
Date: 9/14/2026
Class: CPTS 121
*/

#define _CRT_SECURE_NO_WARNINGS
#include "equations.h"

int main(void) {

	// 1. fuel efficiency
	double distance_travelled, fuel_used;
	printf("Enter distance traveled (miles), and fuel used (gallons): ");
	scanf(" %lf %lf", &distance_travelled, &fuel_used);
	double fuel_efficiency = calculate_fuel_efficiency(distance_travelled, fuel_used);
	printf("Fuel efficiency: %.2lf mpg\n", fuel_efficiency);

	// 2. sales tax
	double item_cost, tax_rate;
	printf("Enter item cost, and sales tax rate: ");
	scanf(" %lf %lf", &item_cost, &tax_rate);
	double total_sales_tax = calculate_total_sales_tax(tax_rate, item_cost);
	printf("Sales tax: $%.2lf\n", total_sales_tax);

	// 3. parallel resistance
	int r1, r2, r3;
	printf("Enter R1, R2, and R3: ");
	scanf(" %d %d %d", &r1, &r2, &r3);
	double total_resistance = calculate_parallel_resistance(r1, r2, r3);
	printf("Parallel resistance: %.2lf ohms\n", total_resistance);

	// 4. force
	double mass1, mass2, distance_force;
	printf("Enter mass1, mass2, and distance: ");
	scanf(" %lf %lf %lf", &mass1, &mass2, &distance_force);
	printf("Force: %.13lf N\n", calculate_force(mass1, mass2, distance_force));

	// 5. distance between two points
	double x1, y1, x2, y2;
	printf("Enter coords of 2 points (x1 y1 x2 y2): ");
	scanf(" %lf %lf %lf %lf", &x1, &y1, &x2, &y2);
	printf("Distance: %.2lf\n", calculate_distance_between_points(x1, y1, x2, y2));

	// 6. char encoding
	char c;
	int offset;
	printf("Enter a character and offset: ");
	scanf(" %c %d", &c, &offset);

	char encoded_char = calculate_character_encoding(c, offset);
	printf("Character encoding: %c\n", encoded_char);

	// 7. general equation ( y = y / z   (33 / 89) * x / (a % 2) + PI )
	double x, y, z;
	int a;
	printf("Enter values for x, y, z, and a: ");
	scanf(" %lf %lf %lf %d", &x, &y, &z, &a);
	double result = calculate_general_equation(x, y, z, a);
	printf("General equation result: %.2lf\n", result);

	return 0;
}

