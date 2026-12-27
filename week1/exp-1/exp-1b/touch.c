
#include <stdio.h>

int main(int argc, char *argv[])
{
    FILE *fp;

    if (argc != 2)
    {
        printf("Usage: ./touch_sim filename\n");
        return 1;
    }

    fp = fopen(argv[1], "a");

    if (fp == NULL)
    {
        printf("Unable to create file\n");
        return 1;
    }

    printf("File created successfully\n");

    fclose(fp);

    return 0;
}
