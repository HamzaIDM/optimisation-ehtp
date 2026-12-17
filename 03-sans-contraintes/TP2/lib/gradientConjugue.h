#ifndef GRADIENTCONJUGUE_H
#define GRADIENTCONJUGUE_H

void direction(float* grad , float* d , float beta , int N);

float scalaerRho(float** A , float* grad , float* d , int N);

float fonctionQuadratique(float** A , float* b , float* x , int N);

int gradientConjugue(float** A , float* b , float* x , int N , float epsilon , int maxIter);

#endif
