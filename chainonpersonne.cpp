#include "chainonpersonne.h"

chainonpersonne::chainonpersonne(const std::string nom,const std::string prenom,const std::string tel,const std::string mail):
d_nom(nom),d_prenom(prenom),d_tel(tel),d_mail(mail),d_suiv(nullptr)
{}

