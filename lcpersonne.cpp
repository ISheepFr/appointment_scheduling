#include "lcpersonne.h"
#include"chainonpersonne.h"
#include"chainonrdv.h"

lcpersonne::lcpersonne():d_t(nullptr)
{}

/*lcpersonne::~lcpersonne()
{
    while(d_t!=nullptr)
    {
        chainonpersonne *tmp = d_t->d_suiv;
        delete d_t;
        d_t=tmp;
    }
}*/

/*lcpersonne::lcpersonne(const lcpersonne &l):d_t{nullptr}
{
   chainonpersonne *lc = l.d_t, *prevC=nullptr;

   while (lc)
   {
       chainonpersonne *nc =new chainonpersonne(lc->d_nom,lc->d_prenom,lc->d_tel,lc->d_mail);
       if(d_t==nullptr)
            d_t=nc;
        else
            prevC->d_suiv=nc;
        prevC=nc;
        lc=lc->d_suiv;
   }
}*/

void lcpersonne::ajouterpersonne(const std::string nom,const std::string prenom,const std::string nbtel,const std::string email)
{
    //ORDRE ALPHABETIQUE

        //INSERTION LISTE VIDE

        chainonpersonne *nc = new chainonpersonne(nom,prenom,nbtel,email);
        if (d_t == nullptr) {
            d_t = nc;
            return;
        }

        //INSERTION TÊTE DE LISTE

        if (nc->d_nom <= d_t->d_nom) {
            nc->d_suiv = d_t;
            d_t = nc;
            return;
        }

        //INSERTION CAS GENERAL

        //1.On cherche la position

        chainonpersonne *precC = nullptr, *c = d_t;
        while (c != nullptr && nc->d_nom >= c->d_nom) {
            precC = c;
            c = c->d_suiv;
        }

        //2.On insere

        precC->d_suiv = nc;
        nc->d_suiv = c;
}

void lcpersonne::modifierpersonne(const std::string nom, const std::string prenom,const std::string modif_nbtel,const std::string modif_email)
{
    chainonpersonne *c=d_t;
    while (c != nullptr && c->d_nom != nom && c->d_prenom != prenom) {
        c = c->d_suiv;
    }

    if(c!=nullptr)
    {
        //ON MODIFIE SEULEMENT SI NBTEL ORIGINAL != NOUVEAU NBTEL / PAREIL POUR EMAIL

        if(modif_nbtel!=c->d_tel)
            c->d_tel = modif_nbtel;
        if(modif_email!=c->d_mail)
            c->d_mail = modif_email;
    }
}

bool lcpersonne::apparaitdansliste(const std::string nom,const std::string prenom)
{
    chainonpersonne *c=d_t;
    while (c != nullptr && (c->d_nom != nom || c->d_prenom != prenom)) {
        c = c->d_suiv;
    }
    if(c==nullptr)
        return false;
    return true;
}

/*bool lcpersonne::aucunrdv(const std::string nom, const std::string prenom,lcrdv & rdv)
{
    if(rdv.d_t==nullptr)
        return true;
    chainonrdv* crt = rdv.d_t;
    while(crt!=nullptr)
    {
        if(crt->participants.apparaitdansliste(nom,prenom))
            return false;
        crt=crt->d_suiv;
    }
    return true;
}*/

void lcpersonne::supprimerpersonne(const std::string nom,const std::string prenom)
{
    if (d_t == nullptr)
            return;

        //afficher "voulez vous vraiment supprimer ?


        // Declaration des pointeurs vers le chainon precedent et le courant
        chainonpersonne *precC = nullptr, *c = d_t;


            // Cas de la suppression de la tete
            if (nom == d_t->d_nom && prenom == d_t->d_prenom) {
                d_t = c->d_suiv;
                delete c;
                return;
            }

            // Cas de la suppression au milieu de la liste
            // On cherche d'abord le chainon
            while (c != nullptr && c->d_nom < nom && c->d_prenom < prenom) {
                precC = c;
                c = c->d_suiv;
            }

            // On le supprime ensuite
            if (c != nullptr && c->d_nom == nom && c->d_prenom == prenom) {
                precC->d_suiv = c->d_suiv;
                delete c;
            }
    }

void lcpersonne::recopie(const lcpersonne &l)
{
    chainonpersonne *lc = l.d_t, *prevC=nullptr;

    while (lc)
    {
        chainonpersonne *nc = new chainonpersonne(lc->d_nom,lc->d_prenom,lc->d_tel,lc->d_mail);
        if(d_t==nullptr)
             d_t=nc;
         else
             prevC->d_suiv=nc;
         prevC=nc;
         lc=lc->d_suiv;
    }
}

std::string lcpersonne::telpers(const std::string nom,const std::string prenom)
{
    chainonpersonne *c=d_t;
    while (c != nullptr && c->d_nom != nom && c->d_prenom != prenom) {
        c = c->d_suiv;
    }
    return c->d_tel;
}

std::string lcpersonne::mailpers(const std::string nom, const std::string prenom)
{
    chainonpersonne *c=d_t;
    while (c != nullptr && c->d_nom != nom && c->d_prenom != prenom) {
        c = c->d_suiv;
    }
    return c->d_mail;
}

int lcpersonne::taille()
{
    chainonpersonne *c=d_t;
    int i=0;
    while (c != nullptr )
    {
        c = c->d_suiv;
        i++;
    }
    return i;
}

bool lcpersonne::touslibre(lcrdv rdv,const std::string nomrdv,const std::string date,const int hdebut,const int hfin)
{
    chainonpersonne *pers=d_t;
    while(pers)
    {
        if(rdv.librepour(pers->d_nom,pers->d_prenom,nomrdv,date,hdebut,hfin))
            pers=pers->d_suiv;
        else
            return false;
    }
    return true;
}
