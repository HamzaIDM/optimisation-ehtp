#include <stdio.h>
#include <stdlib.h>

#include "outils.h"


int main()
{
    float* x = NULL;
    float* direction  = NULL;
    float* gradient = NULL;
    float c = 1e-4;
    float beta = 0.5;
    float lambda = 0.0;
    float epsilon = 1e-6;

    int nbIterationsMax = 10000 , nbIterations = 0;

    x = allouerVecteur(2);
    direction = allouerVecteur(2);

    if(x == NULL || direction == NULL)
    {
        printf("Erreur d'allocation memoire !!\n");
        exit(1);
    }

    // point de depart x_0

    x[0] = 0;
    x[1] = 0;

    // test de la recherche du pas d'Armijo au point x_0
    // avec la direction de descente d = - grad f(x_0)

    gradient = gradientF(x);

    if(gradient == NULL)
    {
        printf("Erreur d'allocation memoire !!\n");
        exit(1);
    }

    direction[0] = -gradient[0];
    direction[1] = -gradient[1];

    lambda = recherchePasArmijo(x , direction , c , beta);

    printf("lambda (x_0) = %.6f\n\n",lambda);

    free(gradient);

    // methode DFP (quasi-Newton, pas d'Armijo)

    nbIterations = methodeDFP(x , epsilon , nbIterationsMax);

    printf("\nx* = ( %.5f %.5f )\n\n", x[0] , x[1]);

    gradient = gradientF(x);

    if(gradient == NULL)
    {
        printf("Erreur d'allocation memoire !!\n");
        exit(1);
    }

    printf("grad f(x*) = ( %e %e )\n", gradient[0] , gradient[1]);
    printf("||grad f(x*)|| = %e\n\n", normeEuclidienne(gradient , 2));

    printf("f(x*) = %e\n\n", f(x));

    printf("Nombre d'iterations : %d\n\n", nbIterations);

    free(gradient);
    free(x);
    free(direction);

    return 0;
}
