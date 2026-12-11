#include "SelectionSort.h"

void SelectionSort(int *mass, size_t n)
{
    // Защита от переполнения n - 1 при n == 0 (и лишней работы при n == 1)
    if (n < 2)
    {
        return;
    }
    size_t last, i, max_i;
    int temp;

    for (last = n - 1; last > 0; last--)
    {
        /* ищем индекс максимума среди элементов с 0-го по last */
        max_i = 0;
        for (i = 1; i <= last; i++)
        {
            if (mass[i] > mass[max_i])
            {
                max_i = i;
            }
        }

        /* меняем максимум с последним элементом области поиска */
        temp = mass[max_i];
        mass[max_i] = mass[last];
        mass[last] = temp;
    }
}