#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include "graf.h"

int main()
{
    srand(time(NULL));

    printf("kreiranje bih\n");
    graf *bih = kreiraj_graf("bih.txt", 800, 0.3);
    printf("kreiranje slo\n");
    graf *slovenija = kreiraj_graf("slovenija.txt", 523, 0.3);
    printf("kreiranje cg\n");
    graf *cg = kreiraj_graf("cg.txt", 123, 0.3);
    printf("kreiranje hr\n");
    graf *hrvatska = kreiraj_graf("hrvatska.txt", 2833, 0.6);
    printf("kreiranje sr\n");
    graf *srbija = kreiraj_graf("srbija.txt", 3823, 0.6);
    printf("kreiranje madj\n");
    graf *madjarska = kreiraj_graf("madjarska.txt", 4522, 0.6);
    printf("kreiranje njem\n");
    graf *njemacka = kreiraj_graf("njemacka.txt", 9423, 0.8);
    printf("kreiranje au\n");
    graf *austrija = kreiraj_graf("austrija.txt", 6522, 0.8);
    printf("kreiranje it\n\n");
    graf *italija = kreiraj_graf("italija.txt", 8321, 0.8);

    graf *g = NULL;
    int k;
    printf("Izaberite drzavu:\n");
    printf("1. Bosna i Hercegovina\n");
    printf("2. Slovenija\n");
    printf("3. Crna Gora\n");
    printf("4. Hrvatska\n");
    printf("5. Srbija\n");
    printf("6. Madjarska\n");
    printf("7. Njemacka\n");
    printf("8. Austrija\n");
    printf("9. Italija\n");

    scanf("%d", &k);

    switch(k)
    {
    case 1:
        g = bih;
        break;
    case 2:
        g = slovenija;
        break;
    case 3:
        g = cg;
        break;
    case 4:
        g = hrvatska;
        break;
    case 5:
        g = srbija;
        break;
    case 6:
        g = madjarska;
        break;
    case 7:
        g = njemacka;
        break;
    case 8:
        g = austrija;
        break;
    case 9:
        g = italija;
        break;
    }
    if(g==NULL)
    {
        printf("Pogresan unos.\n");
        return -1;
    }

    char pocetak[30];
    char kraj[30];
    printf("Najkraci put\n");
    printf("Unesite pocetnu i krajnju lokaciju: ");
    scanf("%s %s", pocetak, kraj);
    if(pozicija(g, pocetak)==-1 || pozicija(g, kraj)==-1)
    {
        printf("Neki od unesenih gradova ne postoji u izabranoj drzavi.\n");
        return -1;
    }

    LARGE_INTEGER frek;
    QueryPerformanceFrequency(&frek);

    LARGE_INTEGER poc1, kr1;
    QueryPerformanceCounter(&poc1);
    najkraci_put(g, pocetak, kraj);
    QueryPerformanceCounter(&kr1);
    double vrijeme1 = (double)(kr1.QuadPart-poc1.QuadPart)/frek.QuadPart;
    printf("Vrijeme izvrsavanja %f s.\n", vrijeme1);

    printf("\nNajkraci put od %s do %s sa obilaskom dodatnih gradova\n", pocetak, kraj);
    int br;
    printf("Koliko gradova zelite obici: ");
    scanf("%d", &br);

    char niz_gradova[20][30];
    char *gradovi[20];
    for(int i=0; i<br; i++)
    {
        printf("Grad %d: ", i+1);
        scanf("%s", niz_gradova[i]);
        if(pozicija(g, niz_gradova[i])==-1)
        {
            printf("Grad %s ne postoji u izabranoj drzavi.\n", niz_gradova[i]);
            return -1;
        }
        gradovi[i] = niz_gradova[i];
    }
    LARGE_INTEGER poc2, kr2;
    QueryPerformanceCounter(&poc2);
    najkraci_put2(g, pocetak, kraj, gradovi, br);
    QueryPerformanceCounter(&kr2);
    double vrijeme2 = (double)(kr2.QuadPart-poc2.QuadPart)/frek.QuadPart;
    printf("Vrijeme izvrsavanja %f s.\n", vrijeme2);

    return 0;
}
