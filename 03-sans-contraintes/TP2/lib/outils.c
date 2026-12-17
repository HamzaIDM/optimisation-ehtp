#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "outils.h"

float* allouerVecteur(int len)
{
    return (float*)malloc(len * sizeof(float));
}

float** allouerMatrice(int len1 , int len2)
{
    float** Matrice;
    int i;

    Matrice = (float**)malloc(len1 * sizeof(float*));

    if (Matrice == NULL)
        return NULL;

    for(i = 0 ; i < len1 ; i++)
    {
        Matrice[i] = (float*)malloc(len2 * sizeof(float));
    }
    return Matrice;
}

void freeMatrix(float** A , int N)
{
    int i;
    if( A == NULL)
        return;

    for(i = 0 ; i < N ; i++)
        free(A[i]);

    free(A);
}

void mat_vec(float** A , float* x , float* y , int N , int M)
{
    int i , j;

    for(i = 0 ; i < N ; i++)
    {
        y[i] = 0.0;
        for(j = 0 ; j < M ; j++)
        {
            y[i] += A[i][j] * x[j] ;
        }

    }
}

void gradient(float** A , float* x , float* grad ,float* b, int N , int M)
{
    int i;
    float* y = allouerVecteur(N);

    if(y == NULL)
    {
        printf("Allocation problem appears!!\n");
        exit(1);
    }

    mat_vec(A , x , y , N , M);

    for(i = 0 ; i < N ; i++)
        grad[i] = y[i] + b[i];


    free(y);
}

float euclidienneNorme(float* v , int len)
{
    float s = 0.0;
    int i;

    for(i = 0; i < len ; i++)
    {
        s += powf(v[i] , 2);
    }

    return sqrtf(s);
}


void MatriceVector(float** A , float* result , float* v , int N , int M)
{
    int i , j;

    for(i = 0 ; i < N ; i++)
        result[i] = 0;


    for(i = 0 ; i < N ; i++)
    {
        for(j = 0 ; j < M ; j++)
        {
            result[i] += A[i][j]*v[j] ;
        }
    }
}


void vectorVector(float* v1 , float* v2, float* result , int N)
{
    int i ;

    *result = 0;

    for(i = 0 ; i < N ; i++)
    {
        *result += v1[i] * v2[i];
    }
}
