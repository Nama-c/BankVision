#include "CompteBancaire.h"
#include <QMap>
#include <algorithm>

QString typeCompteVersTexte(TypeCompte t) {
    switch (t) {
        case TypeCompte::COURANT:       return "Courant";
        case TypeCompte::EPARGNE:       return "Epargne";
        case TypeCompte::PROFESSIONNEL: return "Professionnel";
    }
    return "Courant";
}

TypeCompte texteVersTypeCompte(const QString& s) {
    if (s.compare("Epargne", Qt::CaseInsensitive) == 0) return TypeCompte::EPARGNE;
    if (s.compare("Professionnel", Qt::CaseInsensitive) == 0) return TypeCompte::PROFESSIONNEL;
    return TypeCompte::COURANT;
}

CompteBancaire::CompteBancaire(const QString& iban, int clientId, TypeCompte type,
                               double soldeInitial)
    : iban(iban), clientId(clientId), solde(soldeInitial), type(type)
{
}

void CompteBancaire::enregistrerTransaction(const QString& t, double m, const QString& d,
                                             CategorieDepense cat) {
    Transaction tr;
    tr.compteIban = iban;
    tr.date = QDateTime::currentDateTime();
    tr.type = t;
    tr.montant = m;
    tr.soldeApres = solde;
    tr.description = d;
    tr.categorie = cat;
    historique.append(tr);
}

bool CompteBancaire::deposer(double montant, const QString& desc, CategorieDepense cat) {
    if (montant <= 0 || statut != StatutCompte::ACTIF) return false;
    solde += montant;
    enregistrerTransaction("depot", montant, desc, cat);
    return true;
}

bool CompteBancaire::retirer(double montant, const QString& desc, CategorieDepense cat) {
    if (montant <= 0 || statut != StatutCompte::ACTIF) return false;
    if (montant > solde) return false; // solde insuffisant
    solde -= montant;
    enregistrerTransaction("retrait", montant, desc, cat);
    return true;
}

bool CompteBancaire::virer(CompteBancaire& dest, double montant, const QString& desc) {
    if (montant <= 0 || statut != StatutCompte::ACTIF) return false;
    if (montant > solde) return false;
    if (dest.statut != StatutCompte::ACTIF) return false;

    solde -= montant;
    enregistrerTransaction("virement_emis", montant, desc, CategorieDepense::AUTRE);

    dest.solde += montant;
    dest.enregistrerTransaction("virement_recu", montant, desc, CategorieDepense::AUTRE);
    return true;
}

QVector<Transaction> CompteBancaire::getHistorique(int n) const {
    QVector<Transaction> res = historique;
    std::sort(res.begin(), res.end(), [](const Transaction& a, const Transaction& b) {
        return a.date > b.date;
    });
    if (res.size() > n) res.resize(n);
    return res;
}

double CompteBancaire::getSoldeMoyen(int jours) const {
    QDateTime limite = QDateTime::currentDateTime().addDays(-jours);
    double total = 0.0;
    int count = 0;
    for (const auto& t : historique) {
        if (t.date >= limite) {
            total += t.soldeApres;
            count++;
        }
    }
    return count > 0 ? total / count : solde;
}

QVector<double> CompteBancaire::getSoldesMensuels(int mois) const {
    QVector<double> res(mois, solde);
    QDateTime maintenant = QDateTime::currentDateTime();
    double soldeCourant = solde;

    // Reconstruire une approximation en remontant chronologiquement
    QVector<Transaction> triees = historique;
    std::sort(triees.begin(), triees.end(), [](const Transaction& a, const Transaction& b) {
        return a.date > b.date;
    });

    for (int m = 0; m < mois; ++m) {
        QDateTime bordure = maintenant.addMonths(-m);
        double s = soldeCourant;
        for (const auto& t : triees) {
            if (t.date > bordure) {
                if (t.type == "depot" || t.type == "virement_recu") s -= t.montant;
                else if (t.type == "retrait" || t.type == "virement_emis") s += t.montant;
            }
        }
        res[mois - 1 - m] = s;
    }
    return res;
}

double CompteBancaire::getDepenseMax() const {
    double maxD = 0.0;
    for (const auto& t : historique) {
        if (t.type == "retrait" || t.type == "virement_emis") {
            maxD = std::max(maxD, t.montant);
        }
    }
    return maxD;
}

double CompteBancaire::getTauxEpargne() const {
    double recettes = 0.0, depenses = 0.0;
    for (const auto& t : historique) {
        if (t.type == "depot" || t.type == "virement_recu") recettes += t.montant;
        else if (t.type == "retrait" || t.type == "virement_emis") depenses += t.montant;
    }
    if (recettes <= 0.0) return 0.0;
    return (recettes - depenses) / recettes * 100.0;
}

QVector<QPair<CategorieDepense, double>> CompteBancaire::getRepartitionDepenses() const {
    QMap<CategorieDepense, double> parCat;
    for (const auto& t : historique) {
        if (t.type == "retrait" || t.type == "virement_emis") {
            parCat[t.categorie] += t.montant;
        }
    }
    QVector<QPair<CategorieDepense, double>> res;
    for (auto it = parCat.constBegin(); it != parCat.constEnd(); ++it) {
        res.append(qMakePair(it.key(), it.value()));
    }
    return res;
}
