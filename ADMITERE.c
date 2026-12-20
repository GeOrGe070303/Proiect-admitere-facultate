#include <stdio.h>
#include <stdlib.h>
#include "ADMITERE.h"
FILE* deschide(const char *nume, const char *mod){
    FILE *pf = fopen(nume, mod);
    if(pf == NULL){
        perror(nume);
        exit(2);
    }
    return pf;
}
CANDIDAT* alocare(int n){
    CANDIDAT *S = (CANDIDAT*)malloc(n * sizeof(CANDIDAT));
    if(S == NULL){
        exit(1);
    }
    for(int i = 0; i < n; i++){
        S[i].NumeElev = (char*)malloc(50 * sizeof(char));
        if(S[i].NumeElev == NULL){
            exit(1);
        }
    }
    return S;
}
CANDIDAT *citire(int *n, int *locuri){
    FILE *pf = deschide("INSCRISI.txt", "r");
    fscanf(pf, " CANDIDATI INSCRISI IN ANUL CURENT: %d\n", n);
    fscanf(pf, " LOCURI DISPONIBILE PENTRU ANUL CURENT: %d\n", locuri);
    CANDIDAT *S = alocare(*n);
    for(int i = 0; i < *n; i++){
        fscanf(pf, "%s\n%lf MEDIE BAC\n%lf NOTA TEST MATEMATICA\n", S[i].NumeElev, &S[i].mediebac, &S[i].notamate);
    }
    fclose(pf);
    return S;
}
double MEDIA(CANDIDAT *a){
    return (a->mediebac + 2 * a->notamate) / 3.0;
}
int CANDIDAT_Admis(CANDIDAT *a){
    double medie = MEDIA(a);
    if(medie >= 6.0){
        return 1;
    }
    return 0;
}
void schimbare(CANDIDAT *a, CANDIDAT *b){
    CANDIDAT aux;
    aux = *a;
    *a = *b;
    *b = aux;
}
void sortare(CANDIDAT *C, int m){
    for(int i = 0; i < m - 1; i++){
        for(int j = i + 1; j < m; j++){
            if(MEDIA(&C[i]) < MEDIA(&C[j])){
                schimbare(&C[i], &C[j]);
            }
        }
    }
}
void lista_admisi_respinsi(CANDIDAT *S, int n, int locuri){
    sortare(S, n);
    int copie = locuri;
    for(int i = 0; i < n; i++){
        if(CANDIDAT_Admis(&S[i]) && copie != 0){
            S[i].admis = 1;
            copie--;
        }
        else{
            S[i].admis = 0;
        }
    }
}

void afisare(CANDIDAT *S, int n, int locuri){
    lista_admisi_respinsi(S, n, locuri);
    FILE *pf_admisi = deschide("admisi.txt", "w");
    FILE *pf_respinsi = deschide("respinsi.txt", "w");
    FILE *pf_lista = deschide("lista.txt", "w");
    fprintf(pf_admisi, "LISTA CANDIDATILOR ADMISI:\n");
    fprintf(pf_respinsi, "LISTA CANDIDATILOR RESPINSI:\n");
    fprintf(pf_lista, "LISTA CANDIDATILOR SI STATUTUL LOR:\n");
    for(int i = 0; i < n; i++){
        double m = MEDIA(&S[i]);
        if(S[i].admis == 1){
            fprintf(pf_admisi, "Candidat %d: %s %lf MEDIA BAC %lf NOTA TEST MATEMATICA %lf MEDIA ADMITERE\n",
            i + 1, S[i].NumeElev, S[i].mediebac, S[i].notamate, m);
            fprintf(pf_lista, "Candidat %d: %s %lf MEDIA BAC %lf NOTA TEST MATEMATICA %lf MEDIA ADMITERE ADMIS\n",
            i + 1, S[i].NumeElev, S[i].mediebac, S[i].notamate, m);
        }
        else{
            fprintf(pf_respinsi, "Candidat %d: %s %lf MEDIA BAC %lf NOTA TEST MATEMATICA %lf MEDIA ADMITERE\n",
            i + 1, S[i].NumeElev, S[i].mediebac, S[i].notamate, m);
            fprintf(pf_lista, "Candidat %d: %s %lf MEDIA BAC %lf NOTA TEST MATEMATICA %lf MEDIA ADMITERE RESPINS\n",
            i + 1, S[i].NumeElev, S[i].mediebac, S[i].notamate, m);
        }
    }
    fclose(pf_admisi);
    fclose(pf_respinsi);
    fclose(pf_lista);
}
void eliberare(CANDIDAT *S, int n){
    for(int i = 0; i < n; i++){
        free(S[i].NumeElev);
    }
    free(S);
}
