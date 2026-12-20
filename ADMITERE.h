#include <stdio.h>
#include <stdlib.h>
#ifndef ADMITERE_H_INCLUDED
#define ADMITERE_H_INCLUDED
typedef struct{
    char *NumeElev;
    double mediebac, notamate;
    int admis;
}CANDIDAT;
CANDIDAT* citire(int*, int*);
FILE* deschide(const char*, const char*);
void afisare(CANDIDAT*, int, int);
void eliberare(CANDIDAT*, int);
#endif // ADMITERE_H_INCLUDED
