#pragma once
#include <QMainWindow>
#include <QPushButton>
#include <QTableWidget>
#include <QComboBox>
#include <QListWidget>
#include "widgets/IndicateurSolde.h"

// Fenetre principale apres connexion : comptes, historique, acces aux autres modules
class FenetreTableauBord : public QMainWindow {
    Q_OBJECT
public:
    FenetreTableauBord(int clientId, bool admin, QWidget* parent = nullptr);

private slots:
    void compteSelectionneChange(int index);
    void ouvrirOperations();
    void ouvrirStatistiques();
    void ouvrirAdministration();
    void exporterCsv();
    void rafraichirHistorique();

private:
    void construireInterface();
    void chargerComptes();

    int  clientId;
    bool estAdmin;

    QComboBox*     selecteurCompte;
    IndicateurSolde* indicateurSolde;
    QTableWidget*  tableHistorique;
    QPushButton*   boutonOperations;
    QPushButton*   boutonStatistiques;
    QPushButton*   boutonAdmin;
    QPushButton*   boutonExportCsv;
};
