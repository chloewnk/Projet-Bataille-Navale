#include <stdio.h>
#include <stdlib.h>
#include <time.h>


void ajoutNavireAleatoireDeux(char plateau[][10],char b,int t) 
{

    int sens; 
    int ligne;
    int colonne;
    int i;

    do { // faire une boucle tant que le placement n'est pas valide 
        sens = rand() % 2; // choix entre 0 (horizontal) et 1 (vertical)
        ligne = rand() % 10; // de 0 à 9
        colonne = rand() % 10; // de 0 à 9 -->A à J


        if ((sens == 0 && colonne + t > 10) || (sens == 1 && ligne + t > 10)) { // hors champs ou non
                // on fait rien (la boucle continu) : ligne optionel mais partique pour mieux comprendre
        } else { // si ce n'est pas hors champs: (donc bien placé)
            for (i = 0; i < t; i++) { // boucle qui parcours les cases ou le navires se positionnent
                if (sens == 0) { // horizontal
                    if (plateau[ligne][colonne + i] != ' ') { // chevauchement observé
                        break;
                    }
                } else { // idem pour vertical
                    if (plateau[ligne + i][colonne] != ' ') { 
                        break;
                    }
                }
            }
        }
    } while ((sens == 0 && colonne + t > 10) || (sens == 1 && ligne + t > 10) || (plateau[ligne][colonne + i] != ' ') || (plateau[ligne + i][colonne] != ' ')); 
    // la boucle continue tant que le placement est hors champ et chevauche un autre navire.


    // dès que le placement est valide : 
    for (int i = 0; i < t; i++) {
        if (sens == 0) { // horizontal
            plateau[ligne][colonne + i] = b; 
        } else { // vertical
            plateau[ligne + i][colonne] = b;
        }
    }
}




int verifDeux(char tab[][10]){
    char symboles [] = {'A','C', 'S', 'M', 'T'};
    int res;
    for (int ligne=0; ligne<10; ligne++){
        for (int colonne=0; colonne<10; colonne++){
            for (int lettre=0; lettre<10;lettre++){
                res = res+1;
            }
        }
    }
    if (res==17){
        return 1;
    } else {
        return 0;
    }

}





void afficheDeux(char plateau[][10]) {
    printf("_|");
    for (int colonne = 0; colonne < 10; colonne++) {
        printf("%d|", colonne);
    }
    printf("\n");

    for (int ligne = 0; ligne < 10; ligne++) {
        printf("%c|", 'A'+ligne);
        for (int colonne = 0; colonne < 10; colonne++) {
            printf("%c|", plateau[ligne][colonne]);
        }
        printf("\n");
    }
}



void afficheduoDeux(char plateau1[][10], char plateau2[][10]) {
    printf("    Plateau 1                     Plateau 2\n");
    printf("_|"); 
    for (int colonne = 0; colonne < 10; colonne++) { // Plateau 1 [0 à 9]
        printf("%d|", colonne);
    }
    printf("       _|"); 
    for (int colonne = 0; colonne < 10; colonne++) { // Plateau 2 [0 à 9]
        printf("%d|", colonne);
    }
    printf("\n");

    for (int ligne = 0; ligne < 10; ligne++) {
        printf("%c|", 'A'+ligne); // afficher lettre début de chaque ligne du plat1
        for (int colonne = 0; colonne < 10; colonne++) {  // parcours colonne
            if (plateau1[ligne][colonne] == 'X' || plateau1[ligne][colonne] == '.') { // d'après initplateau
                printf("%c|", plateau1[ligne][colonne]); 
            } else {
                printf(" |"); 
            }
        }

        printf("       ");

        printf("%c|", 'A'+ligne);
        for (int colonne = 0; colonne < 10; colonne++) {
            if (plateau2[ligne][colonne] == 'X' || plateau2[ligne][colonne] == '.') {
                printf("%c|", plateau2[ligne][colonne]); 
            } else {
                printf(" |"); 
            }
        }

        printf("\n");
    }
}





void initPlateauDeux(char plateau[][10]) {
    char choixplacement;

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            plateau[i][j] = ' ';
        }
    }

    char symboles[] = {'A', 'C', 'S', 'M', 'T'};
    int tailles[] = {5, 4, 3, 3, 2};

    printf("Souhaitez-vous placer vos navires à la (M)ain, ou (A)léatoirement ?\n");
    scanf("%c", &choixplacement);


    if (choixplacement== 'A'){
        for (int i=0;i<5;i++){
            ajoutNavireAleatoireDeux(plateau,symboles[i],tailles[i]);           
        }
//        afficheDeux(plateau); // [fonction à enlever] --> visualiser l'aléatoire
    }

    if (choixplacement == 'M') {
        printf("Vous devez placer vos navires.\n");
        printf("Pour chaque navire, indiquez horizontale (h) ou verticale (v), suivi de la case la plus au nord-ouest.\n");
        afficheDeux(plateau);



        for (int i = 0; i < 5; i++) {
            printf("\nPlacez votre %c (longueur %d):\n", symboles[i], tailles[i]);

            char sens;
            char lettre;
            int chiffre;
            int lettre1;

            while (1) { 
                printf ("Entrez vos coordonnées (ex: h,E4):\n");
                scanf("%c,%c%d", &sens, &lettre, &chiffre);

                lettre1 = lettre - 'A'; // A - A = 0 ; B - A = 1

                if ((sens == 'h' && chiffre + tailles[i] > 10) || (sens == 'v' && lettre1 + tailles[i] > 10) || lettre1 < 0 || lettre1 >= 10 || chiffre < 0 || chiffre >= 10) { // hors champs ou non ?
                    printf("Hors champs, veuillez reessayer.\n");
                } else {
                    int chevauchement = 0;
                    for (int t = 0; t < tailles[i]; t++) {
                        if ((sens == 'h' && plateau[lettre1][chiffre + t] != ' ') || (sens == 'v' && plateau[lettre1 + t][chiffre] != ' ')) {
                            chevauchement = 1; // il y a chevauchement
                            break;
                        }
                    }

                    if (chevauchement) {
                        printf("Votre bateau en chevauche un autre. Veuillez reessayer.\n");
                    } else {
                        for (int t = 0; t < tailles[i]; t++) {
                            if (sens == 'h') {
                                plateau[lettre1][chiffre + t] = symboles[i];
                            } else {
                                plateau[lettre1 + t][chiffre] = symboles[i];
                            }
                        }
                        afficheDeux(plateau);
                        break; // navire correctement placé, sortir de la boucle
                    }
                }
            }

        }
    }
}




int jouerJoueurDeux(char adv[][10]) {
    char ligne;
    int colonne;

    scanf(" %c%d", &ligne, &colonne);

    int ligne1 = ligne - 'A';

    if (ligne1 < 0 || ligne1 >= 10 || colonne < 0 || colonne > 10) {
        return -3;
    }

    char touche = adv[ligne1][colonne];
    switch (touche) {
        case '.' || 'X': // a deja joué sur cette case 
            return -2;
        case ' ':
            adv[ligne1][colonne] = '.';
            return -1;
        case 'A':
            adv[ligne1][colonne] = 'X';
            return 0;
        case 'C':
            adv[ligne1][colonne] = 'X';
            return 1;
        case 'S':
            adv[ligne1][colonne] = 'X';
            return 2;
        case 'M':
            adv[ligne1][colonne] = 'X';
            return 3;
        case 'T':
            adv[ligne1][colonne] = 'X';
            return 4;
        default: // default nécessaire sinon problemes de coordonneés invalides
            return -3;
    }
}



char* navireDeux(int i) {
    switch (i) {
        case 0:
            return "Porte-Avion";
        case 1:
            return "Croiseur";
        case 2:
            return "Sous-Marin";
        case 3:
            return "Mous-Sarin";
        case 4:
            return "Toprilleur";

    }
}