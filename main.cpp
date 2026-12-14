#include <stdio.h>         // Подключаем библиотеку стандартного ввода-вывода (для printf и scanf)
#include <stdlib.h>        // Подключаем стандартную библиотеку для работы с памятью (calloc и free)
#include "GnomeSort.h"
#include "ExchangeSort.h"
#include "InsertionSort.h"
#include "SelectionSort.h"
#include <time.h>          // для clock() - замер времени

#define MAX_ELEMENTS 100000 // макс допустимый размер массива


/* Информационная таблица замеров */
#define TAB_ROWS 12   // 4 сортировки * 3 типа массива
#define TAB_SIZE 1000 // для замеров

enum TypeSort { Gnome, Exchange, Insertion, Selection }; // тип сортировки
enum TypeArray { Down, Up, Random };                     // тип массива: по убыванию, по возрастанию, рандомно

struct SortTab // одна строка таблицы
{
    enum TypeSort typeSort;
    enum TypeArray typeArray;
    int size;
    clock_t time;
};

const char *sortNames[] = {"Gnome", "Exchange", "Insertion", "Selection"};
const char *arrayNames[] = {"Down", "Up", "Random"};

/* Заполняет массив нужным образом */
void FillArray(int *mass, int n, enum TypeArray type)
{
    if (type == Random)
    {
        srand(12345); // одинаковый случайный массив
    }
    for (int i = 0; i < n; i++)
    {
        if (type == Down)
        {
            mass[i] = n - i;
        }
        else if (type == Up)
        {
            mass[i] = i;
        }
        else
        {
            mass[i] = rand() % 10000;
        }
    }
}

/* Печатает таблицу в порядке, который задан массивом индексов tаbIx */
void PrintTable(struct SortTab *tab, int *tabIx)
{
    printf("--------------------------------------------------------------\n");
    printf("%-12s | %-10s | %-8s | %-10s | %s\n", "Sort Type", "Array Type", "Size", "Time (tik)", "Time (sec)");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < TAB_ROWS; i++)
    {
        struct SortTab row = tab[tabIx[i]];
        printf("%-12s | %-10s | %-8d | %-10ld | %.6f\n", sortNames[row.typeSort], arrayNames[row.typeArray],
               row.size, (long)row.time, (double)row.time / CLOCKS_PER_SEC);
    }
    printf("--------------------------------------------------------------\n");
}

/* Сортировка таблицы по возрастанию времени: меняем местами не строки, а их номера в tаbIx */
void SortTabByTime(struct SortTab *tab, int *tabIx)
{
    int i = 0;
    int temp;

    while (i < TAB_ROWS - 1)
    {
        if (tab[tabIx[i]].time > tab[tabIx[i + 1]].time)
        {
            temp = tabIx[i];
            tabIx[i] = tabIx[i + 1];
            tabIx[i + 1] = temp;
            i = 0;
        }
        else
        {
            i++;
        }
    }
}

/* Замеряет все сортировки на всех типах массива и печатает две таблицы */
void ShowTable(void)
{
    struct SortTab tab[TAB_ROWS]; // сама таблица (остаётся в порядке измерений)
    int tabIx[TAB_ROWS];          // номера строк таблицы (их порядок меняем при сортировке)
    int mass[TAB_SIZE];
    int k = 0;
    clock_t start;

    for (int s = 0; s < 4; s++)
    {
        for (int a = 0; a < 3; a++)
        {
            FillArray(mass, TAB_SIZE, (enum TypeArray)a);

            start = clock();
            if (s == Gnome)
            {
                GnomeSort(mass, TAB_SIZE);
            }
            else if (s == Exchange)
            {
                ExchangeSort(mass, TAB_SIZE);
            }
            else if (s == Insertion)
            {
                InsertionSort(mass, TAB_SIZE);
            }
            else
            {
                SelectionSort(mass, TAB_SIZE);
            }

            tab[k].typeSort = (enum TypeSort)s;
            tab[k].typeArray = (enum TypeArray)a;
            tab[k].size = TAB_SIZE;
            tab[k].time = clock() - start;
            tabIx[k] = k;
            k++;
        }
    }

    printf("Original table:\n");
    PrintTable(tab, tabIx);

    SortTabByTime(tab, tabIx);

    printf("\nSorted table (from the fastest to the slowest):\n");
    PrintTable(tab, tabIx);
}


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

                    printf("\nTiming table:\n");
                    ShowTable();
                }
            }

            // Освобождаем выделенную динамическую память
            free(mass);
            mass = NULL; // Зануляем указатель, чтобы не обратиться к удалённой памяти
        }
    }

    return 0;
}
