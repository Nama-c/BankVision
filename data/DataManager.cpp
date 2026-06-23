#include "DataManager.h"

DataManager& DataManager::instance() {
    static DataManager instance;
    return instance;
}

bool DataManager::initialiser(const QString& chemin) {
    // temporaire
    return true;
}