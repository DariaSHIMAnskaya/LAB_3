#include "GnomeSort.h"

void GnomeSort(int mass[], int n)
{
    int i = 0;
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