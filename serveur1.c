/* =================================================================== */
// Progrmame Serveur qui calcule le résultat d'un coup joué à partir
// des coordonnées reçues de la part d'un client "joueur".
// Version ITERATIVE : 1 seul client/joueur à la fois
/* =================================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include "tresor.h"

#define PORT 5555
#define MAX 100
#define N 10

/* =================================================================== */
/* FONCTION PRINCIPALE : SERVEUR ITERATIF                              */
/* =================================================================== */
int main() {
    char buffer[MAX];
    int x, y, points;
    int xt = 4, yt = 5; //coordonnées du trésor

    //création de la socket d'écoute
    int socket_entrante = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_entrante ==-1) {
        perror("socket error");
        exit(EXIT_FAILURE);
    }

    //initialisation des caracteristiques du serveur
    struct sockaddr_in serveur_addr;
    memset(&serveur_addr, 0, sizeof(serveur_addr));
    serveur_addr.sin_family = AF_INET;
    serveur_addr.sin_addr.s_addr = htonl(INADDR_ANY); //on accepte des connexions depuis n'importe quelle IP
    serveur_addr.sin_port = htons(PORT);//5555

    //associe la socket à l'adresse IP et au port
    int association = bind(socket_entrante, (struct sockaddr *)&serveur_addr, sizeof(serveur_addr));
    if (association <0) {
        perror("bind error");
        close(socket_entrante);
        exit(EXIT_FAILURE);
    }
    //mise du serveur à l'état d'écoute
    if (listen(socket_entrante, 5)==-1) {
        perror("listen error");
        close(socket_entrante);
        exit(EXIT_FAILURE);
    }

    printf("Serveur TCP lancé sur le port %d (itératif).\n", PORT);

    struct sockaddr_in client_addr;
    socklen_t client_addrlen = sizeof(client_addr);
    int client_socket; //socket pour communiquer avec un client
    while (1) {//boucle infinie, il attend qu'un client se connecte
        client_socket = accept(socket_entrante, (struct sockaddr *)&client_addr, &client_addrlen);
        if (client_socket ==-1) {
            perror("accept error");
            continue;
        }
        printf("Client connecté\n");

        do {
            int coordonnées =recv(client_socket, buffer, MAX, 0); //recoit les coordonnées x et y du client
            if ( coordonnées==-1) {
                perror("recv error");
                break;
            }
            //extraire les coordonnées x et y du buffer
            if (sscanf(buffer, "%d %d", &x, &y) != 2) {
                fprintf(stderr, "Coordonnées invalides reçues.\n");
                break;
            }
            
            points = recherche_tresor(N, xt, yt, x, y); //calcule des points
            printf("Coordonnées reçues : %d %d → %d points\n", x, y, points);
            sprintf(buffer, "%d", points);

            //le score est envoyé au client
            if (send(client_socket, buffer, strlen(buffer) + 1, 0) < 0) {
                perror("send error");
                break;
            }
        } while (points != 0); //tant que le joueur n'a pas trouvé le trésor

        printf("Partie terminée avec ce client.\n");
        close(client_socket);
    }

    close(socket_entrante);
    return 0;
} // end main
