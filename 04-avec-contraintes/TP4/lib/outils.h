#ifndef OUTILS_H
#define OUTILS_H

// Allocation memoire

double* allouerVecteur(int taille);

double** allouerMatrice(int nbLignes , int nbColonnes);

void libererMatrice(double** matrice , int nbLignes);

// Algebre lineaire

double normeEuclidienne(double* vecteur , int taille);

double produitScalaire(double* v1 , double* v2 , int taille);

void multiplierParScalaire(double* vecteur , double scalaire , double* resultat , int taille);

void sommeVecteurs(double* v1 , double* v2 , double* resultat , int taille);

// Fonctions f, g et q

double f(double x1 , double x2);

double g(double x1 , double x2);

double q(double x1 , double x2 , double eps);

// Gradients de f, g et q

double* gradientf(double x1 , double x2);

double* gradientg(double x1 , double x2);

double* gradientQ(double x1 , double x2 , double eps);

// Gradient a pas fixe : x contient le point de depart, puis le resultat

int gradientPasFixe(double* x , double eps , double rho , double epsilon , int maxIter);

// Boucle externe : resout pour eps = 1 , 0.1 , ... , 0.0001 en partant de (1 , 1)

void boucleExterne(double* x);

#endif
