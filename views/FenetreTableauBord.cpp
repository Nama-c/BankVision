#include "FenetreTableauBord.h"
#include "FenetreOperations.h"
#include "FenetreStatistiques.h"
#include "../models/Banque.h"
#include "../controllers/CompteController.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QHeaderView>
#include <QFileDialog>
#include <QMessageBox>
#include <QListWidget>
#include <QGroupBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QPushButton>
#include <QComboBox>
#include <QTableWidgetItem>

FenetreTableauBord::FenetreTableauBord(int clientId, bool admin, QWidget* parent)
    : QMainWindow(parent), clientId(clientId), estAdmin(admin) {

    Client* client = Banque::instance().trouverClientParId(clientId);
    setWindowTitle("BankVision — Tableau de bord" + (client ? " — " + client->getNomComplet() : ""));
    resize(900, 650);
    setStyleSheet("background-color: #0F1E3D;");

    construireInterface();
    chargerComptes();
}

void FenetreTableauBord::construireInterface() {
    auto* central = new QWidget(this);
    setCentralWidget(central);
    auto* layout = new QVBoxLayout(central);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(14);

    // Barre superieure : selection compte + actions
    auto* barreHaut = new QHBoxLayout();
    selecteurCompte = new QComboBox(this);
    connect(selecteurCompte, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &FenetreTableauBord::compteSelectionneChange);
    barreHaut->addWidget(new QLabel("Compte :", this));
    barreHaut->addWidget(selecteurCompte, 1);

    boutonOperations = new QPushButton("Operations", this);
    boutonOperations->setProperty("type", "primary");
    connect(boutonOperations, &QPushButton::clicked, this, &FenetreTableauBord::ouvrirOperations);
    barreHaut->addWidget(boutonOperations);

    boutonStatistiques = new QPushButton("Statistiques", this);
    boutonStatistiques->setProperty("type", "primary");
    connect(boutonStatistiques, &QPushButton::clicked, this, &FenetreTableauBord::ouvrirStatistiques);
    barreHaut->addWidget(boutonStatistiques);

    if (estAdmin) {
        boutonAdmin = new QPushButton("Administration", this);
        boutonAdmin->setProperty("type", "danger");
        connect(boutonAdmin, &QPushButton::clicked, this, &FenetreTableauBord::ouvrirAdministration);
        barreHaut->addWidget(boutonAdmin);
    }

    layout->addLayout(barreHaut);

    // Indicateur de solde
    indicateurSolde = new IndicateurSolde(this);
    layout->addWidget(indicateurSolde);

    // Historique des transactions
    auto* groupeHistorique = new QGroupBox("Historique des 30 dernieres transactions", this);
    groupeHistorique->setStyleSheet("QGroupBox { color: #D0E4FF; font-weight: bold; }");
    auto* layoutHisto = new QVBoxLayout(groupeHistorique);

    tableHistorique = new QTableWidget(0, 5, this);
    tableHistorique->setHorizontalHeaderLabels({"Date", "Type", "Montant", "Solde apres", "Description"});
    tableHistorique->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableHistorique->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableHistorique->setSelectionBehavior(QAbstractItemView::SelectRows);
    layoutHisto->addWidget(tableHistorique);

    boutonExportCsv = new QPushButton("Exporter CSV", this);
    connect(boutonExportCsv, &QPushButton::clicked, this, &FenetreTableauBord::exporterCsv);
    layoutHisto->addWidget(boutonExportCsv);

    layout->addWidget(groupeHistorique, 1);
}

void FenetreTableauBord::chargerComptes() {
    selecteurCompte->clear();
    auto comptes = Banque::instance().comptesDuClient(clientId);
    for (auto* c : comptes) {
        selecteurCompte->addItem(typeCompteVersTexte(c->getType()) + " — " + c->getIBAN(), c->getIBAN());
    }
    if (!comptes.isEmpty()) {
        compteSelectionneChange(0);
    }
}

void FenetreTableauBord::compteSelectionneChange(int index) {
    if (index < 0) return;
    QString iban = selecteurCompte->itemData(index).toString();
    CompteBancaire* c = Banque::instance().trouverCompte(iban);
    if (!c) return;

    double objectif = (c->getType() == TypeCompte::EPARGNE) ? 500000.0 : 200000.0;
    indicateurSolde->setObjectif(objectif);
    indicateurSolde->setLibelle(typeCompteVersTexte(c->getType()) + " — " + c->getIBAN());
    indicateurSolde->setSolde(c->getSolde());

    rafraichirHistorique();
}

void FenetreTableauBord::rafraichirHistorique() {
    QString iban = selecteurCompte->currentData().toString();
    CompteBancaire* c = Banque::instance().trouverCompte(iban);
    if (!c) return;

    auto historique = c->getHistorique(30);
    tableHistorique->setRowCount(historique.size());
    for (int i = 0; i < historique.size(); ++i) {
        const auto& t = historique[i];
        tableHistorique->setItem(i, 0, new QTableWidgetItem(t.date.toString("dd/MM/yyyy HH:mm")));
        tableHistorique->setItem(i, 1, new QTableWidgetItem(t.type));
        tableHistorique->setItem(i, 2, new QTableWidgetItem(QString::number(t.montant, 'f', 2)));
        tableHistorique->setItem(i, 3, new QTableWidgetItem(QString::number(t.soldeApres, 'f', 2)));
        tableHistorique->setItem(i, 4, new QTableWidgetItem(t.description));
    }

    // Rafraichir aussi le solde affiche (au cas ou une operation vient d'etre faite)
    indicateurSolde->setSolde(c->getSolde());
}

void FenetreTableauBord::ouvrirOperations() {
    QString iban = selecteurCompte->currentData().toString();
    auto* fen = new FenetreOperations(clientId, iban, this);
    connect(fen, &QDialog::finished, this, &FenetreTableauBord::rafraichirHistorique);
    fen->exec();
}

void FenetreTableauBord::ouvrirStatistiques() {
    QString iban = selecteurCompte->currentData().toString();
    auto* fen = new FenetreStatistiques(iban, this);
    fen->setAttribute(Qt::WA_DeleteOnClose);
    fen->show();
}

void FenetreTableauBord::ouvrirAdministration() {
    // Fenetre d'administration simplifiee inline (liste clients + prets en attente)
    auto* dialog = new QDialog(this);
    dialog->setWindowTitle("Administration BankVision");
    dialog->resize(600, 500);
    dialog->setStyleSheet("background-color: #0F1E3D; color: #E8F0FF;");

    auto* layout = new QVBoxLayout(dialog);
    layout->addWidget(new QLabel("Clients et comptes", dialog));

    auto* listeClients = new QListWidget(dialog);
    for (const auto& client : Banque::instance().getClients()) {
        auto comptes = Banque::instance().comptesDuClient(client.getId());
        QString ligne = client.getNomComplet() + " (" + client.getLogin() + ") — "
                        + QString::number(comptes.size()) + " compte(s)";
        listeClients->addItem(ligne);
    }
    layout->addWidget(listeClients, 1);

    layout->addWidget(new QLabel("Demandes de pret en attente", dialog));
    auto* listePrets = new QListWidget(dialog);
    for (const auto& p : Banque::instance().getPretsEnAttente()) {
        Client* c = Banque::instance().trouverClientParId(p.getClientId());
        QString ligne = QString("Pret #%1 — %2 — %3 FCFA sur %4 mois — mensualite %5 FCFA")
                             .arg(p.getId())
                             .arg(c ? c->getNomComplet() : "Client inconnu")
                             .arg(p.getMontant(), 0, 'f', 0)
                             .arg(p.getDureeMois())
                             .arg(p.calculerMensualite(), 0, 'f', 0);
        auto* item = new QListWidgetItem(ligne, listePrets);
        item->setData(Qt::UserRole, p.getId());
    }
    layout->addWidget(listePrets, 1);

    auto* barreBoutons = new QHBoxLayout();
    auto* boutonValider = new QPushButton("Valider le pret selectionne", dialog);
    boutonValider->setProperty("type", "primary");
    auto* boutonRefuser = new QPushButton("Refuser le pret selectionne", dialog);
    boutonRefuser->setProperty("type", "danger");
    barreBoutons->addWidget(boutonValider);
    barreBoutons->addWidget(boutonRefuser);
    layout->addLayout(barreBoutons);

    connect(boutonValider, &QPushButton::clicked, dialog, [listePrets, dialog]() {
        auto* item = listePrets->currentItem();
        if (!item) return;
        int id = item->data(Qt::UserRole).toInt();
        CompteController::validerPret(id);
        QMessageBox::information(dialog, "Pret valide", "Le pret a ete valide et credite au compte du client.");
        delete item;
    });
    connect(boutonRefuser, &QPushButton::clicked, dialog, [listePrets, dialog]() {
        auto* item = listePrets->currentItem();
        if (!item) return;
        int id = item->data(Qt::UserRole).toInt();
        CompteController::refuserPret(id);
        QMessageBox::information(dialog, "Pret refuse", "Le pret a ete refuse.");
        delete item;
    });

    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->exec();
}

void FenetreTableauBord::exporterCsv() {
    QString iban = selecteurCompte->currentData().toString();
    QString chemin = QFileDialog::getSaveFileName(this, "Exporter le releve", iban + ".csv", "CSV (*.csv)");
    if (chemin.isEmpty()) return;

    if (CompteController::exporterCsv(iban, chemin)) {
        QMessageBox::information(this, "Export reussi", "Le releve a ete exporte avec succes.");
    } else {
        QMessageBox::warning(this, "Erreur", "L'export du releve a echoue.");
    }
}
