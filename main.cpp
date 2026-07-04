#include <QApplication>
#include <QFile>
#include <QDir>
#include "views/FenetreConnexion.h"
#include "data/DataManager.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("BankVision");
    app.setOrganizationName("BankVision");

    // Charger la feuille de style
    QFile styleFile(":/styles/style.qss");
    if (styleFile.open(QIODevice::ReadOnly)) {
        app.setStyleSheet(styleFile.readAll());
        styleFile.close();
    }

    // Initialiser la base de donnees (creee dans <repertoire de l'executable>/data/banque.db)
    QString cheminBase = QDir(QCoreApplication::applicationDirPath()).filePath("data/banque.db");
    if (!DataManager::instance().initialiser(cheminBase)) {
        return 1;
    }

    // Afficher la fenetre de connexion
    FenetreConnexion connexion;
    connexion.show();

    return app.exec();
}
