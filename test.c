#include <stdio.h>

/* 
 * Multi-line Comment:
 * Test program for s2html syntax highlighter engine.
 */

#define MAX_COUNT 100 // Single-line comment: Preprocessor macro definition

int main()
{
    // Print a simple string literal
    printf("Hello, World!\n");

    int number = 42;
    float pi = 3.14159;

    if (number < MAX_COUNT)
    {
        printf("Number is within limits: %f\n", pi);
    }
    else
    {
        printf("Limit exceeded!\n");
    }

    return 0;
}