#include "Banque.h"
#include "../data/DataManager.h"

Banque& Banque::instance() {
    static Banque b;
    return b;
}

void Banque::chargerDepuisBase() {
    clients.clear();
    comptes.clear();
    prets.clear();

    for (const auto& c : DataManager::instance().chargerClients()) {
        clients.insert(c.getId(), c);
    }
    for (const auto& c : DataManager::instance().chargerComptes()) {
        comptes.insert(c.getIBAN(), c);
    }
    for (const auto& p : DataManager::instance().chargerPrets()) {
        prets.insert(p.getId(), p);
    }
    // rattacher l'historique des transactions a chaque compte
    for (auto it = comptes.begin(); it != comptes.end(); ++it) {
        for (const auto& t : DataManager::instance().chargerTransactions(it.key())) {
            it.value().ajouterTransactionExistante(t);
        }
    }
}

Client* Banque::trouverClientParLogin(const QString& login) {
    for (auto it = clients.begin(); it != clients.end(); ++it) {
        if (it.value().getLogin() == login) return &it.value();
    }
    return nullptr;
}

Client* Banque::trouverClientParId(int id) {
    auto it = clients.find(id);
    return it != clients.end() ? &it.value() : nullptr;
}

CompteBancaire* Banque::trouverCompte(const QString& iban) {
    auto it = comptes.find(iban);
    return it != comptes.end() ? &it.value() : nullptr;
}

QVector<CompteBancaire*> Banque::comptesDuClient(int clientId) {
    QVector<CompteBancaire*> res;
    for (auto it = comptes.begin(); it != comptes.end(); ++it) {
        if (it.value().getClientId() == clientId) res.append(&it.value());
    }
    return res;
}

QVector<Pret> Banque::getPretsEnAttente() const {
    QVector<Pret> res;
    for (const auto& p : prets) {
        if (p.getStatut() == StatutPret::EN_ATTENTE) res.append(p);
    }
    return res;
}

Pret* Banque::trouverPret(int id) {
    auto it = prets.find(id);
    return it != prets.end() ? &it.value() : nullptr;
}

void Banque::ajouterClient(const Client& c) { clients.insert(c.getId(), c); }
void Banque::ajouterCompte(const CompteBancaire& c) { comptes.insert(c.getIBAN(), c); }
void Banque::ajouterPret(const Pret& p) { prets.insert(p.getId(), p); }
