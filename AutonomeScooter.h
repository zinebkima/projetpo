#pragma once
#include "MoyenLivraison.h"
#include "ITracking.h"
#include "IRechargeable.h"
class AutonomeScooter :
    public MoyenLivraison, public ITracking, public IRechargeable
{
private:
         
    double autonomieBatterie;// en km par %

public:
    AutonomeScooter(double d , string dest , double vitesseMax, double capacite , double cout, Position* pos, double charge, double autonomie );

    
    double calculerCout() override;
    double calculerTemps() override;
    double calculerConsommation() override;
    double calculerEmissionCO2() override;
    bool estLivraisonRapide() override;
    void afficherStatistiques() override;
    void updatePosition(double lat, double lon) override;
    void afficherPosition() const override;

    void recharger(double quantite) override;
    void afficherCharge() override;

    void afficherInfos() override;

    ~AutonomeScooter();
};

