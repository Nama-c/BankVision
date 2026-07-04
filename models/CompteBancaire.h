#pragma once
#include <QString>
#include <QVector>
#include <QDateTime>
#include <QPair>
#include "Transaction.h"

enum class TypeCompte { COURANT, EPARGNE, PROFESSIONNEL };
enum class StatutCompte { ACTIF, BLOQUE, FERME };

QString typeCompteVersTexte(TypeCompte t);
TypeCompte texteVersTypeCompte(const QString& s);

class CompteBancaire {
public:
    CompteBancaire() = default;
    CompteBancaire(const QString& iban, int clientId, TypeCompte type,
                   double soldeInitial = 0.0);

    // Operations
    bool deposer(double montant, const QString& desc = "",
                 CategorieDepense cat = CategorieDepense::AUTRE);
    bool retirer(double montant, const QString& desc = "",
                 CategorieDepense cat = CategorieDepense::AUTRE);
    bool virer(CompteBancaire& dest, double montant, const QString& desc = "");

    // Accesseurs
    double        getSolde()   const { return solde; }
    QString       getIBAN()    const { return iban; }
    int           getClientId() const { return clientId; }
    TypeCompte    getType()    const { return type; }
    StatutCompte  getStatut()  const { return statut; }
    void          setStatut(StatutCompte s) { statut = s; }
    void          setSolde(double s) { solde = s; }

    QVector<Transaction> getHistorique(int n = 30) const;
    void ajouterTransactionExistante(const Transaction& t) { historique.append(t); }

    // Statistiques
    double getSoldeMoyen(int jours = 30) const;
    QVector<double> getSoldesMensuels(int mois = 12) const;
    double getDepenseMax() const;
    double getTauxEpargne() const; // (recettes - depenses) / recettes sur la periode
    QVector<QPair<CategorieDepense, double>> getRepartitionDepenses() const;

private:
    QString      iban;
    int          clientId = -1;
    double       solde = 0.0;
    TypeCompte   type = TypeCompte::COURANT;
    StatutCompte statut = StatutCompte::ACTIF;
    QVector<Transaction> historique;

    void enregistrerTransaction(const QString& t, double m, const QString& d,
                                 CategorieDepense cat);
};
