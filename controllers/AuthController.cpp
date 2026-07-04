#include "AuthController.h"
#include "../data/DataManager.h"
#include <QCryptographicHash>
#include <algorithm>

QString AuthController::hasherMotDePasse(const QString& motDePasseClair) {
    return QCryptographicHash::hash(motDePasseClair.toUtf8(), QCryptographicHash::Sha256).toHex();
}

AuthController::Resultat AuthController::seConnecter(const QString& login,
                                                       const QString& motDePasseClair,
                                                       int* essaisRestants,
                                                       QDateTime* verrouilleJusqua) {
    auto& dm = DataManager::instance();

    QDateTime verrou = dm.getVerrouilleJusqua(login);
    if (verrou.isValid() && verrou > QDateTime::currentDateTime()) {
        if (verrouilleJusqua) *verrouilleJusqua = verrou;
        return Resultat::COMPTE_VERROUILLE;
    }

    QString hashAttendu = dm.getMotDePasseHash(login);
    if (hashAttendu.isEmpty()) {
        return Resultat::IDENTIFIANTS_INVALIDES; // login inconnu -> meme message (securite)
    }

    QString hashSaisi = hasherMotDePasse(motDePasseClair);
    if (hashSaisi == hashAttendu) {
        dm.reinitialiserEssaisEchoues(login);
        return Resultat::SUCCES;
    }

    dm.incrementerEssaisEchoues(login);
    int essais = dm.getEssaisEchoues(login);
    if (essaisRestants) *essaisRestants = std::max(0, MAX_ESSAIS - essais);

    if (essais >= MAX_ESSAIS) {
        QDateTime jusqua = QDateTime::currentDateTime().addSecs(DUREE_VERROUILLAGE_MINUTES * 60);
        dm.definirVerrouillage(login, jusqua);
        if (verrouilleJusqua) *verrouilleJusqua = jusqua;
        return Resultat::COMPTE_VERROUILLE;
    }

    return Resultat::IDENTIFIANTS_INVALIDES;
}
