#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "outils.h"

int main()
{
    double* x = allouerVecteur(2);

    if(x == NULL)
    {
        printf("Erreur d'allocation memoire!\n");
        exit(1);
    }

    x[0] = x[1] = 0;

    boucleExterne(x);

    free(x);
    return 0;
}
