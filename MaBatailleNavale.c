#include "biblionavale.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// FONCTIONS POUR GESTION DE VICTOIRE

// Fonction pour vérifier si un navire est coulé
int CouleOuNon (char plateau[10][10], char Symbole){ 
    for (int ligne = 0; ligne <10; ++ligne){ // on 'examine' au travers des lignes et des colonnes si il y a un bateau
        for (int colonne=0; colonne<10; ++colonne){ 
            if (plateau[ligne][colonne]==Symbole){ // si un symbole recherché (celui rentré en argument) est trouvé alors le bateau n'est pas coulé
                return 0; // donc il retourne 0
            } 
        }
    }
    return 1; // si aucun symbole n'est trouvé alors le bateau est coulé et retourne 1
}

// Affichage lorsque les navires sont bien coulés
void AfficheCoule(int TourJoueur, char plateau[10][10]) { 
    char Symboles[] = {'A','C','S','M','T'}; // attribuer à la variable symboles les lettres correspondants aux navires
    if (TourJoueur >= 0 && TourJoueur <= 4) { // si le retour de TourJoueur (fct JouerJoueur) est bien entre 0 et 4 (pris dans l'argument de la fonction AfficheCoule)
        int VerifNavire = CouleOuNon(plateau, Symboles[TourJoueur]); // déclaration de la fonction si un navire est bien coulé.  Si TourJoueur=0 (Symboles[0])alors le symbole est A, si 1 c'est C etc
        if (VerifNavire == 1) { // si il est bien coulé alors : 
            printf("--> Tu as coulé le %s\n\n", navireDeux(TourJoueur)); // affiche le navire coulé, le %s renvoie à la chaine de carcatère associé au int de TourJoueur (fct JouerJoueur)
        }
    } 
}

// Est ce que tous les navires sont coulés ? Si oui, fin du jeu
int GameOver (char plateau[10][10]){ // déclaration dans la signature du plateau étudié
    char Symboles[]={'A','C','S','M','T'}; // déclaration des symboles 
    for (int ligne=0; ligne<10;++ligne){ // inspection des lignes et des colonnes
        for (int colonne=0; colonne<10;++colonne){
            for (int lettres=0; lettres<5; lettres++){ // parcours le tableau si une lettre est trouvée
                if (plateau[ligne][colonne]==Symboles[lettres]){ // si il trouve une lettre alors il retourne 0
                return 0; 
                }
            }
        }
    }
    return 1; // Si aucune lettre n'est trouvé alors c'est la fin du jeu
}

// FONCTION PRINCIPALE : 


int main (int argc, char *argv[]){

char plateau1 [10][10]; // grille joueur 1
char plateau2 [10][10]; // grille joueur 2
srand (time(NULL)); // initialisation de l'aléatoire

// JOUEUR 1 : Place ses navires de facon aléatoire ou manuelle
printf ("-------------JOUEUR 1:-------------\n");
initPlateauDeux (plateau1); // placement navire
// affiche (plateau1); // [fonction à enlever] affciher le tableau pour être sur que tout fonctionne

// idem pour le joueur 2
printf ("-------------JOUEUR 2:-------------\n");
initPlateauDeux (plateau2);
// affiche (plateau2);

// affichage des deux grilles pour annoncer le début de la partie 
afficheduoDeux (plateau1, plateau2);

while (1){ // boucle infini qui sera arrêté lorsque l'un des joueurs a gagné 
 
// début des entrées des coordonnées
printf ("C'est au tour du joueur 1: \n"); // Annonce tour joueur 1
int TourJoueur1 = jouerJoueurDeux(plateau2); // J1 entre coordonnées d'une case
while (TourJoueur1==-3 || TourJoueur1 ==-2){ // si les coordonnées sont invalides, faire rejouez le joueur  
    printf ("Coordonnées invalides. Rejouez:\n");
    TourJoueur1 = jouerJoueurDeux(plateau2);
}

afficheduoDeux (plateau1, plateau2); 


// Touché : 
if (TourJoueur1 >= 0) { // Si le joueur n'a pas touché une case d'eau
    do {    
        printf("Touché! Le joueur 1 peut rejouer!\n");  // Si c'est touché, J1 peut rejouer
        TourJoueur1 = jouerJoueurDeux(plateau2);  // il rejoue
        while (TourJoueur1==-3 || TourJoueur1 ==-2){ // si les coordonnées sont invalides, faire rejouez le joueur  
            printf ("Coordonnées invalides. Rejouez:\n");
            TourJoueur1 = jouerJoueurDeux(plateau2);
        }
        AfficheCoule (TourJoueur1, plateau2); // fonction pour afficher si le navire est coulé ou non
        afficheduoDeux(plateau1, plateau2);  // Affiche les plateaux après chaque essai
        int Fin = GameOver(plateau2);
        if (Fin==1){
            printf ("\n||  Le Joueur 1 a gagné la partie !  ||\n");
            return 0;
        }
    } while (TourJoueur1 >= 0);  // Le joueur rejoue tant qu'il touche
} 
else {
    printf("A l'eau! \n");  // C'est au tour du deuxième joueur
}


printf ("\nC'est au tour du joueur 2: \n");
int TourJoueur2 = jouerJoueurDeux(plateau1); // J2 entre coordonnées d'une case
while (TourJoueur2==-3 || TourJoueur2 ==-2){ // si les coordonnées sont invalides, faire rejouez le joueur  
    printf ("Coordonnées invalides. Rejouez:\n");
    TourJoueur2 = jouerJoueurDeux(plateau1);
}
afficheduoDeux (plateau1, plateau2); 

if (TourJoueur2 >= 0) { // Si le joueur n'a pas touché une case d'eau
    do {    
        printf("Touché! Le joueur 2 peut rejouer!\n");  // Si c'est touché, J2 peut rejouer
        TourJoueur2 = jouerJoueurDeux(plateau1);  // il rejoue
        while (TourJoueur2==-3 || TourJoueur2 ==-2){ // si les coordonnées sont invalides, faire rejouez le joueur  
            printf ("Coordonnées invalides. Rejouez:\n");
            TourJoueur2 = jouerJoueurDeux(plateau1);
        }
        AfficheCoule (TourJoueur2, plateau2);
        afficheduoDeux(plateau1, plateau2);  // Affiche les plateaux après chaque essai
        int Fin = GameOver(plateau1);
        if (Fin==1){
            printf ("\n||  Le Joueur 2 a gagné la partie !  ||\n");
            return 0;
        }

    } while (TourJoueur2 >= 0);  // Le joueur rejoue tant qu'il touche
} else {
    printf("A l'eau! \n");  // C'est au tour du premier joueur
}

} // boucle 

return 0;
}