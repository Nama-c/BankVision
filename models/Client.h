#pragma once
#include <QString>
#include <QVector>

class Client {
public:
    Client() = default;
    Client(int id, const QString& nom, const QString& prenom,
           const QString& email, const QString& telephone,
           const QString& login, const QString& motDePasseHash);

    int      getId()        const { return id; }
    QString  getNom()       const { return nom; }
    QString  getPrenom()    const { return prenom; }
    QString  getNomComplet() const { return prenom + " " + nom; }
    QString  getEmail()     const { return email; }
    QString  getTelephone() const { return telephone; }
    QString  getLogin()     const { return login; }
    QString  getMotDePasseHash() const { return motDePasseHash; }
    bool     estAdmin()     const { return admin; }

    void setId(int v) { id = v; }
    void setAdmin(bool v) { admin = v; }

    QVector<QString> getComptesIban() const { return comptesIban; }
    void ajouterCompte(const QString& iban) { comptesIban.append(iban); }

private:
    int      id = -1;
    QString  nom;
    QString  prenom;
    QString  email;
    QString  telephone;
    QString  login;
    QString  motDePasseHash;
    bool     admin = false;
    QVector<QString> comptesIban;
};
