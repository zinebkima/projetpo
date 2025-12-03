#include "Commande.h"

int Commande::countCommande = 0;
Commande::Commande(MoyenLivraison* m, string name, double p, double po,string type):moyen(m), nom(name), prix(p), poids(po),typelivraison(type)
{
	idCommande = ++countCommande;
}


void Commande::afficherInfos() const
{
    cout << "******infos commandes*******" << endl;
    cout << "Commande ID: " << idCommande << endl;
    cout << " nom de produit : " << nom << endl;
    cout << "Poids : " << poids << " kg" << endl;
    cout << "Prix : " << prix << " MAD" << endl;


    if (moyen) {

        cout << "Moyen de livraison choisi :" << endl;
        moyen->afficherInfos();
    }
    else {
        cout << "Aucun moyen disponible pour cette commande !" << endl;
    }
}

Commande::~Commande()
{
}

void Commande::choisirMoyen(MoyenLivraison** moyens, int nbMoyens) const{
    MoyenLivraison* meilleur = nullptr;

    for (int i = 0; i < nbMoyens; i++) {
        if (moyens[i]->peutTransporter(poids)) {

            if (typelivraison == "standard") {

                if (!meilleur || moyens[i]->calculerTemps() < meilleur->calculerTemps()) {
                    meilleur = moyens[i];
                }
            }
            else if (typelivraison == "premium") {

                if (!meilleur || moyens[i]->calculerCout() < meilleur->calculerCout()) {
                    meilleur = moyens[i];
                }
            }
            else if (typelivraison == "urgent") {

                if (!meilleur || moyens[i]->calculerTemps() < meilleur->calculerTemps()) {
                    meilleur = moyens[i];
                }
            }

        }
    }

}

void Commande::afficherStatistiquesMoyen() const
{
    if (moyen) {
        moyen->afficherStatistiques();
    }
    else {
        cout << "Aucun moyen de livraison choisi pour cette commande !" << endl;
    }
}
       
