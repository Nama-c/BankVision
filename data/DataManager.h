#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include <QString>
#include <QSqlDatabase>

class DataManager {
private:
    QSqlDatabase db;
    DataManager();

public:
    static DataManager& instance();
    bool initialiser(const QString& chemin);
    QSqlDatabase& database();
};

#endif