#ifndef GRAF_H
#define GRAF_H

#define MAX 100000

typedef struct cvor
{
    int indeks, tezina;
    struct cvor *sledeci;
}cvor;

typedef struct
{
    int n;
    cvor **sus;
    char **imena;
    int *zona;
}graf;

void dodaj_granu(graf *g, int v, int u, int t);

void generisi_grane(graf *g, float gustina);

graf *kreiraj_graf(char dat[], int x, float gustina);

void ispis_grafa(graf *g);

int pozicija(graf *g, char *ime);

int najmanja_udaljenost(int oznaceni[], int udaljenost[], int br);

void ispis_puta(graf *g, int v, int put[]);

void dijkstra(graf *g, char *gr1, char *gr2, int udaljenost[], int put[]);

void najkraci_put(graf *g, char *gr1, char *gr2);

void najkraci_put2(graf *g, char *gr1, char *gr2, char **gradovi, int br);

#endif // GRAF_H
