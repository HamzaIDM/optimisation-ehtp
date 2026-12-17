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

// max(a , b)

double max_(double a , double b);

// Fonction f , contrainte d'egalite g(x) = 0 , contraintes d'inegalite h(x) <= 0 (dimension 3)

double f(double x1 , double x2 , double x3);

double g(double x1 , double x2 , double x3);

double* h(double x1 , double x2 , double x3);

// Fonction penalisee : q(x) = f(x) + 1/eps * ( g(x)^2 + max(h1(x) , 0)^2 + max(h2(x) , 0)^2 )

double q(double x1 , double x2 , double x3 , double eps);

// Gradients de f , g , h et q

double* gradientf(double x1 , double x2 , double x3);

double* gradientg(double x1 , double x2 , double x3);

double** gradienth(double x1 , double x2 , double x3);

double* gradientQ(double x1 , double x2 , double x3 , double eps);

// Gradient a pas fixe : x (dimension 3) contient le point de depart, puis le resultat

int gradientPasFixe(double* x , double eps , double rho , double epsilon , int maxIter);

// Boucle externe : resout pour eps = 1 , 0.1 , ... , 0.0001 en partant de x

void boucleExterne(double* x);

#endif
