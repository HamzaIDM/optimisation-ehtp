#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "outils.h"

int main()
{
    float epsilon = 1e-6;
    float* x = NULL;
    float* gradient = NULL;

    int nbIterationsMax = 100 , nbIterations = 0;

    x = allouerVecteur(2);

    if(x == NULL)
    {
        printf("Erreur d'allocation memoire !!\n");
        exit(1);
    }

    // point de depart x_0

    x[0] = 0;
    x[1] = 0;


    methodeNewton(x , epsilon , nbIterationsMax , &nbIterations);

    gradient = gradientF(x);

    if(gradient == NULL)
    {
        printf("Erreur d'allocation memoire !!\n");
        exit(1);
    }

    printf("\nResultat final :\n");
    printf("\tNombre d'iterations : %d\n\n", nbIterations);
    printf("\tx* = ( %.5f  %.5f )\n\n", x[0] , x[1]);
    printf("\tf(x*) = %e\n\n", f(x));
    printf("\t||grad f(x*)|| = %e\n\n", normeEuclidienne(gradient , 2));

    free(gradient);
    free(x);

    return 0;
}
