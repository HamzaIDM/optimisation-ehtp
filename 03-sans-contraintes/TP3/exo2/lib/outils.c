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


// v1^T * v2

float produitScalaire(float* v1 , float* v2 , int taille)
{
    float somme = 0.0;
    int i ;

    for(i = 0 ; i < taille ; i++)
    {
        somme += v1[i] * v2[i];
    }

    return somme;
}

// v1 * v2^T (matrice taille x taille)

void produitExterieur(float* v1 , float* v2 , float** resultat , int taille)
{
    int i , j;

    for(i = 0 ; i < taille ; i++)
        for(j = 0 ; j < taille ; j++)
            resultat[i][j] = v1[i] * v2[j];

}

void multiplierParScalaire(float* vecteur , float scalaire , float* resultat , int taille)
{
    int i ;

    for(i = 0 ; i < taille ; i++)
    {
        resultat[i] = scalaire * vecteur[i];
    }
}

void differenceVecteurs(float* v1 , float* v2 , float* resultat , int taille)
{
    int i ;

    for(i = 0 ; i < taille ; i++)
    {
        resultat[i] = v1[i] - v2[i];
    }
}


void sommeVecteurs(float* v1 , float* v2 , float* resultat , int taille)
{
    int i ;

    for(i = 0 ; i < taille ; i++)
    {
        resultat[i] = v1[i] + v2[i];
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



float recherchePasArmijo(float* x , float* direction , float c , float beta)
{
    float lambda = 1;
    float f0 = f(x);
    float p = 0.0;
    float* gradient = NULL;
    float* lambdaDirection = NULL;  // lambda * d
    float* pointEssai = NULL;       // x + lambda * d

    int nbReductions = 0;

    gradient = gradientF(x);
    lambdaDirection = allouerVecteur(2);
    pointEssai = allouerVecteur(2);

    if(gradient == NULL || lambdaDirection == NULL || pointEssai == NULL)
    {
        printf("Erreur d'allocation memoire !!\n");
        exit(1);
    }

    // p = grad f(x)^T * d

    p = produitScalaire(gradient , direction , 2);

    multiplierParScalaire(direction , lambda , lambdaDirection , 2);
    sommeVecteurs(x , lambdaDirection , pointEssai , 2);

    while(f(pointEssai) > f0 + c * lambda * p && nbReductions < 60)
    {
        lambda = beta * lambda;

        multiplierParScalaire(direction , lambda , lambdaDirection , 2);
        sommeVecteurs(x , lambdaDirection , pointEssai , 2);

        nbReductions++;
    }

    free(gradient);
    free(lambdaDirection);
    free(pointEssai);

    return lambda;
}

int methodeDFP(float* x , float epsilon , int nbIterationsMax)
{

    int nbIterations = 0 , i , j;

    float** H = NULL;

    float* gradient = NULL;
    float* gradientPrecedent = NULL;
    float* direction = NULL;
    float* sigma = NULL;
    float* delta = NULL;
    float* xPrecedent = NULL;
    float* Hsigma = NULL;
    float** deltaDeltaT = NULL;
    float** HsigmaHsigmaT = NULL;

    float c = 1e-4;
    float beta = 0.5;
    float norme = 0.0 , lambda = 0.0;
    float deltaTsigma = 0.0 , sigmaTHsigma = 0.0;

    gradient = gradientF(x);
    direction = allouerVecteur(2);
    sigma = allouerVecteur(2);
    delta = allouerVecteur(2);
    xPrecedent = allouerVecteur(2);
    Hsigma = allouerVecteur(2);
    deltaDeltaT = allouerMatrice(2 , 2);
    HsigmaHsigmaT = allouerMatrice(2 , 2);

    H = allouerMatrice(2 , 2);

    if(deltaDeltaT == NULL || HsigmaHsigmaT == NULL || Hsigma == NULL || gradient == NULL || direction == NULL || sigma == NULL || delta == NULL || xPrecedent == NULL || H == NULL)
    {
        printf("Erreur d'allocation memoire !!\n");
        exit(1);
    }

    // Hessienne inverse initialisee a l'identite

    H[0][0] = H[1][1] = 1;
    H[0][1] = H[1][0] = 0;

    norme = normeEuclidienne(gradient , 2);

    while(norme >= epsilon && nbIterations < nbIterationsMax)
    {
        printf("Iteration %d : ", nbIterations);
        printf("\tx_k = ( %.5f  %.5f )", x[0] , x[1]);
        printf("\tf(x_k) = %e", f(x));
        printf("\t||grad f(x_k)|| = %e\n", norme);

        // d = - H * grad f(x)

        produitMatriceVecteur(H , gradient , direction , 2 , 2);

        for(i = 0 ; i < 2 ; i++)
        {
            direction[i] = -direction[i];
        }

        lambda = recherchePasArmijo(x , direction , c , beta);

        // x_{k+1} = x_k + lambda * d

        for(i = 0 ; i < 2 ; i++)
        {
            xPrecedent[i] = x[i];
            x[i] = x[i] + lambda * direction[i];
        }

        gradientPrecedent = gradient;
        gradient = gradientF(x);

        if(gradient == NULL)
        {
            printf("Erreur d'allocation memoire !!\n");
            exit(1);
        }

        // sigma = grad f(x_{k+1}) - grad f(x_k)   et   delta = x_{k+1} - x_k

        differenceVecteurs(gradient , gradientPrecedent , sigma , 2);
        differenceVecteurs(x , xPrecedent , delta , 2);

        free(gradientPrecedent);

        // deltaTsigma = delta^T sigma   et   sigmaTHsigma = sigma^T H sigma

        produitMatriceVecteur(H , sigma , Hsigma , 2 , 2);
        deltaTsigma = produitScalaire(delta , sigma , 2);
        sigmaTHsigma = produitScalaire(sigma , Hsigma , 2);

        norme = normeEuclidienne(gradient , 2);

        // si un denominateur est nul on ne met pas H a jour (convergence atteinte)

        if(deltaTsigma != 0 && sigmaTHsigma != 0)
        {
            // H_{k+1} = H_k + delta delta^T / (delta^T sigma) - H sigma sigma^T H / (sigma^T H sigma)

            produitExterieur(delta , delta , deltaDeltaT , 2);
            produitExterieur(Hsigma , Hsigma , HsigmaHsigmaT , 2);

            for(i = 0 ; i < 2 ; i++)
                for(j = 0 ; j < 2 ; j++)
                    H[i][j] = H[i][j] + deltaDeltaT[i][j] / deltaTsigma - HsigmaHsigmaT[i][j] / sigmaTHsigma;
        }

        nbIterations++;
    }

    free(gradient);
    free(direction);
    free(sigma);
    free(delta);
    free(xPrecedent);
    free(Hsigma);
    libererMatrice(H , 2);
    libererMatrice(deltaDeltaT , 2);
    libererMatrice(HsigmaHsigmaT , 2);

    return nbIterations;
}
