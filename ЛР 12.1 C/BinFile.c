//BinFile.c

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "BinFile.h"

void CreateBIN(char* fname)    // створення файлу символів з введених рядків
{
    FILE* f;
    if ((f = fopen(fname, "wb")) == NULL)      // відкрили файл для запису
    {
        fprintf(stderr, "Error opening file '%s'\n", fname);
        return;
    }

    char ch;                   // відповідь користувача – чи продовжувати введення
    char s[81];                // введений користувачем рядок
    int i;
    do
    {
        getchar();             // очищуємо буфер клавіатури – щоб не було символу
        // "кінець рядка", який залишився після попереднього вводу
        printf("enter line: "); fgets(s, sizeof(s), stdin);   // ввели рядок
        for (i = 0; s[i] != '\0' && s[i] != '\n'; i++)        // скануємо введений рядок
            fwrite(&s[i], sizeof(char), 1, f);                // записали символ у файл
        printf("continue? (y/n): "); scanf(" %c", &ch);
    } while (ch == 'y' || ch == 'Y');
    printf("\n");

    fclose(f);                 // закрили файл
}

void PrintBIN(char* fname)     // виведення файлу на екран
{
    FILE* f;
    if ((f = fopen(fname, "rb")) == NULL)      // відкрили файл для зчитування
    {
        fprintf(stderr, "Error opening file '%s'\n", fname);
        return;
    }

    char c;                                    // прочитаний символ
    while (fread(&c, sizeof(c), 1, f) == 1)    // поки можна прочитати символ
    {
        printf("%c\n", c);                     // виводимо його на екран
    }
    printf("\n");

    fclose(f);
}

void ProcessBIN1(char* fname, char* gname)     // переписати із файлу f у файл g
{                                              // символи, після яких іде цифра
    FILE* f;
    FILE* g;
    if ((f = fopen(fname, "rb")) == NULL)      // відкрили файл для зчитування
    {
        fprintf(stderr, "Error opening file '%s'\n", fname);
        return;
    }
    if ((g = fopen(gname, "wb")) == NULL)      // відкрили файл для запису
    {
        fprintf(stderr, "Error opening file '%s'\n", gname);
        fclose(f);
        return;
    }

    char c;                                    // поточний символ
    char next;                                 // символ, який іде після поточного

    if (fread(&c, sizeof(c), 1, f) == 1)                   // прочитали перший символ
    {
        while (fread(&next, sizeof(next), 1, f) == 1)      // поки можна прочитати наступний
        {
            if (next >= '0' && next <= '9')                // якщо наступний – цифра
                fwrite(&c, sizeof(c), 1, g);               // записуємо поточний у файл g
            c = next;                                      // наступний стає поточним
        }
    }

    fclose(f);
    fclose(g);
}