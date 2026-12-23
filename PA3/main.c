#include "header.h"

int main() {

	FILE* data = fopen("data.txt", "r");
	FILE* output = fopen("output.txt", "w");

	int id1 = read_integer(data);
	double gpa1 = read_double(data);
	int standing1 = read_integer(data);
	double age1 = read_double(data);

	int id2 = read_integer(data);
	double gpa2 = read_double(data);
	int standing2 = read_integer(data);
	double age2 = read_double(data);

	int id3 = read_integer(data);
	double gpa3 = read_double(data);
	int standing3 = read_integer(data);
	double age3 = read_double(data);

	int id4 = read_integer(data);
	double gpa4 = read_double(data);
	int standing4 = read_integer(data);
	double age4 = read_double(data);

	int id5 = read_integer(data);
	double gpa5 = read_double(data);
	int standing5 = read_integer(data);
	double age5 = read_double(data);

	double sum_gpa = calculate_sum(gpa1, gpa2, gpa3, gpa4, gpa5);
	double sum_standing = calculate_sum(standing1, standing2, standing3, standing4, standing5);
	double sum_age = calculate_sum(age1, age2, age3, age4, age5);

	double mean_gpa = calculate_mean(sum_gpa, 5);
	double mean_standing = calculate_mean(sum_standing, 5);
	double mean_age = calculate_mean(sum_age, 5);

	fprintf(output, "%.2lf\n", mean_gpa);
	fprintf(output, "%.2lf\n", mean_standing);
	fprintf(output, "%.2lf\n", mean_age);

	double gpa_dev1 = calculate_deviation(gpa1, mean_gpa);
	double gpa_dev2 = calculate_deviation(gpa2, mean_gpa);
	double gpa_dev3 = calculate_deviation(gpa3, mean_gpa);
	double gpa_dev4 = calculate_deviation(gpa4, mean_gpa);
	double gpa_dev5 = calculate_deviation(gpa5, mean_gpa);

	double gpa_var = calculate_variance(gpa_dev1, gpa_dev2, gpa_dev3, gpa_dev4, gpa_dev5, 5);
	double gpa_std = calculate_standard_deviation(gpa_var);
	
	// new ln
	fprintf(output, "\n");

	fprintf(output, "%.2lf\n", gpa_std);

	double gpa_min = find_min(gpa1, gpa2, gpa3, gpa4, gpa5);
	fprintf(output, "%.2lf\n", gpa_min);

	double gpa_max = find_max(gpa1, gpa2, gpa3, gpa4, gpa5);
	fprintf(output, "%.2lf\n", gpa_max);

	fclose(data);
	fclose(output);

	return 0;
}