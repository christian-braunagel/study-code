#include <stdio.h>
int main()
{

    int x = 2;
    int y = 1;

    switch (x)
    {
    case 1:
        printf("A");
        y += 2;
        break;
    case 2:
        printf("B");
        y += 3;
    case 3:
        printf("C");
        y *= 2;
    case 4:
        printf("D");
        y--;
        break;
    default:
        printf("E");
    }

    switch (y)
    {
    case 7:
        printf("F");
        break;
    case 8:
        printf("G");
    default:
        printf("H");
    }

    printf("%d", y);

    return 0;
}