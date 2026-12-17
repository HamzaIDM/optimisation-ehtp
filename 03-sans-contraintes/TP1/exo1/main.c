#include <stdio.h>
#include <stdlib.h>

#include "outils.h"

int main()
{
    float** A = NULL;
    float* x = NULL;
    float* b = NULL;
    float* grad = NULL;

    int nRow , mColumn , i , j;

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

    if(A == NULL || x == NULL || b == NULL || grad == NULL)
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

    printf("\nThe gradient is: ");
    for(i = 0 ; i < nRow ; i++)
    {
       printf("%.3f\t",grad[i]);

    }

    freeMatrix(A, nRow);
    free(b);
    free(x);
    free(grad);


    return 0;
}
