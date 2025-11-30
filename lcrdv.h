#ifndef LCRDV_H
#define LCRDV_H

#include<string>
class lcpersonne;
class chainonrdv;
class MainWindow;

class lcrdv
{
    friend lcpersonne;
    friend MainWindow;

public:
    lcrdv();
    //~lcrdv();
    bool aucunrdv(const std::string nom,const std::string prenom) const;
    bool librepour(const std::string nom, const std::string prenom, const std::string date,const int hdebut,const int hfin);//ajouter rdv en param verif si rdv diff chainon et si date et heure pareil, si oui verif participants
    void ajouterrdv(const std::string nom,const std::string date,const int hdebut,const int hfin,const lcpersonne & participants);
    void modifierrdv(const std::string nom,const std::string date,const int hdebut,const int hfin);
    void supprimerrdv(const std::string &nom);
    bool participeardv(const std::string nomrdv,const std::string nom,const std::string prenom);
    void ajouterparticipant(const std::string nomrdv, lcpersonne lcallpersonne,const std::string nom, const std::string prenom);
    //lcrdv rdvdate(const std::string date);
    //lcrdv rdvpersonne(const std::string nom,const std::string prenom);
    void afficherparticipants(const std::string nomrdv);
    bool apparait_deja(const std::string nomrdv);
    void supprimerparticipant(const std::string nomrdv,const std::string nom,const std::string prenom);
    void recherchedate(const std::string daterdv);
    bool librepour(const std::string nom,const std::string nomrdv, const std::string prenom, const std::string date,const int hdebut,const int hfin);

private:
    chainonrdv* d_t;
};

#endif // LCRDV_H
