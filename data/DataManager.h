#pragma once
#include <QSqlDatabase>
#include <QString>
#include <QVector>
#include "../models/Client.h"
#include "../models/CompteBancaire.h"
#include "../models/Pret.h"

// Singleton d'acces aux donnees (SQLite via QtSql)
class DataManager {
public:
    static DataManager& instance();

    bool initialiser(const QString& cheminBase);
    bool estInitialise() const { return initialise; }

    // Chargement
    QVector<Client>         chargerClients();
    QVector<CompteBancaire> chargerComptes();
    QVector<Pret>           chargerPrets();
    QVector<Transaction>    chargerTransactions(const QString& iban);

    // Authentification
    QString getMotDePasseHash(const QString& login);
    int     getClientIdParLogin(const QString& login);
    bool    estAdmin(const QString& login);

    // Ecriture
    int  creerClient(const Client& c);
    bool creerCompte(const CompteBancaire& c);
    int  creerPret(const Pret& p);
    bool mettreAJourStatutPret(int pretId, StatutPret statut);
    bool mettreAJourSoldeCompte(const QString& iban, double nouveauSolde);
    bool enregistrerTransaction(const Transaction& t);

    // Verrouillage de compte (anti brute-force)
    int  getEssaisEchoues(const QString& login);
    void incrementerEssaisEchoues(const QString& login);
    void reinitialiserEssaisEchoues(const QString& login);
    QDateTime getVerrouilleJusqua(const QString& login);
    void definirVerrouillage(const QString& login, const QDateTime& jusqua);

private:
    DataManager() = default;
    void creerTables();
    void inserationDonneesDemo();

    QSqlDatabase db;
    bool initialise = false;
};
