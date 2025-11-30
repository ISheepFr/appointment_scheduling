#ifndef CHAINONPERSONNE_H
#define CHAINONPERSONNE_H

#include <string>
#include "lcpersonne.h"
#include "lcrdv.h"


class chainonpersonne
{
    friend lcpersonne;
    friend MainWindow;
    friend lcrdv;
public:
    chainonpersonne(const std::string nom,const std::string prenom,const std::string tel,const std::string mail);

private:
    std::string d_nom,d_prenom,d_tel,d_mail;
    chainonpersonne* d_suiv;//,*d_prec;
};

#endif // CHAINONPERSONNE_H
