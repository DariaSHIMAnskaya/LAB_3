#include "GnomeSort.h"

void GnomeSort(int *mass, size_t n)
{
    // Защита от пустого массива (n == 0), чтобы n - 1 не превратилось в огромное число
    if (n < 2)
    {
        return;
    }
    size_t i = 0;
    int temp;

    while (i < n - 1)
    {
        if (mass[i] > mass[i + 1])
        {
            /* меняем местами соседние элементы */
            temp = mass[i];
            mass[i] = mass[i + 1];
            mass[i + 1] = temp;
            i = 0; /* после обмена начинаем проверку с начала */
        }
        else
        {
            i++; /* пара в порядке, идём дальше */
        }
    }
}