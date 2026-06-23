#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include <QString>

class DataManager {
public:
    static DataManager& instance();
    bool initialiser(const QString& chemin);
};

#endif