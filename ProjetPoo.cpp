#include <iostream>
#include <string>
using namespace std;

#include "Client.h"
#include "Commande.h"
#include "Drone.h"
#include "Robot.h"
#include "AutonomeScooter.h"
#include "AutonomeCar.h"
#include "SmartDeliverySystem.h"
#include "Notification.h"
#include "Position.h"

int main() {

    Position* pos = new Position(0, 0);
    MoyenLivraison* moyens[4]={ nullptr, nullptr, nullptr, nullptr };

    moyens[0] = new AutonomeCar(10, "Beijing", 60, 200, 2.5, new Position(39.9, 116.4), 100, 50);
    moyens[1] = new AutonomeScooter(5, "Shanghai", 40, 100, 1.5, new Position(31.2, 121.5), 100, 80);
    moyens[2] = new Drone(0.5, 2, "Tokyo", 80, 50, 5, new Position(35.6, 139.7), 100);
    moyens[3] = new Robot(30, 1, "Osaka", 20, 80, 3, new Position(34.7, 135.5), 100);

    int nbMoyens = 4;

    
    string nomClient;
    cout << "Nom du client : ";
    cin >> nomClient;
    Client* client = new Client(nomClient);

    Commande* commande = nullptr;

    
    double poidsCommande = 20;

    int choix;
    do {
        cout << "************MENU*****************" << endl;
        cout << "1 -Creer une commande" << endl;
        cout << "2 -Choisir automatiquement un moyen de livraison" << endl;
        cout << "3 -Afficher la commande" << endl;
        cout << "4 -Afficher les statistiques du moyen choisi" << endl;
        cout << "5 -Envoyer une notification" << endl;
        cout << "0 -Quitter" << endl;
        cout << "Votre choix : " <<endl;
        cin >> choix;

        cout << endl;

        switch (choix) {

        case 1: {
            string nomProduit, typeLivraison;
            double prix;

            cout << "Nom du produit : ";
            cin >> nomProduit;
            cout << "Prix (MAD) : ";
            cin >> prix;
            cout << "Type de livraison (standard/premium/urgent) : ";
            cin >> typeLivraison;

            commande = new Commande(nullptr, nomProduit, prix, poidsCommande, typeLivraison);
            client->associerCommande(commande);

            cout << "Commande creee avec poids fixe : " << poidsCommande << " kg." << endl;
            break;
        }

        case 2: {
            if (!commande) {
                cout << "Vous devez passer une commande d'abord" << endl;
                break;
            }
            commande->choisirMoyen(moyens, nbMoyens);
            cout << "Moyen de livraison selectionne automatiquement" << endl;
            break;
        }

        case 3: {
            if (!commande) {
                cout << " Aucune commande a afficher." << endl;
                break;
            }
            commande->afficherInfos();
            break;
        }

        case 4: {
            if (!commande) {
                cout << "Aucune commande creee.\n";
                break;
            }
            commande->afficherStatistiquesMoyen(); 
            break;
        }

        case 5: {
            if (!commande) {
                cout << "Creez une commande avant." << endl;
                break;
            }
            Notification notif("Email", client, commande);
            notif.envoyer();
            cout << "Notification envoyee." << endl;
            break;
        }

        case 0:
            cout << "Fermeture du programme" << endl;
            break;

        default:
            cout << "Choix invalide" << endl;
        }

    } while (choix != 0);

    // Nettoyage
    delete client;
    delete commande;
    for (int i = 0; i < nbMoyens; i++) delete moyens[i];
    delete pos;

    return 0;
}