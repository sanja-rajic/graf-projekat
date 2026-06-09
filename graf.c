#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "graf.h"

void dodaj_granu(graf *g, int v, int u, int t)
{
    cvor *novi = malloc(sizeof(cvor));
    novi->indeks = u;
    novi->tezina = t;
    novi->sledeci = g->sus[v];
    g->sus[v] = novi;

    novi = malloc(sizeof(cvor));
    novi->indeks = v;
    novi->tezina = t;
    novi->sledeci = g->sus[u];
    g->sus[u] = novi;
}

void generisi_grane(graf *g, float gustina)
{
    int max = g->n*(g->n-1)/2;
    int cilj = max*gustina;

    char *postoji = calloc(g->n*g->n, sizeof(char));
    int brojac = 0;
    while(brojac<cilj)
    {
        int v = rand()%g->n;
        int u = rand()%g->n;
        if(v==u)
        {
            continue;
        }
        int a = (v<u)?v:u;
        int b = (v<u)?u:v;
        int k = a*g->n+b;
        if(postoji[k]==1)
        {
            continue;
        }
        postoji[k] = 1;
        int d = abs(g->zona[v]-g->zona[u]);
        int t;
        if(d == 0)
        {
            t = 30+rand()%40;
        }
        else if(d == 1)
        {
            t = 80+rand()%60;
        }
        else if(d==2)
        {
            t = 150+rand()%100;
        }
        else if(d==3)
        {
            t = 300+rand()%120;
        }
        else
        {
            t = 450+rand()%150;
        }
        dodaj_granu(g, v, u, t);
        brojac++;
    }
    free(postoji);
}

graf *kreiraj_graf(char dat[], int x, float gustina)
{
    FILE *f = fopen(dat, "r");
    if(f==NULL)
    {
        printf("ne moze se otvoriti datoteka %s\n", dat);
        return NULL;
    }
    graf *g = malloc(sizeof(graf));
    g->n = x;
    g->sus = malloc(g->n*sizeof(cvor *));
    g->imena = malloc(g->n*sizeof(char *));
    g->zona = malloc(g->n*sizeof(int));
    for(int i=0; i<g->n; i++)
    {
        g->sus[i] = NULL;
        g->imena[i] = NULL;
        g->zona[i] = -1;
    }

    char linija[30];
    int i = 0;
    while(fgets(linija, 30, f)!=NULL)
    {
        int poz = strcspn(linija, "\n");
        linija[poz] = '\0';
        g->imena[i] = malloc(strlen(linija)+1);
        strcpy(g->imena[i], linija);
        i++;
    }
    fclose(f);

    for(int j=0; j<i; j++)
    {
        if(j<i*0.2)
        {
            g->zona[j] = 0;
        }
        else if(j<i*0.4)
        {
            g->zona[j] = 1;
        }
        else if(j<i*0.6)
        {
            g->zona[j] = 2;
        }
        else if(j<i*0.8)
        {
            g->zona[j] = 3;
        }
        else
        {
            g->zona[j] = 4;
        }
    }
    for(int j=i; j<x; j++)
    {
        if(j<x*0.2)
        {
            g->zona[j] = 0;
        }
        else if(j<x*0.4)
        {
            g->zona[j] = 1;
        }
        else if(j<x*0.6)
        {
            g->zona[j] = 2;
        }
        else if(j<x*0.8)
        {
            g->zona[j] = 3;
        }
        else
        {
            g->zona[j] = 4;
        }
    }
    generisi_grane(g, gustina);

    return g;
}

void ispis_grafa(graf *g)
{
    for(int i=0; i<100; i++)
    {
        if(g->imena[i]!=NULL)
        {
            printf("cvor %d %s:\n", i, g->imena[i]);
        }
        cvor *p = g->sus[i];
        while(p!=NULL)
        {
            if(g->imena[p->indeks]!=NULL)
            {
                printf(" ->%d %s (%d km)\n", p->indeks, g->imena[p->indeks], p->tezina);
            }
            p = p->sledeci;
        }
        printf("\n");
    }
}

int pozicija(graf *g, char *ime)
{
    for(int i=0; i<g->n; i++)
    {
        if(g->imena[i]!=NULL && strcmp(g->imena[i], ime)==0)
        {
            return i;
        }
    }
    return -1;
}

int najmanja_udaljenost(int oznaceni[], int udaljenost[], int br)
{
    int c = -1;
    int najmanja = MAX;
    for(int i=0; i<br; i++)
    {
        if(oznaceni[i]==0 && udaljenost[i]<najmanja)
        {
            c = i;
            najmanja = udaljenost[i];
        }
    }
    return c;
}

void ispis_puta(graf *g, int v, int put[])
{
    int niz[g->n];
    int k = 0;
    int t = v;
    while(t!=-1)
    {
        niz[k] = t;
        k++;
        t = put[t];
    }
    for(int i=k-1; i>=0; i--)
    {
        if(g->imena[niz[i]]!=NULL)
        {
            printf("%s", g->imena[niz[i]]);
            if(i>0)
            {
                printf(" -> ");
            }
        }
        else
        {
            printf("%d", niz[i]);
            if(i>0)
            {
                printf(" -> ");
            }
        }
    }
    printf("\n");
}

void dijkstra(graf *g, char *gr1, char *gr2, int udaljenost[], int put[])
{
    int v = pozicija(g, gr1);
    int u = pozicija(g, gr2);
    int oznaceni[g->n];
    for(int i=0; i<g->n; i++)
    {
        oznaceni[i] = 0;
        udaljenost[i] = MAX;
        put[i] = -1;
    }
    udaljenost[v] = 0;
    for(int i=0; i<g->n; i++)
    {
        int c = najmanja_udaljenost(oznaceni, udaljenost, g->n);
        if(c==-1)
        {
            break;
        }
        if(c==u)
        {
            break;
        }
        oznaceni[c] = 1;
        cvor *p = g->sus[c];
        while(p!=NULL)
        {
            if(oznaceni[p->indeks]==0 && udaljenost[p->indeks]>udaljenost[c]+p->tezina)
            {
                udaljenost[p->indeks] = udaljenost[c]+p->tezina;
                put[p->indeks] = c;
            }
            p = p->sledeci;
        }
    }
}

void najkraci_put(graf *g, char *gr1, char *gr2)
{
    int udaljenost[g->n];
    int put[g->n];
    dijkstra(g, gr1, gr2, udaljenost, put);
    int u = pozicija(g, gr2);
    if(udaljenost[u]==MAX || u==-1)
    {
        printf("Ne postoji put od %s do %s.\n", gr1, gr2);
        return;
    }
    printf("Najkraci put od %s do %s:\n", gr1, gr2);
    ispis_puta(g, u, put);
    printf("Udaljenost: %d km\n", udaljenost[u]);
}

void najkraci_put2(graf *g, char *gr1, char *gr2, char **gradovi, int br)
{
    char *tren = gr1;
    int ukupno = 0;
    int udaljenost[g->n];
    int put[g->n];
    int put_rez[g->n];
    int pocetak = pozicija(g, gr1);
    put_rez[0] = pocetak;
    int k = 1;
    for(int i=0; i<=br; i++)
    {
        char *kraj;
        if(i<br)
        {
            kraj = gradovi[i];
        }
        else
        {
            kraj = gr2;
        }
        dijkstra(g, tren, kraj, udaljenost, put);
        int ind = pozicija(g, kraj);
        if(ind==-1 || udaljenost[ind]==MAX)
        {
            printf("Ne postoji put od %s do %s.\n", tren, kraj);
            return;
        }
        int niz[g->n];
        int t = ind;
        int m = 0;
        while(t!=-1)
        {
            niz[m] = t;
            m++;
            t = put[t];
        }
        for(int j=m-2; j>=0; j--)
        {
            if(niz[j]>=0)
            {
                put_rez[k] = niz[j];
                k++;
            }
        }
        ukupno += udaljenost[ind];
        tren = kraj;
    }
    printf("Put %s - %s:\n", gr1, gr2);
    for(int i=0; i<k; i++)
    {
        if(g->imena[put_rez[i]]!=NULL)
        {
            printf("%s", g->imena[put_rez[i]]);
        }
        else
        {
            printf("%d", put_rez[i]);
        }
        if(i<k-1)
        {
            printf(" -> ");
        }
    }
    printf("\nUkupna udaljenost: %d km.\n", ukupno);
}
