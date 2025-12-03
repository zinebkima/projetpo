#pragma once
#include "Client.h"
#include "MoyenLivraison.h"

class Commande
{
protected:
    int idCommande;                                
    MoyenLivraison* moyen;         
    string nom;                   
    double poids;                  
    double prix;   
    string typelivraison;
    static int countCommande;

public:
    
    Commande(MoyenLivraison* m, string name, double p, double po,string type);

    
    void choisirMoyen(MoyenLivraison** moyens,int nbMoyens) const;
    void afficherStatistiquesMoyen() const;

    void afficherInfos() const;


    virtual ~Commande();
};