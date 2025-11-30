#ifndef CHAINONRDV_H
#define CHAINONRDV_H

#include <string>
#include "lcpersonne.h"
#include "chainonpersonne.h"

class lcrdv;
class MainWindow;

class chainonrdv
{
    friend lcpersonne;
    friend chainonpersonne;
    friend lcrdv;
    friend MainWindow;
public:
    chainonrdv(const std::string nom,const std::string date,const int hdebut,const int hfin);
private:
    std::string d_nomrdv,d_date;
    int d_hdebut,d_hfin;
    lcpersonne d_participants;
    chainonrdv* d_suiv;//*d_prec;
};

#endif // CHAINONRDV_H
