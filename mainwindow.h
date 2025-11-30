#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "chainonpersonne.h"
#include "chainonrdv.h"
#include <QStandardItemModel>
#include <QMessageBox>
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    /********************ONCLICKED BOUTTONS GENERAL*****************************/

        void on_pb_add_personne_G_clicked();
        void on_pb_delete_personne_G_clicked();
        void on_pb_modif_personne_G_clicked();

        void on_pb_add_rdv_G_clicked();
        void on_pb_modif_rdv_G_clicked();
        void on_pb_delete_rdv_G_clicked();



     /*******************ONCLICKED BOUTTONS ANNULER****************************/

        void on_pb_cancel_personne_clicked();
        void on_pb_cancel_personne_sup_clicked();
        void on_pb_cancel_personne_modif_clicked();

        void on_pb_cancel_rdv_add_clicked();
        void on_pb_cancel_rdv_supp_clicked();
        void on_pb_cancel_rdv_modif_clicked();


    /*******************ONCLICKED BOUTTONS VALIDER****************************/

        void on_pb_add_personne_clicked();
        void on_pb_delete_personne_clicked();
        void on_pb_modif_personne_clicked();

        void on_pb_add_rdv_clicked();
        void on_pb_delete_rdv_clicked();
        void on_pb_modif_rdv_clicked();


     /*****************PERSONNE**************************/
        void Affichage_Ajout_Personne(bool state);
        void Affichage_Supp_Personne(bool state);
        void Affichage_Modif_Personne(bool state);

     /*****************RDV**************************/
        void Affichage_Ajout_Rdv(bool state);
        void Affichage_Supp_Rdv(bool state);
        void Affichage_Modif_Rdv(bool state);





        void on_pb_fin_participant_clicked();

        void on_pb_add_participant_clicked();

        void on_pb_fin_modif_clicked();

        void on_pb_supp_modif_clicked();

        void on_pb_add_modif_clicked();

        void on_pushButton_recherche_rdv_date_clicked();

        void on_pushButton_recherche_rdv_personne_clicked();


        void on_pushButton_rdvpersdate_clicked();

        void on_pushButton_afficherpaticipantsrdv_clicked();

private:
    Ui::MainWindow *ui;

    lcrdv d_all_rdv;
    lcpersonne d_all_personne;
    std::string nomrdvtemp,daterdvtmp;
    QStandardItemModel *modeltable;

    int hdrdvtmp,hfrdvtmp;

    void Affichage_start();

    void Affichage_Agenda();



    void Erreur_champ_vide();
    void Erreur_apparait_deja();
    void Erreur_apparait_pas();
    void Erreur_possede_rdv();
    void Erreur_saisie_invalide();
    void Erreur_participant_pas_enregistre();
    void Erreur_partipant_pas_libre();

    void messagebox(QString titre, QString message,QMessageBox::Icon icon);


    void Valide_Action();









};
#endif // MAINWINDOW_H
