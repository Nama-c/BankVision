#pragma once
#include <QMap>
#include <QVector>
#include "Client.h"
#include "CompteBancaire.h"
#include "Pret.h"

// Conteneur en memoire de l'etat "vivant" de la banque.
// Sert de cache synchronise avec la base SQLite via DataManager.
class Banque {
public:
    static Banque& instance();

    void chargerDepuisBase();

    // Clients
    QVector<Client> getClients() const { return clients.values().toVector(); }
    Client* trouverClientParLogin(const QString& login);
    Client* trouverClientParId(int id);

    // Comptes
    CompteBancaire* trouverCompte(const QString& iban);
    QVector<CompteBancaire*> comptesDuClient(int clientId);
    QVector<CompteBancaire> getTousLesComptes() const { return comptes.values().toVector(); }

    // Prets
    QVector<Pret> getPretsEnAttente() const;
    QVector<Pret> getTousLesPrets() const { return prets.values().toVector(); }
    Pret* trouverPret(int id);

    void ajouterClient(const Client& c);
    void ajouterCompte(const CompteBancaire& c);
    void ajouterPret(const Pret& p);

private:
    Banque() = default;
    QMap<int, Client>          clients;      // id -> Client
    QMap<QString, CompteBancaire> comptes;   // iban -> Compte
    QMap<int, Pret>             prets;       // id -> Pret
};
