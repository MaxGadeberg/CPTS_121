/*
Author: Max Gadeberg
Date: 9/8/2026
Class: CPTS 121
*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>

#define PI 3.141593
#define G 9.80665000000

int main(void) {

	// 1. fuel efficiency
	double distance_fuel, fuel;
	printf("Enter distance traveled (miles), and fuel used (gallons) (as doubles): ");
	scanf("%lf %lf", &distance_fuel, &fuel);
	printf("Fuel efficiency: %lf mpg\n", distance_fuel / fuel);

	// 2. sales tax
	double item_cost, tax_rate;
	printf("Enter item cost, and sales tax rate (as a decimal): ");
	scanf("%lf %lf", &item_cost, &tax_rate);
	printf("Sales tax: $%lf\n", item_cost * tax_rate);

	// 3. parallel resistance
	int r1, r2, r3;
	printf("Enter R1, R2, and R3 (as int): ");
	scanf("%d %d %d", &r1, &r2, &r3);
	double total_resistance = 1 / (1.0 / r1 + 1.0 / r2 + 1.0 / r3);
	printf("Parallel resistance: %lf ohms\n", total_resistance);

	// 4. force
	double mass1, mass2, distance_force;
	printf("Enter mass1, mass2, and distance: ");
	scanf("%lf %lf %lf", &mass1, &mass2, &distance_force);
	printf("Force: %lf N\n", G * mass1 * mass2 / (distance_force * distance_force));

	// 5. distance between two points
	double x1, y1, x2, y2;
	printf("Enter coords of 2 points (x1 y1 x2 y2): ");
	scanf("%lf %lf %lf %lf", &x1, &y1, &x2, &y2);
	printf("Distance: %lf\n", sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1)));

	// 6. char encoding
	char c;
	int offset;
	printf("Enter a character and offset: ");
	scanf(" %c %d", &c, &offset);

	char encoded_char = (c - 'a') + 'A' - offset;
	printf("Character encoding: %d\n", encoded_char);

	// 7. general equation ( y = y / z – (33 / 89) * x / (a % 2) + PI )
	double x, y, z;
	int a;
	printf("Enter values for x, y, z, and a: ");
	scanf("%lf %lf %lf %d", &x, &y, &z, &a);
	double result = y / z - (33.0 / 89.0) * x / (double)(a % 2) + PI;
	printf("General equation result: %lf\n", result);

	return 0;
}