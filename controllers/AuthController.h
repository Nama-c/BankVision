#pragma once
#include <QString>
#include <QDateTime>

// Gere la connexion, le nombre d'essais et le verrouillage temporaire
class AuthController {
public:
    static const int MAX_ESSAIS = 3;
    static const int DUREE_VERROUILLAGE_MINUTES = 5;

    enum class Resultat { SUCCES, IDENTIFIANTS_INVALIDES, COMPTE_VERROUILLE };

    static Resultat seConnecter(const QString& login, const QString& motDePasseClair,
                                 int* essaisRestants = nullptr,
                                 QDateTime* verrouilleJusqua = nullptr);

    static QString hasherMotDePasse(const QString& motDePasseClair);
};
