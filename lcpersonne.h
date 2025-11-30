#ifndef LCPERSONNE_H
#define LCPERSONNE_H

#include "lcrdv.h"
#include<string>

//class lcrdv;
class chainonpersonne;

class lcpersonne
{
    //friend chainonpersonne;
    friend lcrdv;
    friend MainWindow;
public:
    lcpersonne();
    //~lcpersonne();
    //lcpersonne(const lcpersonne & personne);
    void ajouterpersonne(const std::string nom,const std::string prenom,const std::string nbtel,const std::string email);
    void modifierpersonne(const std::string nom,const std::string prenom,const std::string nbtel,const std::string email);
    bool apparaitdansliste(const std::string nom,const std::string prenom);
    //bool aucunrdv(const std::string nom,const std::string prenom,lcrdv & rdv);
    void supprimerpersonne(const std::string nom,const std::string prenom);
    void recopie(const lcpersonne & l);
    int taille();
    bool touslibre(const lcrdv rdv,const std::string nomrdv,const std::string date,const int hdebut,const int hfin);
    std::string telpers(const std::string nom,const std::string prenom);
    std::string mailpers(const std::string nom,const std::string prenom);
private:
    chainonpersonne* d_t;
};

#endif // LCPERSONNE_H
