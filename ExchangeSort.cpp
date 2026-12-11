#include "ExchangeSort.h"

void ExchangeSort(int *mass, size_t n)
{
    if (n < 2)
    {
        return;
    }
    size_t i, j;
    int temp;

    for (i = 0; i < n - 1; i++)
    {
        /* элементы с 0-го по i-й уже упорядочены, берём (i+1)-й */
        j = i + 1;
        while (j > 0 && mass[j - 1] > mass[j])
        {
            temp = mass[j - 1];
            mass[j - 1] = mass[j];
            mass[j] = temp;
            j--; /* элемент сдвинулся на одну позицию к началу */
        }
    }
}