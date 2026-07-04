#include "DataManager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QCryptographicHash>
#include <QDir>
#include <QFileInfo>
#include <QDebug>

DataManager& DataManager::instance() {
    static DataManager dm;
    return dm;
}

bool DataManager::initialiser(const QString& cheminBase) {
    QFileInfo fi(cheminBase);
    QDir().mkpath(fi.absolutePath());

    bool baseExistaitDeja = QFile::exists(cheminBase);

    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(cheminBase);

    if (!db.open()) {
        qWarning() << "Impossible d'ouvrir la base:" << db.lastError().text();
        return false;
    }

    creerTables();
    if (!baseExistaitDeja) {
        inserationDonneesDemo();
    }

    initialise = true;
    return true;
}

void DataManager::creerTables() {
    QSqlQuery q;
    q.exec(R"(
        CREATE TABLE IF NOT EXISTS clients (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            nom TEXT NOT NULL,
            prenom TEXT NOT NULL,
            email TEXT,
            telephone TEXT,
            login TEXT UNIQUE NOT NULL,
            mot_de_passe_hash TEXT NOT NULL,
            admin INTEGER DEFAULT 0,
            essais_echoues INTEGER DEFAULT 0,
            verrouille_jusqua TEXT
        )
    )");

    q.exec(R"(
        CREATE TABLE IF NOT EXISTS comptes (
            iban TEXT PRIMARY KEY,
            client_id INTEGER NOT NULL,
            type TEXT NOT NULL,
            solde REAL DEFAULT 0,
            statut TEXT DEFAULT 'ACTIF',
            FOREIGN KEY(client_id) REFERENCES clients(id)
        )
    )");

    q.exec(R"(
        CREATE TABLE IF NOT EXISTS transactions (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            compte_iban TEXT NOT NULL,
            date TEXT NOT NULL,
            type TEXT NOT NULL,
            montant REAL NOT NULL,
            solde_apres REAL NOT NULL,
            description TEXT,
            categorie TEXT DEFAULT 'AUTRE',
            FOREIGN KEY(compte_iban) REFERENCES comptes(iban)
        )
    )");

    q.exec(R"(
        CREATE TABLE IF NOT EXISTS prets (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            client_id INTEGER NOT NULL,
            compte_iban TEXT NOT NULL,
            montant REAL NOT NULL,
            taux_annuel REAL NOT NULL,
            duree_mois INTEGER NOT NULL,
            statut TEXT DEFAULT 'EN_ATTENTE',
            date_demande TEXT NOT NULL,
            FOREIGN KEY(client_id) REFERENCES clients(id)
        )
    )");
}

void DataManager::inserationDonneesDemo() {
    // Client demo : login "demo" / mot de passe "demo1234"
    QString hash = QCryptographicHash::hash("demo1234", QCryptographicHash::Sha256).toHex();
    Client demo(-1, "Diallo", "Awa", "awa.diallo@example.com", "+221770000000",
                "demo", hash);
    int idDemo = creerClient(demo);

    QString hashAdmin = QCryptographicHash::hash("admin1234", QCryptographicHash::Sha256).toHex();
    QSqlQuery q;
    q.prepare("INSERT INTO clients (nom, prenom, email, telephone, login, mot_de_passe_hash, admin) "
              "VALUES (?, ?, ?, ?, ?, ?, 1)");
    q.addBindValue("Ndiaye");
    q.addBindValue("Cheikh");
    q.addBindValue("admin@bankvision.local");
    q.addBindValue("+221770000001");
    q.addBindValue("admin");
    q.addBindValue(hashAdmin);
    q.exec();

    CompteBancaire compteCourant("SN08" + QString::number(1000000 + idDemo), idDemo,
                                  TypeCompte::COURANT, 150000.0);
    creerCompte(compteCourant);

    CompteBancaire compteEpargne("SN08" + QString::number(2000000 + idDemo), idDemo,
                                  TypeCompte::EPARGNE, 500000.0);
    creerCompte(compteEpargne);
}

QVector<Client> DataManager::chargerClients() {
    QVector<Client> res;
    QSqlQuery q("SELECT id, nom, prenom, email, telephone, login, mot_de_passe_hash, admin FROM clients");
    while (q.next()) {
        Client c(q.value(0).toInt(), q.value(1).toString(), q.value(2).toString(),
                  q.value(3).toString(), q.value(4).toString(), q.value(5).toString(),
                  q.value(6).toString());
        c.setAdmin(q.value(7).toInt() == 1);
        res.append(c);
    }
    return res;
}

QVector<CompteBancaire> DataManager::chargerComptes() {
    QVector<CompteBancaire> res;
    QSqlQuery q("SELECT iban, client_id, type, solde, statut FROM comptes");
    while (q.next()) {
        CompteBancaire c(q.value(0).toString(), q.value(1).toInt(),
                          texteVersTypeCompte(q.value(2).toString()),
                          q.value(3).toDouble());
        QString statut = q.value(4).toString();
        if (statut == "BLOQUE") c.setStatut(StatutCompte::BLOQUE);
        else if (statut == "FERME") c.setStatut(StatutCompte::FERME);
        res.append(c);
    }
    return res;
}

QVector<Pret> DataManager::chargerPrets() {
    QVector<Pret> res;
    QSqlQuery q("SELECT id, client_id, compte_iban, montant, taux_annuel, duree_mois, statut FROM prets");
    while (q.next()) {
        Pret p(q.value(0).toInt(), q.value(1).toInt(), q.value(2).toString(),
               q.value(3).toDouble(), q.value(4).toDouble(), q.value(5).toInt());
        QString statut = q.value(6).toString();
        if (statut == "VALIDE") p.setStatut(StatutPret::VALIDE);
        else if (statut == "REFUSE") p.setStatut(StatutPret::REFUSE);
        res.append(p);
    }
    return res;
}

QVector<Transaction> DataManager::chargerTransactions(const QString& iban) {
    QVector<Transaction> res;
    QSqlQuery q;
    q.prepare("SELECT id, compte_iban, date, type, montant, solde_apres, description, categorie "
              "FROM transactions WHERE compte_iban = ? ORDER BY date DESC");
    q.addBindValue(iban);
    q.exec();
    while (q.next()) {
        Transaction t;
        t.id = q.value(0).toInt();
        t.compteIban = q.value(1).toString();
        t.date = QDateTime::fromString(q.value(2).toString(), Qt::ISODate);
        t.type = q.value(3).toString();
        t.montant = q.value(4).toDouble();
        t.soldeApres = q.value(5).toDouble();
        t.description = q.value(6).toString();
        res.append(t);
    }
    return res;
}

QString DataManager::getMotDePasseHash(const QString& login) {
    QSqlQuery q;
    q.prepare("SELECT mot_de_passe_hash FROM clients WHERE login = ?");
    q.addBindValue(login);
    q.exec();
    if (q.next()) return q.value(0).toString();
    return QString();
}

int DataManager::getClientIdParLogin(const QString& login) {
    QSqlQuery q;
    q.prepare("SELECT id FROM clients WHERE login = ?");
    q.addBindValue(login);
    q.exec();
    if (q.next()) return q.value(0).toInt();
    return -1;
}

bool DataManager::estAdmin(const QString& login) {
    QSqlQuery q;
    q.prepare("SELECT admin FROM clients WHERE login = ?");
    q.addBindValue(login);
    q.exec();
    if (q.next()) return q.value(0).toInt() == 1;
    return false;
}

int DataManager::creerClient(const Client& c) {
    QSqlQuery q;
    q.prepare("INSERT INTO clients (nom, prenom, email, telephone, login, mot_de_passe_hash) "
              "VALUES (?, ?, ?, ?, ?, ?)");
    q.addBindValue(c.getNom());
    q.addBindValue(c.getPrenom());
    q.addBindValue(c.getEmail());
    q.addBindValue(c.getTelephone());
    q.addBindValue(c.getLogin());
    q.addBindValue(c.getMotDePasseHash());
    if (!q.exec()) {
        qWarning() << "creerClient:" << q.lastError().text();
        return -1;
    }
    return q.lastInsertId().toInt();
}

bool DataManager::creerCompte(const CompteBancaire& c) {
    QSqlQuery q;
    q.prepare("INSERT INTO comptes (iban, client_id, type, solde, statut) VALUES (?, ?, ?, ?, ?)");
    q.addBindValue(c.getIBAN());
    q.addBindValue(c.getClientId());
    q.addBindValue(typeCompteVersTexte(c.getType()));
    q.addBindValue(c.getSolde());
    q.addBindValue("ACTIF");
    if (!q.exec()) {
        qWarning() << "creerCompte:" << q.lastError().text();
        return false;
    }
    return true;
}

int DataManager::creerPret(const Pret& p) {
    QSqlQuery q;
    q.prepare("INSERT INTO prets (client_id, compte_iban, montant, taux_annuel, duree_mois, statut, date_demande) "
              "VALUES (?, ?, ?, ?, ?, 'EN_ATTENTE', ?)");
    q.addBindValue(p.getClientId());
    q.addBindValue(p.getCompteIban());
    q.addBindValue(p.getMontant());
    q.addBindValue(p.getTauxAnnuel());
    q.addBindValue(p.getDureeMois());
    q.addBindValue(QDateTime::currentDateTime().toString(Qt::ISODate));
    if (!q.exec()) {
        qWarning() << "creerPret:" << q.lastError().text();
        return -1;
    }
    return q.lastInsertId().toInt();
}

bool DataManager::mettreAJourStatutPret(int pretId, StatutPret statut) {
    QSqlQuery q;
    q.prepare("UPDATE prets SET statut = ? WHERE id = ?");
    q.addBindValue(statutPretVersTexte(statut).toUpper().replace(" ", "_"));
    q.addBindValue(pretId);
    return q.exec();
}

bool DataManager::mettreAJourSoldeCompte(const QString& iban, double nouveauSolde) {
    QSqlQuery q;
    q.prepare("UPDATE comptes SET solde = ? WHERE iban = ?");
    q.addBindValue(nouveauSolde);
    q.addBindValue(iban);
    return q.exec();
}

bool DataManager::enregistrerTransaction(const Transaction& t) {
    QSqlQuery q;
    q.prepare("INSERT INTO transactions (compte_iban, date, type, montant, solde_apres, description, categorie) "
              "VALUES (?, ?, ?, ?, ?, ?, ?)");
    q.addBindValue(t.compteIban);
    q.addBindValue(t.date.toString(Qt::ISODate));
    q.addBindValue(t.type);
    q.addBindValue(t.montant);
    q.addBindValue(t.soldeApres);
    q.addBindValue(t.description);
    q.addBindValue(categorieVersTexte(t.categorie));
    return q.exec();
}

int DataManager::getEssaisEchoues(const QString& login) {
    QSqlQuery q;
    q.prepare("SELECT essais_echoues FROM clients WHERE login = ?");
    q.addBindValue(login);
    q.exec();
    if (q.next()) return q.value(0).toInt();
    return 0;
}

void DataManager::incrementerEssaisEchoues(const QString& login) {
    QSqlQuery q;
    q.prepare("UPDATE clients SET essais_echoues = essais_echoues + 1 WHERE login = ?");
    q.addBindValue(login);
    q.exec();
}

void DataManager::reinitialiserEssaisEchoues(const QString& login) {
    QSqlQuery q;
    q.prepare("UPDATE clients SET essais_echoues = 0, verrouille_jusqua = NULL WHERE login = ?");
    q.addBindValue(login);
    q.exec();
}

QDateTime DataManager::getVerrouilleJusqua(const QString& login) {
    QSqlQuery q;
    q.prepare("SELECT verrouille_jusqua FROM clients WHERE login = ?");
    q.addBindValue(login);
    q.exec();
    if (q.next() && !q.value(0).isNull()) {
        return QDateTime::fromString(q.value(0).toString(), Qt::ISODate);
    }
    return QDateTime();
}

void DataManager::definirVerrouillage(const QString& login, const QDateTime& jusqua) {
    QSqlQuery q;
    q.prepare("UPDATE clients SET verrouille_jusqua = ? WHERE login = ?");
    q.addBindValue(jusqua.toString(Qt::ISODate));
    q.addBindValue(login);
    q.exec();
}
