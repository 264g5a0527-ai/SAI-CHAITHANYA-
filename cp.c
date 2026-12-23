
#include <stdio.h>
#include <dirent.h>
#include <string.h>

void ls()
{
    DIR *d;
    struct dirent *dir;

    d = opendir(".");
    if (d)
    {
        while ((dir = readdir(d)) != NULL)
            printf("%s\n", dir->d_name);

        closedir(d);
    }
    else
        printf("Unable to open directory\n");
}

void cp(char *src, char *dest)
{
    FILE *fp1, *fp2;
    char ch;

    fp1 = fopen(src, "r");
    fp2 = fopen(dest, "w");

    if (fp1 == NULL || fp2 == NULL)
    {
        printf("File opening error\n");
        if (fp1) fclose(fp1);
        if (fp2) fclose(fp2);
        return;
    }

    while ((ch = fgetc(fp1)) != EOF)
        fputc(ch, fp2);

    printf("File copied successfully\n");

    fclose(fp1);
    fclose(fp2);
}

void grep(char *word, char *filename)
{
    FILE *fp;
    char line[200];

    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("File not found\n");
        return;
    }

    while (fgets(line, sizeof(line), fp))
    {
        if (strstr(line, word))
            printf("%s", line);
    }

    fclose(fp);
}

void touch(char *filename)
{
    FILE *fp = fopen(filename, "a");

    if (fp != NULL)
    {
        printf("File created successfully\n");
        fclose(fp);
    }
    else
        printf("Unable to create file\n");
}

void cat(char *filename)
{
    FILE *fp;
    char ch;

    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("File not found\n");
        return;
    }

    while ((ch = fgetc(fp)) != EOF)
        putchar(ch);

    fclose(fp);
}

int main()
{
    int choice;
    char file1[100], file2[100], word[100];

    while (1)
    {
        printf("\n1. ls\n2. cp\n3. grep\n");
        printf("4. touch\n5. cat\n6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                ls();
                break;

            case 2:
                printf("Enter source file: ");
                scanf("%99s", file1);
                printf("Enter destination file: ");
                scanf("%99s", file2);
                cp(file1, file2);
                break;

            case 3:
                printf("Enter word to search: ");
                scanf("%99s", word);
                printf("Enter filename: ");
                scanf("%99s", file1);
                grep(word, file1);
                break;

            case 4:
                printf("Enter filename: ");
                scanf("%99s", file1);
                touch(file1);
                break;

            case 5:
                printf("Enter filename: ");
                scanf("%99s", file1);
                cat(file1);
                break;

            case 6:
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}
