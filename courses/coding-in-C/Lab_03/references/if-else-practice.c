#include <stdio.h>

int main()
{

    int x = 8;
    int y = 3;
    if (x > 5 && y < 5)
    {
        printf("A");
        x -= 3;

        if (x == 5)
        {
            printf("B");
        }
        else
        {
            printf("C");
        }
    }
    else if (x > 10)
    {
        printf("D");
    }
    else
    {
        printf("E");
    }

    if (x > y)
    {
        printf("F");
    }
    else
    {
        printf("G");
    }

    printf("%d", x);

    return 0;
}