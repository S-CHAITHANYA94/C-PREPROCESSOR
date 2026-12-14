
#include <stdio.h>
#include "header.h"

#define PI 3.14
#define SQUARE(x) ((x)*(x))

int main()
{
    int a = 5;
    float b = PI;

    //single line comment

    printf("SQUARE = %d\n", SQUARE(a));
    printf("Value = %f\n", b);

    /*
    multi line comment
    printf("Square = %d\n", SQUARE(a));
    */

    return 0;
}
