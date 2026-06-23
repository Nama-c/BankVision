#include "DataManager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

DataManager::DataManager() {}

DataManager& DataManager::instance() {
    static DataManager instance;
    return instance;
}

bool DataManager::initialiser(const QString& chemin) {
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(chemin);

    if (!db.open()) {
        qDebug() << "Erreur DB :" << db.lastError().text();
        return false;
    }

    qDebug() << "Base connectée.";

    QSqlQuery query;

    query.exec(
        "CREATE TABLE IF NOT EXISTS utilisateurs ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "nom TEXT NOT NULL,"
        "email TEXT UNIQUE NOT NULL,"
        "motdepasse TEXT NOT NULL)"
    );

    query.exec(
        "CREATE TABLE IF NOT EXISTS transactions ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "montant REAL NOT NULL,"
        "type TEXT NOT NULL,"
        "dateHeure TEXT NOT NULL)"
    );

    return true;
}

QSqlDatabase& DataManager::database() {
    return db;
}