/* =================================================================== */
// Progrmame Client à destination d'un joueur qui doit deviner la case
// du trésor. Après chaque coup le résultat retourné par le serveur est
// affiché. Le coup consite en une abcsisse et une ordonnée (x, y).
/* =================================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define N 10
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define MAGENTA "\033[35m"

#define MAX 100//taille max du buffer 

/* ====================================================================== */
/*                  Affichage du jeu en mode texte brut                   */
/* ====================================================================== */
void afficher_jeu(int jeu[N][N], int res, int points, int coups) {

    printf("\n************ TROUVEZ LE TRESOR ! ************\n");
    printf("    ");
    for (int i=0; i<10; i++)
        printf("  %d ", i+1);
    printf("\n    -----------------------------------------\n");
    for (int i=0; i<10; i++){
        printf("%2d  ", i+1);
        for (int j=0; j<10; j++) {
            printf("|");
            switch (jeu[i][j]) {
                case -1:
                    printf(" 0 ");
                    break;
                case 0:
                    printf(GREEN " T " RESET);
                    break;
                case 1:
                    printf(YELLOW " %d " RESET, jeu[i][j]);
                    break;
                case 2:
                    printf(RED " %d " RESET, jeu[i][j]);
                    break;
                case 3:
                    printf(MAGENTA " %d " RESET, jeu[i][j]);
                    break;
            }
        }
        printf("|\n");
    }
    printf("    -----------------------------------------\n");
    printf("Pts dernier coup %d | Pts total %d | Nb coups %d\n", res, points, coups);
}


/* ====================================================================== */
/*                    Fonction principale                                 */
/* ====================================================================== */
int main(int argc, char **argv) {

    int jeu[N][N];
    int lig, col;
    int res = -1, points = 0, coups = 0;
    char buffer[MAX]; //chaine envoyée/recue sur le réseau

    /*------ Init args --------*/
    if(argc != 3){
        fprintf(stderr,"nombre d'argument incorrect, L'utilisateur doit envoyer duex arguments.\n");
        exit(1);
    }
    int port = atoi(argv[2]);

    /*--------Init jeu-------- */
    for (int i=0; i<N; i++)
        for (int j=0; j<N; j++)
            jeu[i][j] = -1;
        

    /* -----Creation socket TCP------ */
    int s_socket = socket(AF_INET, SOCK_STREAM,0);
    if(s_socket == -1){
        perror("Socket creation error");
        return EXIT_FAILURE;
    }

    /*-----Init caracteristiques serveur distant (struct sockaddr_in)-----*/
    struct sockaddr_in server_addr; //struct permettant de recupérer l'adresse IP+ numero de port du serveur
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;//IPv4
    server_addr.sin_port = htons(port);//converti en format réseau 
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY); //aucune interface
    
    //converti l'adresse IP en format binaire reseau
    if(inet_pton(AF_INET, argv[1] , &server_addr.sin_addr)==-1){
        perror("inet_pton error");
        return EXIT_FAILURE;
    }

    /*------Etablissement connexion TCP avec process serveur distant------*/
    //demande de connexion du processus client à un processus serveur
    int connexion = connect(s_socket, (struct sockaddr*)&server_addr, sizeof(server_addr));
    if (connexion==-1) {
        perror("connect error");
        close(s_socket);
        return EXIT_FAILURE;
    }
    printf("Connexion au serveur %s : %d réussie.\n", argv[1], port);
    
    /*------Tentatives du joueur : stoppe quand tresor trouvé -------*/
    do {
        afficher_jeu(jeu, res, points, coups);
        printf("\nEntrer le numéro de ligne : ");
        scanf("%d", &lig);
        printf("Entrer le numéro de colonne : ");
        scanf("%d", &col);

        /* Construction requête (serialisation en chaines de caractères) */
        sprintf(buffer, "%d %d", lig, col);
        
        /* Envoi de la requête au serveur (send) */
        if (send(s_socket, buffer, strlen(buffer) + 1, 0) ==-1) {
            perror("send error");
            break;
        }
        /* Réception du resultat du coup (recv) */
        if (recv(s_socket, buffer, MAX, 0)==-1) {
            perror("recv error");
            break;
        }
        /* Deserialisation du résultat en un entier */
        sscanf(buffer, "%d", &res);

        /* Mise à jour */
        if (lig>=1 && lig<=N && col>=1 && col<=N)
            jeu[lig-1][col-1] = res;
        points += res;
        coups++;

    } while (res);

    /*------Fermeture connexion TCP------ */
    
    close(s_socket);
    /* Terminaison du jeu : le joueur a trouvé le tresor */
    afficher_jeu(jeu, res, points, coups);
    printf("\nBRAVO : trésor trouvé en %d essai(s) avec %d point(s)"
            " au total !\n\n", coups, points);
    return 0;
}
