
#include <stdio.h>
#include <string.h>
int main(int argc, char *argv[])
{
    FILE *fp;
    char line[500];
    int found = 0;
    if (argc != 3)
    {
        printf("Usage: ./grep_sim word filename\n");
        return 1;
    }
    fp = fopen(argv[2], "r");
    if (fp == NULL)
    {
        printf("File not found\n");
        return 1;
    }
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (strstr(line, argv[1]) != NULL)
        {
            printf("%s", line);
            found = 1;
        }
    }
    if (!found)
        printf("Word not found\n");
    fclose(fp);
    return 0;
}
