#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "outils.h"
#include "gradientConjugue.h"

int main()
{
    float epsilon = 1e-6 , valeurMin = 0.0;
    float** A = NULL;
    float* x = NULL;
    float* b = NULL;
    float* grad = NULL;

    int N = 3 , maxIter = 100 , i , iterations = 0;

    A = allouerMatrice(N , N);
    x = allouerVecteur(N);
    b = allouerVecteur(N);
    grad = allouerVecteur(N);

    if(A == NULL || x == NULL || b == NULL || grad == NULL)
    {
        printf("Allocation problem appears!!\n");
        exit(1);
    }

    // a) exemple numerique

    A[0][0] = 4;  A[0][1] = 1;  A[0][2] = 1;
    A[1][0] = 1;  A[1][1] = 3;  A[1][2] = -1;
    A[2][0] = 1;  A[2][1] = -1; A[2][2] = 2;

    b[0] = 1;
    b[1] = 2;
    b[2] = 3;

    x[0] = 0;
    x[1] = 0;
    x[2] = 0;

    iterations = gradientConjugue(A , b , x , N , epsilon , maxIter);

    // b) solution approchee x*

    printf("x* = ( ");
    for(i = 0 ; i < N ; i++)
        printf("%.3f ", x[i]);
    printf(")\n\n");

    // c) verification : grad f(x*) = A x* + b ~ 0

    gradient(A , x , grad , b , N , N);

    printf("grad f(x*) = ( ");
    for(i = 0 ; i < N ; i++)
        printf("%e ", grad[i]);
    printf(")\n");
    printf("||grad f(x*)|| = %e\n\n", euclidienneNorme(grad , N));

    // d) valeur minimale f(x*)

    valeurMin = fonctionQuadratique(A , b , x , N);
    printf("f(x*) = %.3f\n\n", valeurMin);

    // e) nombre d'iterations

    printf("Nombre d'iterations : %d\n\n", iterations);

    freeMatrix(A , N);
    free(b);
    free(x);
    free(grad);

    return 0;
}
