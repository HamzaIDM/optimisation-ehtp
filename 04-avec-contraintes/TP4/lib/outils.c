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

double f(double x1 , double x2)
{
    return pow(x1, 2) + 2 * pow(x2, 2);
}

double g(double x1 , double x2)
{
    return x1 + x2 - 2;
}

double q(double x1 , double x2 , double eps)
{

    return f(x1 , x2) + (1 / eps) * pow(g(x1 , x2) , 2);
}


// 2

double* gradientf(double x1 , double x2)
{

    double* grad = allouerVecteur(2);

    if(grad == NULL)
    {
        printf("Erreur d'allocation memoire!\n");
        exit(1);
    }

    grad[0] = 2 * x1;
    grad[1] = 4 * x2;

    return grad;
}

double* gradientg(double x1 , double x2)
{
    double* grad = allouerVecteur(2);

    if(grad == NULL)
    {
        printf("Erreur d'allocation memoire!\n");
        exit(1);
    }

    grad[0] = 1;
    grad[1] = 1;

    return grad;
}

double* gradientQ(double x1 , double x2 , double eps)
{
    double* grad = allouerVecteur(2);
    double* gradF = gradientf(x1 , x2);
    double* gradG = gradientg(x1 , x2);

    if(grad == NULL)
    {
        printf("Erreur d'allocation memoire!\n");
        exit(1);
    }

    multiplierParScalaire(gradG , g(x1 , x2) , gradG , 2);
    multiplierParScalaire(gradG , 2 / eps , gradG , 2);
    sommeVecteurs(gradF , gradG , grad , 2);

    free(gradF);
    free(gradG);

    return grad;
}


// 3

int gradientPasFixe(double* x , double eps , double rho , double epsilon , int maxIter)
{
    double normeGradient = 0.0;
    double* grad = gradientQ(x[0] , x[1] , eps);
    int i , iterations = 0;

    normeGradient = normeEuclidienne(grad , 2);

    while(normeGradient >= epsilon && iterations < maxIter)
    {
        for(i = 0 ; i < 2 ; i++)
            x[i] -= rho * grad[i];


        free(grad);

        grad = gradientQ(x[0] , x[1] , eps);
        normeGradient = normeEuclidienne(grad , 2);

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

    for(i = 0 ; i < 5 ; i++)
    {
        rho = 0.05 * eps;

        iterations = gradientPasFixe(x , eps , rho , 1e-6 , 1000000);

        printf("eps = %g\nx = ( %.5f  %.5f )\nq(x) = %e\ng(x) = %e\nf(x) = %e\niterations = %d\n\n", eps , x[0] , x[1] , q(x[0] , x[1] , eps) , g(x[0] , x[1]), f(x[0] , x[1]) , iterations);

        eps = 0.1 * eps;
    }
}
