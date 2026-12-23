#include <stdio.h>
#include <math.h>

#define PI 3.141593
#define G 0.0000000000667

double calculate_fuel_efficiency(double distance_travelled, double fuel_used);
/*
	func: calculation_fuel_efficiency
	desc: calculates the fuel efficiency from 2 inputs, (distance_travelled, fuel_used) by dividing distance_travelled by fuel_used
	input: distance_travelled (double), fuel_used (double)
	return: fuel efficiency (double)
	precondition: fuel_used must be greater than 0
	postcondition: returns the fuel efficiency in miles per gallon
*/

double calculate_total_sales_tax(double sales_tax_rate, double item_cost);
/*
	func: calculation_total_sales_tax
	desc: calculates the total sales tax from 2 inputs, (sales_tax_rate, item_cost) by multiplying item_cost by sales_tax_rate
	input: sales_tax_rate (double), item_cost (double)
	return: total sales tax (sales tax only, not including the item cost) (double)
	precondition: sales_tax_rate >= 0 and item_cost >= 0
	postcondition: none
*/

double calculate_parallel_resistance(int r1, int r2, int r3);
/*
	func: calculation_parallel_resistance
	desc: calculates the total resistance of three resistors connected in parallel
	input: r1 (int), r2 (int), r3 (int)
	return: total resistance (double)
	precondition: r1, r2, and r3 must be positive ints
	postcondition: returns the total resistance in ohms
*/

double calculate_force(double mass1, double mass2, double distance);
/*
	func: calculate_force
	desc: calculates the gravitational force between two masses
	input: mass1 (double), mass2 (double), distance (double)
	return: gravitational force (double)
	precondition: mass1, mass2, and distance must be positive
	postcondition: returns the gravitational force in newtons
*/


double calculate_distance_between_points(double x1, double y1, double x2, double y2);
/*
	func: calculate_distance_between_points
	desc: calculates the distance between 2 points using distance formula
	input: x1 (double), y1 (double), x2 (double), y2 (double)
	return: distance between the points (double)
	precondition: none
	postcondition: returns in units of the coordinate system
*/

char calculate_character_encoding(char c, int offset);
/*
	func: calculate_character_encoding
	desc: calculates the encoding of a character with a given offset
	input: c (char), offset (int)
	return: encoded character (char)
	precondition: none
	postcondition: none
*/

double calculate_general_equation(double x, double y, double z, int a);
/*
	func: calculate_general_equation
	desc: calculates the result of the specified general equation with 4 inputs
	input: x (double), y (double), z (double), a (int)
	return: result of the general equation (double)
	precondition: none
	postcondition: none
*/