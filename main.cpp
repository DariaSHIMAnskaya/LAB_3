#include <stdio.h>
#include "GnomeSort.h"
#include "ExchangeSort.h"
#include "InsertionSort.h"
#include "SelectionSort.h"

int main()
{
    int mass[9] = {9,8,7,6,5,4,3,2,1};
    SelectionSort(mass,9);
    for(int var = 0; var < 9; var++)
    {
        printf("%d ", mass[var]);
    }
}
