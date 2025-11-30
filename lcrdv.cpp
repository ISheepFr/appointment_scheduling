#include "lcrdv.h"
#include "chainonrdv.h"

lcrdv::lcrdv():d_t(nullptr)
{}

//lcrdv::~lcrdv()
/*{
    while(d_t!=nullptr)
    {
        chainonrdv *tmp = d_t->d_suiv;
        delete d_t;
        d_t=tmp;
    }
}*/

bool lcrdv::aucunrdv(const std::string nom, const std::string prenom) const
{
    if(d_t==nullptr)
        return true;
    chainonrdv* crt = d_t;
    while(crt!=nullptr)
    {
        if(crt->d_participants.apparaitdansliste(nom,prenom))
            return false;
        crt=crt->d_suiv;
    }
    return true;
}

void lcrdv::ajouterrdv(const std::string nom,const std::string date,const int hdebut,const int hfin,const lcpersonne & participants)
{

    chainonpersonne* fdp= participants.d_t;//verifier si participants libres
    while(fdp)
    {
        if(this->librepour(fdp->d_nom,fdp->d_prenom,date,hdebut,hfin))
            fdp=fdp->d_suiv;
        else
            return; // pas libre
    }

    //INSERTION LISTE VIDE

        chainonrdv *nc = new chainonrdv(nom,date,hdebut,hfin);
        if (d_t == nullptr) {
            d_t = nc;
            return;
        }

        //INSERTION TÃŠTE DE LISTE

        if (nc->d_nomrdv < d_t->d_nomrdv) {
            nc->d_suiv = d_t;
            d_t = nc;
            return;
        }

        //INSERTION CAS GENERAL

        //1.On cherche la position

        chainonrdv *precC = nullptr, *c = d_t;
        while (c != nullptr && nc->d_nomrdv > c->d_nomrdv) {
            precC = c;
            c = c->d_suiv;
        }

        //2.On insere

        precC->d_suiv = nc;
        nc->d_suiv = c;

}

void lcrdv::modifierrdv(const std::string nom,const std::string date,const int hdebut,const int hfin)
{
    /*chainonpersonne* fdp= participants.d_t;//verifier si participants libres
    while(fdp)
    {
        if(this->librepour(fdp->d_nom,fdp->d_prenom,date,hdebut,hfin))
            fdp=fdp->d_suiv;
        else
            return; // pas libre
    }*/
    //contrainte participants libre a nouvelle date/heure
    chainonrdv *c=d_t;
    while (c->d_nomrdv != nom)
       c = c->d_suiv;
    if(date!=c->d_date)
       c->d_date=date;
    if(hdebut!=c->d_hdebut)
        c->d_hdebut=hdebut;
    if(hfin!=c->d_hfin)
        c->d_hfin=hfin;
}

void lcrdv::supprimerrdv(const std::string &nom)
{
    // Cas de la liste vide
            if (d_t == nullptr)
                return;

            //voulez vous vrmt supprimer

            // Declaration des pointeurs vers le chainon precedent et le courant
            chainonrdv *precC = nullptr, *c = d_t;

            // Cas de la suppression de la tete
            if (nom == d_t->d_nomrdv) {
                d_t = c->d_suiv;
                delete c;
                return;
            }

            // Cas de la suppression au milieu de la liste
            // On cherche d_t'abord le chainon
            while (c != nullptr && c->d_nomrdv < nom) {
                precC = c;
                c = c->d_suiv;
            }

            // On le supprime ensuite
            if (c != nullptr && c->d_nomrdv == nom) {
                precC->d_suiv = c->d_suiv;
                delete c;
            }
}

/*lcrdv lcrdv::rdvdate(const std::string date)
{
    chainonrdv* c = d_t;
    lcrdv listedate;
    while(c!=nullptr)
    {
        if(c->d_date==date)
            listedate.ajouterrdv(c->d_nomrdv,c->d_date,c->d_hdebut,c->d_hfin,c->d_participants);
    }
    return listedate;
}*/

/*lcrdv lcrdv::rdvpersonne(const std::string nom,const std::string prenom)
{
    chainonrdv* c = d_t;
    lcrdv rdvpers;
    while(c!=nullptr)
    {
        if(c->d_participants.apparaitdansliste(nom,prenom))
            rdvpers.ajouterrdv(c->d_nomrdv,c->d_date,c->d_hdebut,c->d_hfin,c->d_participants);
    }
    return rdvpers;
}*/

bool lcrdv::librepour(const std::string nom, const std::string prenom,const std::string date,const int hdebut,const int hfin)
{
    chainonrdv* c= d_t;//verifier si participants libres
    while(c)
    {
        while(c!=nullptr&&c->d_date!=date)
        {
            c=c->d_suiv;
        }
        if(c!=nullptr)
        {
            if(hfin<=c->d_hdebut)
                c=c->d_suiv;
            else if(hdebut>=c->d_hfin)
                c=c->d_suiv;
            else if(c->d_participants.apparaitdansliste(nom,prenom))
                return false;
            else
                c=c->d_suiv;
        }
    }
    return true;
}

bool lcrdv::apparait_deja(const std::string nomrdv)
{
    chainonrdv *c=d_t;
    while (c != nullptr && c->d_nomrdv != nomrdv) {
        c = c->d_suiv;
    }
    if(c==nullptr)
        return false;
    return true;
}

void lcrdv::ajouterparticipant(const std::string nomrdv, lcpersonne lcallpersonne,const std::string nom, const std::string prenom)
{

    chainonrdv *c=d_t;
    while (c != nullptr && c->d_nomrdv != nomrdv) {
        c = c->d_suiv;
    }
    c->d_participants.ajouterpersonne(nom,prenom,lcallpersonne.telpers(nom,prenom),lcallpersonne.mailpers(nom,prenom));
}

bool lcrdv::participeardv(const std::string nomrdv,const std::string nom,const std::string prenom)
{
    chainonrdv *c=d_t;
    while (c != nullptr && c->d_nomrdv != nomrdv) {
        c = c->d_suiv;
    }
    if(c->d_participants.apparaitdansliste(nom,prenom))
        return true;
    return false;
}

void lcrdv::supprimerparticipant(const std::string nomrdv,const std::string nom,const std::string prenom)
{
    chainonrdv *c=d_t;
    while (c != nullptr && c->d_nomrdv != nomrdv) {
        c = c->d_suiv;
    }
    c->d_participants.supprimerpersonne(nom,prenom);
}

void lcrdv::recherchedate(const std::string daterdv)
{
    chainonrdv *c=d_t;
    while (c != nullptr && c->d_date != daterdv) {
        c = c->d_suiv;
    }
}

bool lcrdv::librepour(const std::string nom,const std::string nomrdv, const std::string prenom, const std::string date,const int hdebut,const int hfin)
{
    chainonrdv* c= d_t;//verifier si participants libres
    while(c)
    {
        while(c!=nullptr&&c->d_date!=date)
        {
            c=c->d_suiv;
        }
        if(c!=nullptr)
        {
            if(nomrdv==c->d_nomrdv)
                c=c->d_suiv;
            else if(hfin<=c->d_hdebut)
                c=c->d_suiv;
            else if(hdebut>=c->d_hfin)
                c=c->d_suiv;
            else if(c->d_participants.apparaitdansliste(nom,prenom))
                return false;
            else
                c=c->d_suiv;
        }
    }
    return true;
}
