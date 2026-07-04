#include "StatController.h"
#include "../models/Banque.h"

IndicateursCompte StatController::calculerIndicateurs(const QString& iban) {
    IndicateursCompte res;
    CompteBancaire* c = Banque::instance().trouverCompte(iban);
    if (!c) return res;

    res.soldeMoyen = c->getSoldeMoyen(30);
    res.depenseMax = c->getDepenseMax();
    res.tauxEpargne = c->getTauxEpargne();
    res.soldeActuel = c->getSolde();
    return res;
}

QVector<double> StatController::soldesMensuels(const QString& iban, int mois) {
    CompteBancaire* c = Banque::instance().trouverCompte(iban);
    if (!c) return QVector<double>(mois, 0.0);
    return c->getSoldesMensuels(mois);
}

QVector<QPair<CategorieDepense, double>> StatController::repartitionDepenses(const QString& iban) {
    CompteBancaire* c = Banque::instance().trouverCompte(iban);
    if (!c) return {};
    return c->getRepartitionDepenses();
}

QVector<QPair<QString, double>> StatController::recettesDepensesParMois(const QString& iban, int mois) {
    QVector<QPair<QString, double>> res;
    CompteBancaire* c = Banque::instance().trouverCompte(iban);
    if (!c) return res;

    QDateTime maintenant = QDateTime::currentDateTime();
    for (int m = mois - 1; m >= 0; --m) {
        QDateTime debut = maintenant.addMonths(-m - 1);
        QDateTime fin = maintenant.addMonths(-m);
        double recettes = 0.0, depenses = 0.0;
        for (const auto& t : c->getHistorique(100000)) {
            if (t.date >= debut && t.date < fin) {
                if (t.type == "depot" || t.type == "virement_recu") recettes += t.montant;
                else depenses += t.montant;
            }
        }
        res.append(qMakePair(debut.toString("MMM yy") + " (R)", recettes));
        res.append(qMakePair(debut.toString("MMM yy") + " (D)", depenses));
    }
    return res;
}
