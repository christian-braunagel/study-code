/*
 * File: readFile_charwise.c
 * Description: This program is used as an example to explain the usage of file I/O functions in C.
 * It applies fgetc() to read a file character by character.
 * However, the idea can be applied to other reading functions as well.
 */

#include <stdio.h>

int main(int argc, char **argv)
{

    if (argc < 2)
    {
        printf("No file name provided. Please provide a file name as a command-line argument.\n");
        return 1;
    }

    FILE *pFile = fopen(argv[1], "r");

    if (pFile == NULL)
    {
        printf("Error opening file.\n");
        return 1;
    }

    int c;
    while ((c = fgetc(pFile)) != EOF)
    {
        // Writes a single character to stdout
        putchar(c);
    }
    fclose(pFile);

    return 0;
}