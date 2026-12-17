#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "outils.h"

float* allouerVecteur(int taille)
{
    return (float*)malloc(taille * sizeof(float));
}

float** allouerMatrice(int nbLignes , int nbColonnes)
{
    float** matrice;
    int i;

    matrice = (float**)malloc(nbLignes * sizeof(float*));

    if (matrice == NULL)
        return NULL;

    for(i = 0 ; i < nbLignes ; i++)
    {
        matrice[i] = (float*)malloc(nbColonnes * sizeof(float));
    }
    return matrice;
}

void libererMatrice(float** matrice , int nbLignes)
{
    int i;
    if(matrice == NULL)
        return;

    for(i = 0 ; i < nbLignes ; i++)
        free(matrice[i]);

    free(matrice);
}

float normeEuclidienne(float* vecteur , int taille)
{
    float somme = 0.0;
    int i;

    for(i = 0; i < taille ; i++)
    {
        somme += powf(vecteur[i] , 2);
    }

    return sqrtf(somme);
}


void produitMatriceVecteur(float** matrice , float* vecteur , float* resultat , int nbLignes , int nbColonnes)
{
    int i , j;

    for(i = 0 ; i < nbLignes ; i++)
    {
        resultat[i] = 0;

        for(j = 0 ; j < nbColonnes ; j++)
        {
            resultat[i] += matrice[i][j] * vecteur[j];
        }
    }
}

float f(float* x)
{
    return pow(x[0],4) + pow(x[1],4) - 8 * pow(x[0],3) - 12 * pow(x[1],3) + 24 * pow(x[0],2) + 54 * pow(x[1],2) - 32.0 * x[0] - 108.0 * x[1] + 97;

}

float* gradientF(float* x)
{
   float* gradient = NULL;

   gradient = allouerVecteur(2);

   if(gradient != NULL)
   {
       gradient[0] = 4 * pow(x[0],3) - 24 * pow(x[0],2) + 48.0 * x[0] - 32;
       gradient[1] = 4 * pow(x[1],3) - 36 * pow(x[1],2) + 108.0 * x[1] - 108;

       return gradient;
   }
   return NULL;
}

float** hessienneF(float* x)
{
   float** hessienne = NULL;

   hessienne = allouerMatrice(2,2);

   if(hessienne != NULL)
   {
       hessienne[0][0] = 12 * pow(x[0],2) - 48.0 * x[0] + 48 ;
       hessienne[0][1] = hessienne[1][0] = 0;
       hessienne[1][1] = 12 * pow(x[1],2) - 72.0 * x[1] + 108 ;

       return hessienne;
   }
   return NULL;
}

float** inverserHessienne(float** hessienne)
{
    float** hessienneInverse = NULL;
    float determinant = hessienne[0][0] * hessienne[1][1] - hessienne[0][1] * hessienne[1][0];
    float inverseDeterminant;

   if(determinant == 0)
   {
       printf("La matrice hessienne n'est pas inversible !!\n");
       exit(1);
   }

   inverseDeterminant = 1 / determinant;

   hessienneInverse = allouerMatrice(2,2);

   if(hessienneInverse != NULL)
   {
       hessienneInverse[0][0] = inverseDeterminant * hessienne[1][1];
       hessienneInverse[0][1] = - inverseDeterminant * hessienne[0][1];

       hessienneInverse[1][0] = - inverseDeterminant * hessienne[1][0];
       hessienneInverse[1][1] = inverseDeterminant * hessienne[0][0] ;

       return hessienneInverse;
   }
   return NULL;

}


void methodeNewton(float* x , float epsilon , int nbIterationsMax , int* nbIterations)
{
    float* gradient = NULL;
    float* direction = NULL;
    float** hessienne = NULL;
    float** hessienneInverse = NULL;

    int i ;

    float norme = 0.0;

    direction = allouerVecteur(2);
    gradient = gradientF(x);

    if(direction == NULL || gradient == NULL)
    {
        printf("Erreur d'allocation memoire !!\n");
        exit(1);
    }

    norme = normeEuclidienne(gradient , 2);

    while(norme >= epsilon && *nbIterations < nbIterationsMax)
    {
        printf("\nIteration %d : ",*nbIterations);
        printf("\tx_k = ( %.5f  %.5f )\n\n", x[0] , x[1]);
        printf("\tf(x_k) = %e\n\n", f(x));
        printf("\t||grad f(x_k)|| = %e\n\n", norme);

        hessienne = hessienneF(x);
        hessienneInverse = inverserHessienne(hessienne);

        if(hessienne == NULL || hessienneInverse == NULL)
        {
            printf("Erreur d'allocation memoire !!\n");
            exit(1);
        }

        // direction de Newton : d = - H^-1 * grad f(x)

        produitMatriceVecteur(hessienneInverse , gradient , direction , 2 , 2);

        for(i = 0 ; i < 2 ; i++)
        {
            direction[i] = -direction[i];
        }

        // x_{k+1} = x_k + d

        for(i = 0 ; i < 2 ; i++)
        {
            x[i] = x[i] + direction[i];
        }

        libererMatrice(hessienne , 2);
        libererMatrice(hessienneInverse , 2);
        free(gradient);


        gradient = gradientF(x);

        if(gradient == NULL)
        {
            printf("Erreur d'allocation memoire !!\n");
            exit(1);
        }

        norme = normeEuclidienne(gradient , 2);

        (*nbIterations)++;
    }

    free(gradient);
    free(direction);

}
