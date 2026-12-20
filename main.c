#include <stdio.h>
#include <stdlib.h>
#include "ADMITERE.h"
int main()
{
    int n, locuri;
    CANDIDAT *S = citire(&n, &locuri);
    afisare(S, n, locuri);
    eliberare(S, n);
    return 0;
}
