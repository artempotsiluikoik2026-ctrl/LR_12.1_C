//ЛР 12.1 C

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "BinFile.h"


int main()
{
    // binary files
    char fname[100];                    // ім'я першого файлу
    printf("enter file name 1: "); scanf("%s", fname);

    CreateBIN(fname);                   // ввели рядки файлу з клавіатури
    PrintBIN(fname);                    // вивели вміст першого файлу на екран

    char gname[100];                    // ім'я другого файлу
    printf("enter file name 2: "); scanf("%s", gname);

    ProcessBIN1(fname, gname);          // переписали потрібні символи у другий файл
    PrintBIN(gname);                    // вивели вміст другого файлу на екран

    return 0;
}