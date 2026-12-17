#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "outils.h"

double* allouerVecteur(int taille)
{
    return (double*)malloc(taille * sizeof(double));
}

double** allouerMatrice(int nbLignes , int nbColonnes)
{
    double** matrice;
    int i;

    matrice = (double**)malloc(nbLignes * sizeof(double*));

    if (matrice == NULL)
        return NULL;

    for(i = 0 ; i < nbLignes ; i++)
    {
        matrice[i] = (double*)malloc(nbColonnes * sizeof(double));
    }
    return matrice;
}

void libererMatrice(double** matrice , int nbLignes)
{
    int i;
    if(matrice == NULL)
        return;

    for(i = 0 ; i < nbLignes ; i++)
        free(matrice[i]);

    free(matrice);
}

double normeEuclidienne(double* vecteur , int taille)
{
    double somme = 0.0;
    int i;

    for(i = 0; i < taille ; i++)
    {
        somme += pow(vecteur[i] , 2);
    }

    return sqrt(somme);
}


// v1^T * v2

double produitScalaire(double* v1 , double* v2 , int taille)
{
    double somme = 0.0;
    int i ;

    for(i = 0 ; i < taille ; i++)
    {
        somme += v1[i] * v2[i];
    }

    return somme;
}


void multiplierParScalaire(double* vecteur , double scalaire , double* resultat , int taille)
{
    int i ;

    for(i = 0 ; i < taille ; i++)
    {
        resultat[i] = scalaire * vecteur[i];
    }
}

void sommeVecteurs(double* v1 , double* v2 , double* resultat , int taille)
{
    int i ;

    for(i = 0 ; i < taille ; i++)
    {
        resultat[i] = v1[i] + v2[i];
    }
}


// 1


double max_(double a , double b)
{
    return (a > b) ? a : b;
}

double f(double x1 , double x2 , double x3)
{
    return pow(x1, 2) + 2 * pow(x2, 2) + pow(x3, 2) - 2 * x1 - 4 * x2 - 2 * x3;
}

double g(double x1 , double x2 , double x3)
{
    return x1 + x2 + x3 - 3;
}

double* h(double x1 , double x2 , double x3)
{
    double* inegH = allouerVecteur(2);

    if(inegH == NULL)
    {
        printf("Erreur d'allocation memoire!\n");
        exit(1);
    }

    inegH[0] = x1 - x2;
    inegH[1] = x2 - x3;

    return inegH;
}


double q(double x1 , double x2 , double x3 , double eps)
{
    double valeur;
    double* inegH = h(x1 , x2 , x3);

    valeur = f(x1 , x2 , x3) + (1 / eps) * ( pow(g(x1 , x2 , x3) , 2) + pow(max_(inegH[0] , 0) , 2) + pow(max_(inegH[1] , 0) , 2) );

    free(inegH);

    return valeur;
}


// 2

double* gradientf(double x1 , double x2 , double x3)
{

    double* grad = allouerVecteur(3);

    if(grad == NULL)
    {
        printf("Erreur d'allocation memoire!\n");
        exit(1);
    }

    grad[0] = 2 * x1 - 2;
    grad[1] = 4 * x2 - 4;
    grad[2] = 2 * x3 - 2;

    return grad;
}

double* gradientg(double x1 , double x2 , double x3)
{
    double* grad = allouerVecteur(3);

    if(grad == NULL)
    {
        printf("Erreur d'allocation memoire!\n");
        exit(1);
    }

    grad[0] = 1;
    grad[1] = 1;
    grad[2] = 1;

    return grad;
}


double** gradienth(double x1 , double x2 , double x3)
{
    double** gradH = allouerMatrice(2 , 3);

    if(gradH == NULL)
    {
        printf("Erreur d'allocation memoire!\n");
        exit(1);
    }

    gradH[0][0] = 1;
    gradH[0][1] = -1;
    gradH[0][2] = 0;

    gradH[1][0] = 0;
    gradH[1][1] = 1;
    gradH[1][2] = -1;

    return gradH;
}


double* gradientQ(double x1 , double x2 , double x3 , double eps)
{
    double* grad = allouerVecteur(3);
    double* terme = allouerVecteur(3);
    double* gradF = gradientf(x1 , x2 , x3);
    double* gradG = gradientg(x1 , x2 , x3);
    double* inegH = h(x1 , x2 , x3);
    double** gradH = gradienth(x1 , x2 , x3);
    int i;

    if(grad == NULL || terme == NULL)
    {
        printf("Erreur d'allocation memoire!\n");
        exit(1);
    }

    multiplierParScalaire(gradG , g(x1 , x2 , x3) , terme , 3);

    for(i = 0 ; i < 2 ; i++)
    {
        multiplierParScalaire(gradH[i] , max_(inegH[i] , 0) , gradH[i] , 3);
        sommeVecteurs(terme , gradH[i] , terme , 3);
    }

    multiplierParScalaire(terme , 2 / eps , terme , 3);
    sommeVecteurs(gradF , terme , grad , 3);

    free(terme);
    free(gradF);
    free(gradG);
    free(inegH);
    libererMatrice(gradH , 2);

    return grad;
}


// 3

int gradientPasFixe(double* x , double eps , double rho , double epsilon , int maxIter)
{
    double normeGradient = 0.0;
    double* grad = gradientQ(x[0] , x[1] , x[2] , eps);
    int i , iterations = 0;

    normeGradient = normeEuclidienne(grad , 3);

    while(normeGradient >= epsilon && iterations < maxIter)
    {
        for(i = 0 ; i < 3 ; i++)
            x[i] -= rho * grad[i];


        free(grad);

        grad = gradientQ(x[0] , x[1] , x[2] , eps);
        normeGradient = normeEuclidienne(grad , 3);

        iterations++;
    }

    free(grad);

    return iterations;
}

void boucleExterne(double* x)
{
    int i , iterations;
    double eps = 1;
    double rho;
    double* inegH = NULL;

    for(i = 0 ; i < 5 ; i++)
    {
        rho = 0.05 * eps;

        iterations = gradientPasFixe(x , eps , rho , 1e-6 , 1000000);

        inegH = h(x[0] , x[1] , x[2]);

        printf("eps = %g\nx = ( %.5f  %.5f  %.5f )\nq(x) = %e\ng(x) = %e\nh1(x) = %e\nh2(x) = %e\nf(x) = %e\niterations = %d\n\n", eps , x[0] , x[1] , x[2] , q(x[0] , x[1] , x[2] , eps) , g(x[0] , x[1] , x[2]) , inegH[0] , inegH[1] , f(x[0] , x[1] , x[2]) , iterations);

        free(inegH);

        eps = 0.1 * eps;
    }
}
