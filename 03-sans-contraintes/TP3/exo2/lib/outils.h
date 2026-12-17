#ifndef OUTILS_H
#define OUTILS_H

float* allouerVecteur(int taille);

float** allouerMatrice(int nbLignes , int nbColonnes);

void libererMatrice(float** matrice , int nbLignes);

float normeEuclidienne(float* vecteur , int taille);

void produitMatriceVecteur(float** matrice , float* vecteur , float* resultat , int nbLignes , int nbColonnes);

float produitScalaire(float* v1 , float* v2 , int taille);

void produitExterieur(float* v1 , float* v2 , float** resultat , int taille);

void multiplierParScalaire(float* vecteur , float scalaire , float* resultat , int taille);

void differenceVecteurs(float* v1 , float* v2 , float* resultat , int taille);

void sommeVecteurs(float* v1 , float* v2 , float* resultat , int taille);

float f(float* x);

float* gradientF(float* x);

float recherchePasArmijo(float* x , float* direction , float c , float beta);

int methodeDFP(float* x , float epsilon , int nbIterationsMax);

#endif
