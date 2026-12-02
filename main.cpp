#include <stdio.h>
#include "GnomeSort.h"
#include "ExchangeSort.h"
#include "InsertionSort.h"
#include "SelectionSort.h"

#define MAX_SIZE 100

/* Вывод массива */
void PrintMass(int *mass, int n)
{
    int i;

    for (i = 0; i < n; i++)
    {
        printf("%d ", mass[i]);
    }
    printf("\n");
}

int main(void)
{
    int mass[MAX_SIZE];
    int n, i, choice;

    printf("Enter the number of elements (1...%d): ", MAX_SIZE);

    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_SIZE)
    {
        printf("Error: invalid number of elements\n");
    }
    else
    {
        printf("Enter %d integers: ", n);

        /* читаем числа; цикл остановится, если ввели не число */
        for (i = 0; i < n && scanf("%d", &mass[i]) == 1; i++)
        {
        }

        if (i < n)
        {
            printf("Error: an invalid value was entered\n");
        }
        else
        {
            printf("Choose a sorting algorithm:\n");
            printf("1 - GnomeSort\n");
            printf("2 - ExchangeSort\n");
            printf("3 - InsertionSort\n");
            printf("4 - SelectionSort\n");
            printf("Your choice: ");

            /* сразу проверяем: ввели число и оно от 1 до 4 */
            if (scanf("%d", &choice) != 1 || choice < 1 || choice > 4)
            {
                printf("Error: invalid menu choice\n");
            }
            else
            {
                /* выбираем сортировку по номеру */
                if (choice == 1)
                {
                    GnomeSort(mass, n);
                }
                else if (choice == 2)
                {
                    ExchangeSort(mass, n);
                }
                else if (choice == 3)
                {
                    InsertionSort(mass, n);
                }
                else if (choice == 4)
                {
                    SelectionSort(mass, n);
                }
                printf("Sorted array: ");
                PrintMass(mass, n);
            }
        }
    }

    return 0;
}
