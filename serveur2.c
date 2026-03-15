/* =================================================================== */
// Progrmame Serveur qui calcule le résultat d'un coup joué à partir
// des coordonnées reçues de la part d'un client "joueur".
// Version CONCURRENTE : N clients/joueurs à la fois
/* =================================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <arpa/inet.h>
#include "tresor.h"

#define PORT 5555
#define MAX 100
#define N 10

/* =================================================================== */
/* FONCTION PRINCIPALE : SERVEUR CONCURRENT                            */
/* =================================================================== */

int main() {
    char buffer[MAX];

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

    printf("Serveur TCP lancé sur le port %d.\n", PORT);

    struct sockaddr_in client_addr;
    socklen_t client_addrlen = sizeof(client_addr);

    while (1) {
        int client_socket = accept(socket_entrante, (struct sockaddr *)&client_addr, &client_addrlen);
        if (client_socket == -1) {
            perror("accept error");
            continue;
        }

        pid_t pid = fork();
        if (pid == -1){
            perror("fork error");
            close(client_socket);
            exit(EXIT_FAILURE);
        }
        else if (pid == 0) {
            //processus fils

            close(socket_entrante); //il n'écoute pas
            int x, y, points;
            int xt = 4, yt = 5;//coordonnées du trésor

            printf("Client connecté (PID %d).\n", getpid());

            do {
                int recu = recv(client_socket, buffer, MAX, 0);
                if (recu == -1) {
                    perror("recv error");
                    break;
                }
                //extraire les coordonnées x et y du buffer
                if (sscanf(buffer, "%d %d", &x, &y) != 2) {
                    fprintf(stderr, "Coordonnées invalides reçues.\n");
                    break;
                }

                points = recherche_tresor(N, xt, yt, x, y);//calcule des points
                printf("PID %d : Coordonnées reçues : %d %d → %d points\n", getpid(), x, y, points);

                sprintf(buffer, "%d", points);
                if (send(client_socket, buffer, strlen(buffer) + 1, 0) < 0) {
                    perror("send error");
                    break;
                }
            } while (points != 0);//tant que le joueur n'a pas trouvé le trésor

            printf("PID %d : Partie terminée.\n", getpid());
            close(client_socket);
            exit(EXIT_SUCCESS); // fin du fils
        }
        else {
            //processus père

            close(client_socket); // il ne gère pas le client
            //Nettoyage éventuel des zombies à chaque boucle :
            waitpid(-1, NULL, WNOHANG); // non bloquant
           //waitpid(-1, NULL, 0) bloque le père jusqu'à ce qu'un fils se termine, donc il ne pourrait pas accepter d'autres clients tant qu'il attend la fin d'un fils
        }
    }

    close(socket_entrante);
    return 0;
}
