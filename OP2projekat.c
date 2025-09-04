#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define INF 1000000000

typedef struct Cvor {
    int destinacija;
    int tezina;
    struct Cvor* sljedeci;
} Cvor;

typedef struct {
    Cvor* prvi;
} ListaSusjeda;

typedef struct {
    int brojCvorova;
    ListaSusjeda* susjedi;
} Graf;


Graf* kreirajGraf(int brojCvorova)
{
    Graf* g = (Graf*)malloc(sizeof(Graf));

    g->brojCvorova = brojCvorova;
    g->susjedi = (ListaSusjeda*)malloc(brojCvorova * sizeof(ListaSusjeda));

    for (int i = 0; i < brojCvorova; i++)
        g->susjedi[i].prvi = NULL;

    return g;
}

void dodajGranu(Graf* g, int izvor, int destinacija, int tezina)
{
    Cvor* novi = (Cvor*)malloc(sizeof(Cvor));

    novi->destinacija = destinacija;
    novi->tezina = tezina;
    novi->sljedeci = g->susjedi[izvor].prvi;
    g->susjedi[izvor].prvi = novi;
}

void generisiSlucajniGraf(Graf* g, float gustina) {
    int V = g->brojCvorova;
    int maxGrana = V * (V - 1);
    int brojGrana = (int)(gustina * maxGrana);

    for (int i = 0; i < brojGrana; i++) {
        int u = rand() % V;
        int v = rand() % V;
        if (u == v)
        {
            i--;
            continue;
        }

        int tezina = (rand() % 50) + 1;
        dodajGranu(g, u, v, tezina);
    }
}

void generisiSlucajniGraf2(Graf* g, float gustina)
{
    int V = g->brojCvorova;
    for (int u = 0; u < V; u++)
    {
        for (int v = 0; v < V; v++)
        {
            if (u == v)
                continue;
            double r = (double)rand() / RAND_MAX;
            if (r < gustina)
            {
                int tezina = (rand() % 50) + 1;
                dodajGranu(g, u, v, tezina);
            }
        }
    }
}

int* oznaciCvorove(Graf* g)
{
    int* oznake = (int*)malloc(g->brojCvorova * sizeof(int));

    for (int i = 0; i < g->brojCvorova; i++) {
        oznake[i] = -1;
    }

    int brojOznaka0 = g->brojCvorova * 0.3;
    int brojOznaka1 = g->brojCvorova * 0.4;

    int oznacenih = 0;

    while (oznacenih < brojOznaka0) {
        int i = rand() % g->brojCvorova;
        if (oznake[i] == -1) {
            oznake[i] = 0;
            oznacenih++;
        }
    }

    oznacenih = 0;

    while (oznacenih < brojOznaka1) {
        int i = rand() % g->brojCvorova;
        if (oznake[i] == -1) {
            oznake[i] = 1;
            oznacenih++;
        }
    }

    return oznake;
}




void oznaciNeoznaceneDijkstra(Graf* g, int* oznake, int k)
{
    int V = g->brojCvorova;
    int* dist = (int*)malloc(V * sizeof(int));
    int* posjecen = (int*)malloc(V * sizeof(int));

    for (int neoz = 0; neoz < V; neoz++)
    {
        if (oznake[neoz] != -1)
            continue;


        for (int i = 0; i < V; i++)
        {
            dist[i] = INF;
            posjecen[i] = 0;
        }
        dist[neoz] = 0;

        int pronadjeni = 0;


        int kMinDist[k];
        int kOznake[k];
        for (int i = 0; i < k; i++)
        {
            kMinDist[i] = INF;
            kOznake[i] = -1;
        }

        // dijkstra
        for (int count = 0; count < V; count++)
        {
            int u = -1;
            int minDist = INF;
            for (int v = 0; v < V; v++)
                if (!posjecen[v] && dist[v] < minDist)
                {
                    minDist = dist[v];
                    u = v;
                }

            if (u == -1)
                break;
            posjecen[u] = 1;

            if (oznake[u] != -1 && u != neoz)// ako je označen i nije sam neoznačeni
            {

                if (dist[u] < kMinDist[k-1])
                {
                    kMinDist[k-1] = dist[u];
                    kOznake[k-1] = oznake[u];


                    int j = k-1;
                    while (j > 0 && kMinDist[j] < kMinDist[j-1])
                    {
                        int tmp1 = kMinDist[j];
                        kMinDist[j] = kMinDist[j-1];
                        kMinDist[j-1] = tmp1;

                        int tmp2 = kOznake[j];
                        kOznake[j] = kOznake[j-1];
                        kOznake[j-1] = tmp2;

                        j--;
                    }
                }
                pronadjeni++;
                if (pronadjeni >= k)
                    break;
            }

            // relaksacija susjeda
            Cvor* temp = g->susjedi[u].prvi;
            while (temp)
            {
                int v = temp->destinacija;
                if (dist[u] + temp->tezina < dist[v])
                    dist[v] = dist[u] + temp->tezina;
                temp = temp->sljedeci;
            }
        }


        int brojac0 = 0, brojac1 = 0;
        for (int i = 0; i < k; i++)
        {
            if (kOznake[i] == 0)
                brojac0++;
            else if (kOznake[i] == 1)
                brojac1++;
        }

        if(brojac0 >= brojac1)
            oznake[neoz]=0;
        else
            oznake[neoz]=1;
    }

    free(dist);
    free(posjecen);
}

void krajnjiBrojCvorova(Graf* g,int* oznake)
{
    int V = g->brojCvorova;
    int brojac0 = 0;
    int brojac1 = 0;
        for (int i = 0; i < V; i++)
        {
            if (oznake[i] == 0)
                brojac0++;
            else if (oznake[i] == 1)
                brojac1++;
        }
    printf("Broj cvorova oznacenih sa 0: %d. Broj cvorova oznacenih sa 1: %d.\n",brojac0,brojac1);
}

void ispisiGraf(Graf* g)
{
    for (int i = 0; i < g->brojCvorova; i++) {
        printf("%d:", i);
        Cvor* temp = g->susjedi[i].prvi;
        while (temp) {
            printf(" -> %d(%d)", temp->destinacija, temp->tezina);
            temp = temp->sljedeci;
        }
        printf("\n");
    }
}


void oslobodiGraf(Graf* g)
{
    for (int i = 0; i < g->brojCvorova; i++) {
        Cvor* temp = g->susjedi[i].prvi;
        while (temp) {
            Cvor* zaBrisanje = temp;
            temp = temp->sljedeci;
            free(zaBrisanje);
        }
    }
    free(g->susjedi);
    free(g);
}

int main()
{
    srand(time(NULL));
    int brojeviCvorova[] = {1000, 5000, 10000};
    float gustine[] = {0.3, 0.5, 0.7};
    int k[]={5, 10, 15, 20, 30, 50, 100 ,200};



    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("\nGenerisanje grafa: %d cvorova, gustina %.1f\n", brojeviCvorova[i], gustine[j]);
            Graf* g = kreirajGraf(brojeviCvorova[i]);
            generisiSlucajniGraf2(g,gustine[j]);
            int* oznake = oznaciCvorove(g);

            printf("Graf generisan\n");

            for(int l=0; l<8; l++)
            {
                int* oznakeTemp = (int*)malloc(brojeviCvorova[i] * sizeof(int));
                for(int n=0; n<brojeviCvorova[i]; n++)
                    oznakeTemp[n] = oznake[n];

                clock_t start = clock();
                oznaciNeoznaceneDijkstra(g, oznakeTemp, k[l]);
                clock_t end = clock();

                float vrijeme = ((float)(end - start)) / CLOCKS_PER_SEC;
                printf("Vrijeme oznacavanja neoznacenih cvorova (k=%d): %f sekundi\n", k[l], vrijeme);

                krajnjiBrojCvorova(g,oznakeTemp);

                free(oznakeTemp);
            }


            oslobodiGraf(g);
            free(oznake);
        }
    }

    return 0;
}

