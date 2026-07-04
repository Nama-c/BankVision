#pragma once
#include <QString>
#include "../models/CompteBancaire.h"
#include "../models/Pret.h"

// Orchestre les operations bancaires : memoire (Banque) + persistance (DataManager)
class CompteController {
public:
    static bool deposer(const QString& iban, double montant, const QString& desc,
                         CategorieDepense cat = CategorieDepense::AUTRE);
    static bool retirer(const QString& iban, double montant, const QString& desc,
                         CategorieDepense cat = CategorieDepense::AUTRE);
    static bool virer(const QString& ibanSource, const QString& ibanDest,
                       double montant, const QString& desc);

    static QString genererNouvelIban();
    static bool creerCompte(int clientId, TypeCompte type, double soldeInitial);

    static bool exporterCsv(const QString& iban, const QString& cheminFichier);

    // Prets
    static int demanderPret(int clientId, const QString& iban, double montant,
                             double tauxAnnuel, int dureeMois);
    static bool validerPret(int pretId);
    static bool refuserPret(int pretId);
};
