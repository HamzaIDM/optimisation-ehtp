#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "outils.h"
#include "gradientConjugue.h"


void direction(float* grad , float* d , float beta , int N)
{
    int i;

    for(i = 0 ; i < N ; i++)
    {
        d[i] = grad[i] + beta * d[i];
    }
}

float scalaerRho(float** A , float* grad , float* d , int N)
{
    float numerator = 0.0 , denominator = 0.0;
    float* Ad = allouerVecteur(N);

    if(Ad == NULL)
    {
        printf("Allocation problem appears!!\n");
        exit(1);
    }

    MatriceVector(A , Ad , d , N , N);
    vectorVector(grad , d , &numerator , N);
    vectorVector(Ad , d , &denominator , N);

    free(Ad);

    return numerator / denominator;
}

float fonctionQuadratique(float** A , float* b , float* x , int N)
{
    float xAx = 0.0 , bx = 0.0;
    float* Ax = allouerVecteur(N);

    if(Ax == NULL)
    {
        printf("Allocation problem appears!!\n");
        exit(1);
    }

    MatriceVector(A , Ax , x , N , N);
    vectorVector(x , Ax , &xAx , N);
    vectorVector(b , x , &bx , N);

    free(Ax);

    return 0.5 * xAx + bx;
}


int gradientConjugue(float** A , float* b , float* x , int N , float epsilon , int maxIter)
{
    float rho = 0.0 , beta = 0.0 , normeGradient = 0.0 , normeAncienGradient = 0.0;
    float* grad = allouerVecteur(N);
    float* d = allouerVecteur(N);
    int i , iterations = 0;

    if(grad == NULL || d == NULL)
    {
        printf("Allocation problem!!\n");
        exit(1);
    }


    gradient(A , x , grad , b , N , N);
    normeGradient = euclidienneNorme(grad , N);

    for(i = 0 ; i < N ; i++)
        d[i] = grad[i];

    while(normeGradient >= epsilon && iterations < maxIter)
    {

        rho = scalaerRho(A , grad , d , N);


        for(i = 0 ; i < N ; i++)
            x[i] -= rho * d[i];


        normeAncienGradient = normeGradient;
        gradient(A , x , grad , b , N , N);
        normeGradient = euclidienneNorme(grad , N);


        beta = (normeGradient * normeGradient) / (normeAncienGradient * normeAncienGradient);


        direction(grad , d , beta , N);

        iterations++;
    }

    free(grad);
    free(d);

    return iterations;
}
