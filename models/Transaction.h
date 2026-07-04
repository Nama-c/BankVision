#pragma once
#include <QString>
#include <QDateTime>

// Categories de depenses utilisees pour les statistiques (camembert)
enum class CategorieDepense {
    ALIMENTATION,
    LOGEMENT,
    TRANSPORT,
    LOISIRS,
    SANTE,
    AUTRE
};

QString categorieVersTexte(CategorieDepense c);

struct Transaction {
    int          id = -1;
    QString      compteIban;
    QDateTime    date;
    QString      type;          // "depot", "retrait", "virement_emis", "virement_recu"
    double       montant = 0.0;
    double       soldeApres = 0.0;
    QString      description;
    CategorieDepense categorie = CategorieDepense::AUTRE;
};
