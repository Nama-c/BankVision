#include "CompteController.h"
#include "../models/Banque.h"
#include "../data/DataManager.h"
#include <QFile>
#include <QTextStream>
#include <QRandomGenerator>

static void synchroniserTransaction(CompteBancaire* c) {
    // Enregistre la derniere transaction et le nouveau solde en base
    auto historique = c->getHistorique(1);
    if (!historique.isEmpty()) {
        DataManager::instance().enregistrerTransaction(historique.first());
    }
    DataManager::instance().mettreAJourSoldeCompte(c->getIBAN(), c->getSolde());
}

bool CompteController::deposer(const QString& iban, double montant, const QString& desc,
                                CategorieDepense cat) {
    CompteBancaire* c = Banque::instance().trouverCompte(iban);
    if (!c) return false;
    if (!c->deposer(montant, desc, cat)) return false;
    synchroniserTransaction(c);
    return true;
}

bool CompteController::retirer(const QString& iban, double montant, const QString& desc,
                                CategorieDepense cat) {
    CompteBancaire* c = Banque::instance().trouverCompte(iban);
    if (!c) return false;
    if (!c->retirer(montant, desc, cat)) return false;
    synchroniserTransaction(c);
    return true;
}

bool CompteController::virer(const QString& ibanSource, const QString& ibanDest,
                              double montant, const QString& desc) {
    CompteBancaire* src = Banque::instance().trouverCompte(ibanSource);
    CompteBancaire* dst = Banque::instance().trouverCompte(ibanDest);
    if (!src || !dst) return false;
    if (!src->virer(*dst, montant, desc)) return false;

    synchroniserTransaction(src);
    synchroniserTransaction(dst);
    return true;
}

QString CompteController::genererNouvelIban() {
    quint32 suffixe = QRandomGenerator::global()->bounded(10000000, 99999999);
    return "SN08" + QString::number(suffixe);
}

bool CompteController::creerCompte(int clientId, TypeCompte type, double soldeInitial) {
    QString iban = genererNouvelIban();
    CompteBancaire c(iban, clientId, type, soldeInitial);
    if (!DataManager::instance().creerCompte(c)) return false;
    Banque::instance().ajouterCompte(c);
    Client* client = Banque::instance().trouverClientParId(clientId);
    if (client) client->ajouterCompte(iban);
    return true;
}

bool CompteController::exporterCsv(const QString& iban, const QString& cheminFichier) {
    CompteBancaire* c = Banque::instance().trouverCompte(iban);
    if (!c) return false;

    QFile fichier(cheminFichier);
    if (!fichier.open(QIODevice::WriteOnly | QIODevice::Text)) return false;

    QTextStream out(&fichier);
    out << "Date;Type;Montant;Solde apres;Description;Categorie\n";
    for (const auto& t : c->getHistorique(1000)) {
        out << t.date.toString("yyyy-MM-dd HH:mm") << ";"
            << t.type << ";"
            << QString::number(t.montant, 'f', 2) << ";"
            << QString::number(t.soldeApres, 'f', 2) << ";"
            << t.description << ";"
            << categorieVersTexte(t.categorie) << "\n";
    }
    fichier.close();
    return true;
}

int CompteController::demanderPret(int clientId, const QString& iban, double montant,
                                    double tauxAnnuel, int dureeMois) {
    Pret p(-1, clientId, iban, montant, tauxAnnuel, dureeMois);
    int id = DataManager::instance().creerPret(p);
    if (id > 0) {
        p.setId(id);
        Banque::instance().ajouterPret(p);
    }
    return id;
}

bool CompteController::validerPret(int pretId) {
    Pret* p = Banque::instance().trouverPret(pretId);
    if (!p) return false;
    p->setStatut(StatutPret::VALIDE);
    DataManager::instance().mettreAJourStatutPret(pretId, StatutPret::VALIDE);

    // Credite le compte du montant du pret valide
    CompteBancaire* c = Banque::instance().trouverCompte(p->getCompteIban());
    if (c) {
        c->deposer(p->getMontant(), "Deblocage pret #" + QString::number(pretId));
        synchroniserTransaction(c);
    }
    return true;
}

bool CompteController::refuserPret(int pretId) {
    Pret* p = Banque::instance().trouverPret(pretId);
    if (!p) return false;
    p->setStatut(StatutPret::REFUSE);
    DataManager::instance().mettreAJourStatutPret(pretId, StatutPret::REFUSE);
    return true;
}
