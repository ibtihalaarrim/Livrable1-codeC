#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>

/* Structure représentant un drone */
typedef struct Drone
{
    int id;
    float x;
    float y;
    float z;
} Drone;

/* Structure stockant la paire minimale */
typedef struct
{
    Drone *d1;
    Drone *d2;
    double distance;
} PaireMin;


/* Calcul de la distance euclidienne */
double calculDistance(Drone *a, Drone *b)
{
    double dx = a->x - b->x;
    double dy = a->y - b->y;
    double dz = a->z - b->z;

    return sqrt(dx * dx + dy * dy + dz * dz);
}


/* Fusion de deux parties triées */
void fusion(Drone *debut, Drone *milieu, Drone *fin)
{
    int taille = fin - debut;

    Drone *temp = (Drone *)malloc(sizeof(Drone) * taille);

    if (temp == NULL)
    {
        printf("Erreur d'allocation mémoire.\n");
        exit(EXIT_FAILURE);
    }

    Drone *gauche = debut;
    Drone *droite = milieu;
    Drone *ecriture = temp;

    while (gauche < milieu && droite < fin)
    {
        if (gauche->x <= droite->x)
        {
            *ecriture = *gauche;
            gauche++;
        }
        else
        {
            *ecriture = *droite;
            droite++;
        }

        ecriture++;
    }

    while (gauche < milieu)
    {
        *ecriture = *gauche;
        gauche++;
        ecriture++;
    }

    while (droite < fin)
    {
        *ecriture = *droite;
        droite++;
        ecriture++;
    }

    Drone *lecture = temp;
    Drone *destination = debut;

    while (destination < fin)
    {
        *destination = *lecture;
        destination++;
        lecture++;
    }

    free(temp);
}


/* Tri fusion par pointeurs */
void triFusion(Drone *debut, Drone *fin)
{
    if (fin - debut <= 1)
        return;

    Drone *milieu = debut + (fin - debut) / 2;

    triFusion(debut, milieu);
    triFusion(milieu, fin);

    fusion(debut, milieu, fin);
}


/* Recherche des deux drones les plus proches */
PaireMin trouverPlusProches(Drone *essaim, int n)
{
    PaireMin resultat;
    resultat.d1 = NULL;
    resultat.d2 = NULL;
    resultat.distance = DBL_MAX;

    Drone *p = essaim;
    Drone *fin1 = essaim + n;

    while (p < fin1)
    {
        Drone *q = p + 1;

        /* On compare seulement avec quelques voisins proches */
        int compteur = 0;

        while (q < fin1 && compteur < 10)
        {
            double d = calculDistance(p, q);

            if (d < resultat.distance)
            {
                resultat.distance = d;
                resultat.d1 = p;
                resultat.d2 = q;
            }

            q++;
            compteur++;
        }

        p++;
    }

    return resultat;
}


/* Programme principal */
int main()
{
    int n = 6;

    /* Allocation dynamique */
    Drone *essaim = (Drone *)malloc(sizeof(Drone) * n);

    if (essaim == NULL)
    {
        printf("Allocation impossible.\n");
        return 1;
    }

    /* Remplissage par pointeurs */
    Drone *p = essaim;

    p->id = 1; p->x = 12;  p->y = 4;  p->z = 1; p++;
    p->id = 2; p->x = 2;   p->y = 1;  p->z = 5; p++;
    p->id = 3; p->x = 18;  p->y = 7;  p->z = 2; p++;
    p->id = 4; p->x = 3;   p->y = 2;  p->z = 5; p++;
    p->id = 5; p->x = 25;  p->y = 6;  p->z = 9; p++;
    p->id = 6; p->x = 3.2; p->y = 2.1; p->z = 5;

    /* Tri spatial selon x */
    triFusion(essaim, essaim + n);

    /* Recherche optimisée */
    PaireMin resultat = trouverPlusProches(essaim, n);

    printf("Les deux drones les plus proches sont : %d et %d\n",
           resultat.d1->id,
           resultat.d2->id);

    printf("Distance minimale : %lf\n", resultat.distance);

    free(essaim);

    return 0;
}