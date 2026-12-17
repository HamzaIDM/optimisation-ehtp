#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "outils.h"

int main()
{

    float normeGradient = 0.0 , alpha = 0.0 , denominator = 0.0 , numerator = 0.0;
    float** A = NULL;
    float* x = NULL;
    float* b = NULL;
    float* grad = NULL;
    float* result_vect = NULL;

    int nRow , mColumn , i , j , iterations = 0;

    do{
        printf("Enter number of rows: ");
        scanf("%d",&nRow);
        printf("Enter number of columns: ");
        scanf("%d",&mColumn);

    }while(nRow <= 1 || mColumn < 1);

    A = allouerMatrice(nRow , mColumn);
    x = allouerVecteur(mColumn);
    b = allouerVecteur(nRow);
    grad = allouerVecteur(nRow);
    result_vect = allouerVecteur(nRow);

    if(A == NULL || x == NULL || b == NULL || grad == NULL || result_vect == NULL)
    {
        printf("Allocation problem appears!!\n");
        exit(1);
    }
    printf("Enter the elements of the matrix A: \n");

    for(i = 0 ; i < nRow ; i++)
    {
        for(j = 0 ; j < mColumn ; j++)
        {
            printf("\tA[%d][%d] = ", i+1 , j+1);
            scanf("%f",&A[i][j]);
        }
    }

    printf("\n");

    printf("Enter the elements of the vector b:\n ");


    for(i = 0 ; i < nRow ; i++)
    {
        printf("\tb[%d] = ", i+1);
        scanf("%f",&b[i]);
    }

    printf("\n");

    printf("Enter the elements of the vector x:\n ");


    for(j = 0 ; j < mColumn ; j++)
    {
        printf("\tx[%d] = ", j+1);
        scanf("%f",&x[j]);
    }

    printf("\n");

    gradient(A , x , grad , b , nRow , mColumn);
    normeGradient = euclidienneNorme(grad , nRow);

    while(normeGradient >= 1e-6)
    {

        vectorVector(grad , grad , &numerator , nRow);
        MatriceVector(A , result_vect , grad , nRow , mColumn);
        vectorVector(grad , result_vect , &denominator , nRow);

        alpha = numerator / denominator;


        for(j = 0 ; j < mColumn ; j++)
            x[j] -= alpha * grad[j];


        gradient(A , x , grad , b , nRow , mColumn);
        normeGradient = euclidienneNorme(grad , nRow);

        iterations++;
    }

    printf("( ");

    for(j = 0 ; j < mColumn ; j++)
        printf("%f ",x[j]);

    printf(") is an approximation of a minimizer of f ! It takes %d iterations\n",iterations);

    freeMatrix(A, nRow);
    free(b);
    free(x);
    free(grad);
    free(result_vect);


    return 0;
}
