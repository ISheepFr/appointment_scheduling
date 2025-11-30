#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDebug>
#include <QMessageBox>
#include <QTableView>

MainWindow::MainWindow(QWidget *parent):QMainWindow(parent), ui(new Ui::MainWindow), d_all_rdv(),d_all_personne()
{
    ui->setupUi(this);
    Affichage_start();
    Affichage_Agenda();


}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::Affichage_start()
{
/********************PERSONNE*****************************/

    ui->W_form_add_personne->setVisible(false);
    ui->W_pb_add_personne->setVisible(false);

    ui->W_form_delete_personne->setVisible(false);
    ui->W_pb_delete_personne->setVisible(false);

    ui->W_pb_modif_personne->setVisible(false);
    ui->W_form_modif_personne->setVisible(false);

/********************RENDEZ-VOUS*****************************/

    ui->W_form_add_rdv->setVisible(false);
    ui->W_pb_add_rdv->setVisible(false);

    ui->W_form_supp_rdv->setVisible(false);
    ui->W_pb_supp_rdv->setVisible(false);

    ui->W_pb_modif_rdv->setVisible(false);
    ui->W_form_modif_rdv->setVisible(false);


    ui->W_form_add_participant->setVisible(false);
    ui->W_form_modifparticipant->setVisible(false);


}
//**************************PERSONNE**************************************
void MainWindow::Affichage_Ajout_Personne(bool state)
{
    ui->W_form_add_personne->setVisible(state);
    ui->W_pb_add_personne->setVisible(state);

    ui->pb_add_personne_G->setVisible(!state);
    ui->pb_modif_personne_G->setVisible(!state);
    ui->pb_delete_personne_G->setVisible(!state);

}
void MainWindow::Affichage_Supp_Personne(bool state)
{
    ui->W_form_delete_personne->setVisible(state);
    ui->W_pb_delete_personne->setVisible(state);

    ui->pb_add_personne_G->setVisible(!state);
    ui->pb_modif_personne_G->setVisible(!state);
    ui->pb_delete_personne_G->setVisible(!state);
}
void MainWindow::Affichage_Modif_Personne(bool state)
{
    ui->W_form_modif_personne->setVisible(state);
    ui->W_pb_modif_personne->setVisible(state);

    ui->pb_add_personne_G->setVisible(!state);
    ui->pb_modif_personne_G->setVisible(!state);
    ui->pb_delete_personne_G->setVisible(!state);
}

//************************RDV********************************************

void MainWindow::Affichage_Ajout_Rdv(bool state)
{
    ui->W_form_add_rdv->setVisible(state);
    ui->W_pb_add_rdv->setVisible(state);

    ui->pb_add_rdv_G->setVisible(!state);
    ui->pb_modif_rdv_G->setVisible(!state);
    ui->pb_delete_rdv_G->setVisible(!state);
}
void MainWindow::Affichage_Supp_Rdv(bool state)
{
    ui->W_form_supp_rdv->setVisible(state);
    ui->W_pb_supp_rdv->setVisible(state);

    ui->pb_add_rdv_G->setVisible(!state);
    ui->pb_modif_rdv_G->setVisible(!state);
    ui->pb_delete_rdv_G->setVisible(!state);
}
void MainWindow::Affichage_Modif_Rdv(bool state)
{
    ui->W_form_modif_rdv->setVisible(state);
    ui->W_pb_modif_rdv->setVisible(state);

    ui->pb_add_rdv_G->setVisible(!state);
    ui->pb_modif_rdv_G->setVisible(!state);
    ui->pb_delete_rdv_G->setVisible(!state);
}



void MainWindow::Affichage_Agenda()
{
    ui->calendarWidget->showToday();
    QDate date = ui->calendarWidget->selectedDate();

    QTextCharFormat fmt;
    fmt.setBackground(Qt::green);
    ui->calendarWidget->setDateTextFormat(date,fmt);


}

/********************ONCLICKED BOUTTONS GENERAL*****************************/
//-----------------------------PERSONNE-------------------------------------
void MainWindow::on_pb_add_personne_G_clicked()
{
    Affichage_Ajout_Personne(true);
}

void MainWindow::on_pb_delete_personne_G_clicked()
{
    Affichage_Supp_Personne(true);
}

void MainWindow::on_pb_modif_personne_G_clicked()
{
    Affichage_Modif_Personne(true);
}
//-----------------------------RDV----------------------------------------
void MainWindow::on_pb_add_rdv_G_clicked()
{
    Affichage_Ajout_Rdv(true);
    nomrdvtemp="";
}

void MainWindow::on_pb_modif_rdv_G_clicked()
{
    Affichage_Modif_Rdv(true);
}

void MainWindow::on_pb_delete_rdv_G_clicked()
{
    Affichage_Supp_Rdv(true);
}

/*******************ONCLICKED BOUTTONS ANNULER****************************/
//-----------------------------PERSONNE-------------------------------------
void MainWindow::on_pb_cancel_personne_clicked()
{
    Affichage_Ajout_Personne(false);
}

void MainWindow::on_pb_cancel_personne_sup_clicked()
{
    Affichage_Supp_Personne(false);
}

void MainWindow::on_pb_cancel_personne_modif_clicked()
{
    Affichage_Modif_Personne(false);
}

//-----------------------------RDV----------------------------------------

void MainWindow::on_pb_cancel_rdv_add_clicked()
{
    nomrdvtemp="";
    Affichage_Ajout_Rdv(false);
}

void MainWindow::on_pb_cancel_rdv_supp_clicked()
{
    Affichage_Supp_Rdv(false);
}

void MainWindow::on_pb_cancel_rdv_modif_clicked()
{
    Affichage_Modif_Rdv(false);
}


/***********************ONCLICKED BOUTTONS VALIDER***********************/
//-----------------------------PERSONNE-------------------/rajouter condition/------------------


void MainWindow::on_pb_add_personne_clicked()
{
    std::string qnom, qprenom,qtel,qmail;
        qnom=ui->lineEdit_nom_add->text().toStdString();
        qprenom=ui->lineEdit_prenom_add->text().toStdString();
        qtel=ui->lineEdit_nbtel_add->text().toStdString();
        qmail=ui->lineEdit_adresseMail_add->text().toStdString();


        if(qnom!="" && qprenom!="" && qtel!="" && qmail!="")
        {
            if(d_all_personne.apparaitdansliste(qnom,qprenom))
            {
                //Erreur_apparait_deja();
                messagebox("Erreur","La personne est déja présente",QMessageBox::Warning);
            }

            else
            {


            d_all_personne.ajouterpersonne(qnom,qprenom,qtel,qmail);
            //Valide_Action();
            messagebox("Action Effectué","La personne a été ajoutée",QMessageBox::Information);

          /*  ui->lineEdit_nom_add->setText("");
            ui->lineEdit_prenom_add->setText("");
            ui->lineEdit_nbtel_add->setText("");
            ui->lineEdit_adresseMail_add->setText("");*/

            //Affichage_Ajout_Personne(false);
        }}
        else
        {
            //Erreur_champ_vide();
            messagebox("Erreur","Erreur, des champs néccessaire sont vides",QMessageBox::Warning);
        }
}

void MainWindow::on_pb_delete_personne_clicked()
{
    std::string nom,prenom;
    nom=ui->lineEdit_nom_sup->text().toStdString();
    prenom=ui->lineEdit_prenom_sup->text().toStdString();

    if(d_all_personne.apparaitdansliste(nom,prenom))
    {
        if(d_all_rdv.aucunrdv(nom,prenom))
        {
             d_all_personne.supprimerpersonne(nom,prenom);
             //Valide_Action();
             messagebox("Action effectué","La personne a été suprimée",QMessageBox::Information);
             //Affichage_Supp_Personne(false);
        }
      else{
            //Erreur_possede_rdv();
            messagebox("Erreur","La personne possède un rendez-vous",QMessageBox::Warning);
        }
    }
    else
    {
       //Erreur_apparait_pas();
       messagebox("Erreur","La personne n'a pas été trouvée",QMessageBox::Warning);
    }


}

void MainWindow::on_pb_modif_personne_clicked()
{
    std::string nom,prenom,nbtel,email;
    nom=ui->lineEdit_nom_modif->text().toStdString();
    prenom=ui->lineEdit_prenom_modif->text().toStdString();
    nbtel=ui->lineEdit_nbtel_modif->text().toStdString();
    email=ui->lineEdit_adresseMail_modif->text().toStdString();

    if(d_all_personne.apparaitdansliste(nom,prenom)==false)
    {
        //Erreur_apparait_pas();
        messagebox("Erreur","La personne n'a pas été trouvée",QMessageBox::Warning);
    }

    else if(nbtel=="" && email=="")
    {
        //Erreur_champ_vide();
        messagebox("Erreur","Certains champs nécessaires sont vides",QMessageBox::Warning);
    }

    else if(nbtel=="")
    {
         d_all_personne.modifierpersonne(nom,prenom,d_all_personne.telpers(nom,prenom),email);
         //Valide_Action();

         messagebox("Action effectué","La personne a été modifié",QMessageBox::Information);

         //Affichage_Modif_Personne(false);
    }

    else if(email=="")
    {
        d_all_personne.modifierpersonne(nom,prenom,nbtel,d_all_personne.mailpers(nom,prenom));
        //Valide_Action();

        messagebox("Action effectué","La personne a été modifié",QMessageBox::Information);

        //Affichage_Modif_Personne(false);
    }

    else if(email!=""&&nbtel!="")
    {
        d_all_personne.modifierpersonne(nom,prenom,nbtel,email);
        //Valide_Action();
        messagebox("Action effectué","La personne a été modifié",QMessageBox::Information);
        //Affichage_Modif_Personne(false);
    }


}

//-----------------------------RDV-------------------/rajouter condition/------------------

void MainWindow::on_pb_add_rdv_clicked()
{
    //std::string daterdv;
    //int hdrdv,hfrdv;
    lcpersonne participants;

    nomrdvtemp=ui->lineEdit_nom_add_rdv->text().toStdString();
    daterdvtmp=ui->dateEdit_ajout->date().toString().toStdString();

    hdrdvtmp=ui->spinbox_hd_add->value();
    hfrdvtmp=ui->spinbox_hf_add->value();

    if(hdrdvtmp>=hfrdvtmp||nomrdvtemp=="")
            //Erreur_saisie_invalide();
            messagebox("Erreur","L'heure de fin doit être superieur a l'heure de début",QMessageBox::Warning);
        else if(d_all_rdv.apparait_deja(nomrdvtemp))
            //Erreur_apparait_deja();
            messagebox("Erreur","Le rendez-vous est déja présent",QMessageBox::Warning);
        else
        {
          d_all_rdv.ajouterrdv(nomrdvtemp,daterdvtmp,hdrdvtmp,hfrdvtmp,participants);
         // Valide_Action();
          messagebox("Action effectué","Le rendez-vous a été ajouté",QMessageBox::Information);

          ui->W_form_add_participant->setVisible(true);
          ui->W_form_add_rdv->setVisible(false);
          ui->W_pb_add_rdv->setVisible(false);

        }
    //Affichage_Ajout_Rdv(false);
}

void MainWindow::on_pb_delete_rdv_clicked()
{
    std::string nomrdv;
    nomrdv=ui->LineEdit_nomsupp_rdv->text().toStdString();
    if(d_all_rdv.apparait_deja(nomrdv))
    {
        d_all_rdv.supprimerrdv(nomrdv);
        //Valide_Action();
        messagebox("Action effectué","Le rendez-vous a été supprimé",QMessageBox::Information);
    }
    else
        //Erreur_apparait_pas();
        messagebox("Erreur","Le rendez-vous n'existe pas",QMessageBox::Warning);
    //Affichage_Supp_Rdv(false);
}

void MainWindow::on_pb_modif_rdv_clicked()
{
    //std::string daterdv;
    //int hd,hf;

    nomrdvtemp=ui->lineEdit_nommodif_rdv->text().toStdString();
    daterdvtmp=ui->dateEdit_date_modif->date().toString().toStdString();

    hdrdvtmp=ui->spinbox_hd_modif->value();
    hfrdvtmp=ui->spinbox_hf_modif->value();
    if(hdrdvtmp>=hfrdvtmp)

        //Erreur_saisie_invalide();
        messagebox("Erreur","L'heure de fin doit être superieur a l'heure de début",QMessageBox::Warning);
    else if(d_all_rdv.apparait_deja(nomrdvtemp))
    {
        chainonrdv *c;
        c=d_all_rdv.d_t;
        while(c!=nullptr&&c->d_nomrdv!=nomrdvtemp)
        {
            c=c->d_suiv;
        }
        if(c->d_participants.touslibre(d_all_rdv,nomrdvtemp,daterdvtmp,hdrdvtmp,hfrdvtmp))
        {
            d_all_rdv.modifierrdv(nomrdvtemp,daterdvtmp,hdrdvtmp,hfrdvtmp);
            //Valide_Action();
            messagebox("Action effectué","Le rendez-vous à été modifié",QMessageBox::Information);
            ui->W_form_modifparticipant->setVisible(true);
            ui->W_pb_modif_rdv->setVisible(false);
            ui->W_form_modif_rdv->setVisible(false);
        }
        else
        {
            messagebox("Erreur","Un des participants n'est pas libre a ce moment",QMessageBox::Warning);
        }
    }
    else
        //Erreur_apparait_pas();
        messagebox("Erreur","Le rendez-vous n'a pas été trouvé",QMessageBox::Warning);
    //Affichage_Modif_Rdv(false);  
}

/**********************pas rangé********************************/

void MainWindow::messagebox(QString titre, QString message,QMessageBox::Icon icone)
{
    QMessageBox msg;
    msg.setWindowTitle(titre);
    msg.setText(message);
    msg.setIcon(icone);
    msg.setStandardButtons(QMessageBox::Ok);
    msg.exec();
}

void MainWindow::on_pb_fin_participant_clicked()
{
    ui->W_form_add_participant->setVisible(false);
    ui->W_form_add_rdv->setVisible(true);
    ui->W_pb_add_rdv->setVisible(true);
    nomrdvtemp="";
    //daterdvtmp="";
}

void MainWindow::on_pb_add_participant_clicked()
{
    std::string nom,prenom;
    nom=ui->lineEdit_nomparticipant_add->text().toStdString();
    prenom=ui->lineEdit_prenomparticipant_add->text().toStdString();
    if(d_all_personne.apparaitdansliste(nom,prenom))
    {
        if(d_all_rdv.participeardv(nomrdvtemp,nom,prenom))
        {
            //Erreur_apparait_deja();
            messagebox("Erreur","Cette personne participe déja au rendez-vous",QMessageBox::Warning);
        }
        else
        {
            if(d_all_rdv.librepour(nom,prenom,daterdvtmp,hdrdvtmp,hfrdvtmp))
            {
                d_all_rdv.ajouterparticipant(nomrdvtemp,d_all_personne,nom,prenom);
                //Valide_Action();
                messagebox("Action effectué","La personne a été ajouté au rendez-vous",QMessageBox::Information);
            }
            else
            {
                //Erreur_partipant_pas_libre();
                messagebox("Erreur","Cette personne a deja un rendez vous au meme moment",QMessageBox::Warning);
            }
        }
    }
    else
    {
        //Erreur_participant_pas_enregistre();
        messagebox("Erreur","La personne n'est pas enregistré dans la liste",QMessageBox::Warning);
    }
}

void MainWindow::on_pb_fin_modif_clicked()
{
    nomrdvtemp="";
    ui->W_form_modifparticipant->setVisible(false);
    ui->W_form_modif_rdv->setVisible(true);
    ui->W_pb_modif_rdv->setVisible(true);
}

void MainWindow::on_pb_supp_modif_clicked()
{
    std::string nom,prenom;
    nom=ui->lineEdit_nomparticipant_modif->text().toStdString();
    prenom=ui->lineEdit_prenomparticipant_modif->text().toStdString();
    if(d_all_rdv.participeardv(nomrdvtemp,nom,prenom))
    {
          d_all_rdv.supprimerparticipant(nomrdvtemp,nom,prenom);
          //Valide_Action();
          messagebox("Action effectué","La personne a été supprimé du rendez-vous",QMessageBox::Information);
    }
    else
        //Erreur_apparait_pas();
        messagebox("Erreur","Cette personne ne participe pas au rendez-vous",QMessageBox::Warning);
}

void MainWindow::on_pb_add_modif_clicked()
{
    std::string nom,prenom;
    nom=ui->lineEdit_nomparticipant_modif->text().toStdString();
    prenom=ui->lineEdit_prenomparticipant_modif->text().toStdString();
    if(d_all_rdv.participeardv(nomrdvtemp,nom,prenom))
        //Erreur_apparait_deja();
         messagebox("Erreur","Cette personne participe déja au rendez-vous",QMessageBox::Warning);
    else
    {
        if(d_all_rdv.librepour(nom,prenom,daterdvtmp,hdrdvtmp,hfrdvtmp))
        {
            d_all_rdv.ajouterparticipant(nomrdvtemp,d_all_personne,nom,prenom);
            //Valide_Action();
             messagebox("Action effectué","La personne a été ajouté au rendez-vous",QMessageBox::Information);
        }
        else
            messagebox("Erreur","La personne a deja un rendez vous a ce moment",QMessageBox::Warning);
    }
}

void MainWindow::on_pushButton_recherche_rdv_date_clicked()
{
    ui->combobox_liste_rdv_date->clear();
    std::string daterdv,nomrdv;
    int i=0;
    daterdv=ui->dateEdit_recherche_rdv_date->date().toString().toStdString();
    chainonrdv *c=d_all_rdv.d_t;
    while(c!=nullptr)
    {
        while (c != nullptr && c->d_date != daterdv)
        {
            c = c->d_suiv;
        }
        if(c!=nullptr)
        {
            nomrdv=c->d_nomrdv;
            ui->combobox_liste_rdv_date->insertItem(i,QString::fromStdString(c->d_nomrdv)+","+QString::number(c->d_hdebut)
                                                    +"h à "+QString::number(c->d_hfin)+"h " + QString::number(c->d_participants.taille())
                                                    +" participant(s)");
            i++;
            c=c->d_suiv;
        }
    }
    if(ui->combobox_liste_rdv_date->count()==0)
        messagebox("Information","Aucun rdv de prévu à cette date",QMessageBox::Information);
}

void MainWindow::on_pushButton_recherche_rdv_personne_clicked()
{
    ui->comboBox_rdvpersonne->clear();
    std::string nom,prenom;
    int i=0;
    nom=ui->lineEdit_rdvpers_nom->text().toStdString();
    prenom=ui->lineEdit_rdvdepers_prenom->text().toStdString();
    if(d_all_personne.apparaitdansliste(nom,prenom))
    {
        chainonrdv *c=d_all_rdv.d_t;
        while (c != nullptr)
        {
            if(c->d_participants.apparaitdansliste(nom,prenom))
            {
                ui->comboBox_rdvpersonne->insertItem(i,QString::fromStdString(c->d_nomrdv)+", "+QString::fromStdString(c->d_date)
                                                        +", "+QString::number(c->d_hdebut)+"h à "+QString::number(c->d_hfin)+"h");
                        i++;
            }
            c = c->d_suiv;
        }
        if(ui->comboBox_rdvpersonne->count()==0)
            messagebox("Information","Cette personne n'as aucun rdv de prévu",QMessageBox::Information);
    }
    else
        messagebox("Erreur","Cette personne n'apparait pas dans la liste des personnes",QMessageBox::Warning);
}

void MainWindow::on_pushButton_rdvpersdate_clicked()
{
    std::string nom,prenom,daterdv;
    int hd,hf;
    nom=ui->lineEdit_rdvpersdate_nom->text().toStdString();
    prenom=ui->lineEdit_rdvpersdate_prenom->text().toStdString();
    daterdv=ui->dateEdit_recherche_rdv_date->date().toString().toStdString();
    hd=ui->spinBox_hd_recherche->value();
    hf=ui->spinBox_hf_recherche->value();
    if(hf<=hd)
        messagebox("Erreur","Heures saisie invalides",QMessageBox::Warning);
    else if(d_all_rdv.librepour(nom,prenom,daterdv,hd,hf))
        ui->lb_resultat_recherche->setText("Non");
    else
        ui->lb_resultat_recherche->setText("Oui");
}

void MainWindow::on_pushButton_afficherpaticipantsrdv_clicked()
{
    std::string nomrdv;
    nomrdv=ui->lineEdit_nomrdvrechercherparticipants->text().toStdString();
    chainonrdv *c=d_all_rdv.d_t;
    while (c != nullptr&&c->d_nomrdv!=nomrdv)
    {
        c=c->d_suiv;
    }
    if(c==nullptr)
        messagebox("Erreur","Aucun rendez vous avec ce nom n'as été saisi",QMessageBox::Warning);
    else
    {
        int i=0;
        modeltable = new QStandardItemModel(c->d_participants.taille(),4,this);
        modeltable->setHorizontalHeaderLabels({"Nom","Prenom","Tel","Mail"});
        chainonpersonne *participant=c->d_participants.d_t;
        while(participant!=nullptr)
        {
            QStandardItem* nomp = new QStandardItem(QString::fromStdString(participant->d_nom));
            modeltable->setItem(i,0,nomp);
            QStandardItem* prenomp = new QStandardItem(QString::fromStdString(participant->d_prenom));
            modeltable->setItem(i,1,prenomp);
            QStandardItem* telp = new QStandardItem(QString::fromStdString(participant->d_tel));
            modeltable->setItem(i,2,telp);
            QStandardItem* mailp = new QStandardItem(QString::fromStdString(participant->d_mail));
            modeltable->setItem(i,3,mailp);
            participant=participant->d_suiv;
            i++;
        }
        ui->tableView->setModel(modeltable);
    }
}
