#include "chainonrdv.h"

chainonrdv::chainonrdv(const std::string nom,const std::string date,const int hdebut,const int hfin):
    d_nomrdv(nom),d_date(date),d_hdebut(hdebut),d_hfin(hfin),d_participants(),d_suiv(nullptr)
{}
