#ifndef OUTILS_H
#define OUTILS_H

float* allouerVecteur(int len);

float** allouerMatrice(int len1, int len2);

void freeMatrix(float** A, int N);

void mat_vec(float** A, float* x, float* y, int N, int M);

void gradient(float** A, float* x, float* grad, float* b, int N, int M);

float euclidienneNorme(float* v , int len);

void MatriceVector(float** A ,float* result , float* v , int N ,int M);

void vectorVector(float* v1 , float* v2, float* result , int N);

#endif
