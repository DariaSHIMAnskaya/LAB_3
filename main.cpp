#include <stdio.h>         // Подключаем библиотеку стандартного ввода-вывода (для printf и scanf)
#include <stdlib.h>        // Подключаем стандартную библиотеку для работы с памятью (calloc и free)
#include "GnomeSort.h"
#include "ExchangeSort.h"
#include "InsertionSort.h"
#include "SelectionSort.h"
#define MAX_ELEMENTS 100000 // макс допустимый размер массива

/* Функция выделения памяти под динамический массив */
int *CreateArray(size_t n) // Возвращает адрес массива или NULL, если память выделить не удалось
{
    // проверяем границы
    if (n == 0 || n > MAX_ELEMENTS)
    {
        return NULL;
    }
    // Выделяем память под n элементов размера int и обнуляем её; (int *) приводит тип указателя
    int *ptr = (int *)calloc(n, sizeof(int));
    return ptr; // Возвращаем адрес выделенной памяти
}

/* Функция вывода массива на экран */
void PrintMass(int *mass, size_t n) // Принимает указатель на массив и его размер
{
    for (size_t i = 0; i < n; i++) // Проходим по всем индексам массива от 0 до n-1
    {
        printf("%d ", mass[i]);
    }
    printf("\n");
}

/* Главная функция */
int main(void)
{
    int *mass = NULL; // указатель на массив
    int tmp_n = 0;   // для безопасного чтения через scanf
    size_t n = 0;        // количество эл-ов массива
    size_t i = 0;        // счётчик для циклов
    int choice = 0;   // хранение номера выбранной сортировки

    printf("Enter the number of elements 1...%d: ", MAX_ELEMENTS);

    if (scanf("%d", &tmp_n) != 1 || tmp_n < 1 || tmp_n > MAX_ELEMENTS)
    {
        printf("Error: invalid number of elements\n");
    }
    else
    {
        n = (size_t)tmp_n; // проверенное положительное число в переменную типа size_t
        mass = CreateArray(n); // Вызываем функцию и сохраняем адрес нового массива в mass

        if (mass == NULL)
        {
            printf("Error: not enough memory\n");
        }
        else
        {
            printf("Enter %zu integers: ", n); // %zu —  для вывода типа size_t

            for (i = 0; i < n && scanf("%d", &mass[i]) == 1; i++)
            {
                // Тело цикла пустое, чтение и запись в условии цикла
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

                if (scanf("%d", &choice) != 1 || choice < 1 || choice > 4)
                {
                    printf("Error: invalid menu choice\n");
                }
                else
                {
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

            // Освобождаем выделенную динамическую память
            free(mass);
            mass = NULL; // Зануляем указатель, чтобы не обратиться к удалённой памяти
        }
    }

    return 0;
}
