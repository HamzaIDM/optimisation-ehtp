#ifndef OUTILS_H
#define OUTILS_H

float* allouerVecteur(int taille);

float** allouerMatrice(int nbLignes , int nbColonnes);

void libererMatrice(float** matrice , int nbLignes);

float normeEuclidienne(float* vecteur , int taille);

void produitMatriceVecteur(float** matrice , float* vecteur , float* resultat , int nbLignes , int nbColonnes);

float f(float* x);

float* gradientF(float* x);

float** hessienneF(float* x);

float** inverserHessienne(float** hessienne);

void methodeNewton(float* x , float epsilon , int nbIterationsMax , int* nbIterations);

#endif
