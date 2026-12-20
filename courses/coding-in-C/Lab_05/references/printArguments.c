/*
 * File: printArguments.c
 * Description: This program is used as an example to explain the usage of command-line arguments in C. It prints the number of arguments passed to the program and lists each argument along with its index.
 */
#include <stdio.h>

int main(int argc, char **argv)
{

    printf("Number of arguments: %d\n", argc);
    for (int i = 0; i < argc; i++)
    {
        printf("Argument %d: %s\n", i, argv[i]);
    }

    return 0;
}