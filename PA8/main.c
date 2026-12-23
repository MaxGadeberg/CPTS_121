/*
author: Max Gadeberg
class: cpts 121
name: PA8
date: 12/9/26
*/

#include <ctype.h>
#include <stdio.h>

typedef struct occurrences
{
    int num_occurrences;
    double frequency;
} Occurrences;

char* my_str_n_cat(char* destination, const char* source, int n)
{
    char* end = destination;
    const char* current = source;
    int copied = 0;

    while (*end != '\0')
        end++;

    while (copied < n && *current != '\0')
    {
        *end = *current;
        end++;
        current++;
        copied++;
    }

    *end = '\0';
    return destination;
}

int binary_search(const int array[], int n, int target)
{
    int left = 0;
    int right = n - 1;

    while (left <= right)
    {
        int mid = left + (right - left) / 2;

        if (array[mid] == target)
            return mid;
        if (target < array[mid])
            right = mid - 1;
        else
            left = mid + 1;
    }

    return -1;
}

int compare_strings(const char* left, const char* right)
{
    while (*left != '\0' && *right != '\0' && *left == *right)
    {
        left++;
        right++;
    }

    return (unsigned char)*left - (unsigned char)*right;
}

void bubble_sort(char* strings[], int count)
{
    int unsorted = count - 1;

    while (unsorted > 0)
    {
        int current;

        for (current = 1; current <= unsorted; current++)
        {
            if (compare_strings(strings[current], strings[current - 1]) < 0)
            {
                char* temporary = strings[current];
                strings[current] = strings[current - 1];
                strings[current - 1] = temporary;
            }
        }

        unsorted--;
    }
}

int palindrome_helper(const char* string, int left, int right)
{
    while (left < right && isspace((unsigned char)string[left]))
        left++;
    while (left < right && isspace((unsigned char)string[right]))
        right--;

    if (left >= right)
        return 1;
    if (string[left] != string[right])
        return 0;

    return palindrome_helper(string, left + 1, right - 1);
}

int is_palindrome(const char* string, int length)
{
    return palindrome_helper(string, 0, length - 1);
}

int is_prime_helper(unsigned int number, unsigned int divisor)
{
    if (divisor > number / divisor)
        return 1;
    if (number % divisor == 0)
        return 0;

    return is_prime_helper(number, divisor + 1);
}

int is_prime(unsigned int number)
{
    if (number < 2)
        return 0;

    return is_prime_helper(number, 2);
}

unsigned int sum_primes(unsigned int n)
{
    if (n < 2)
        return 0;

    return (is_prime(n) ? n : 0) + sum_primes(n - 1);
}

void maximum_occurences(const char* string, Occurrences occurrences[],
    int* maximum, char* character)
{
    int counts[256] = { 0 };
    int total = 0;
    int i;
    int max_count = 0;
    unsigned char max_character = '\0';
    const unsigned char* current = (const unsigned char*)string;

    while (*current != '\0')
    {
        counts[*current]++;
        total++;
        current++;
    }

    for (i = 0; i < 256; i++)
    {
        occurrences[i].num_occurrences = counts[i];
        occurrences[i].frequency =
            total == 0 ? 0.0 : (double)counts[i] / total;

        if (counts[i] > max_count)
        {
            max_count = counts[i];
            max_character = (unsigned char)i;
        }
    }

    *maximum = max_count;
    *character = (char)max_character;
}

int main(void)
{

    // 1
    char destination[50] = "hello ";
    const char source[] = "world!";
    my_str_n_cat(destination, source, 5);
    printf("concatenation: %s\n", destination);

    // 2
    int numbers[] = { 2, 5, 8, 12, 17, 23 };
    printf("binary search index: %d\n", binary_search(numbers, 6, 12));

    // 3
    char* words[] = { "pear", "apple", "orange", "banana" };
    bubble_sort(words, 4);
    printf("sorted strings:");
    for (int i = 0; i < 4; i++) {
        printf(" %s", words[i]);
    }
    printf("\n");

    // 4
    const char palindrome[] = "race car";
    printf("is palindrome: %d\n", is_palindrome(palindrome, sizeof(palindrome) - 1));

    // 5
    printf("sum of primes through 10: %u\n", sum_primes(10));

    // 6
    const char text[] = "test string";
    Occurrences occurrences[256];
    int maximum;
    char character;

    maximum_occurences(text, occurrences, &maximum, &character);
    printf("most frequent character: '%c' (%d occurrences)\n",
        character, maximum);
    printf("frequency of t: %.3f\n", occurrences[(unsigned char)'t'].frequency);

    return 0;
}
