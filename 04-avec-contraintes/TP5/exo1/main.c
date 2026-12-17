#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "outils.h"

int main()
{
    double* x = allouerVecteur(3);

    if(x == NULL)
    {
        printf("Erreur d'allocation memoire!\n");
        exit(1);
    }

    // point de depart

    x[0] = x[1] = x[2] = 0;

    boucleExterne(x);

    free(x);
    return 0;
}
