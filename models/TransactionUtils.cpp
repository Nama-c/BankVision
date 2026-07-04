#include "Transaction.h"

QString categorieVersTexte(CategorieDepense c) {
    switch (c) {
        case CategorieDepense::ALIMENTATION: return "Alimentation";
        case CategorieDepense::LOGEMENT:     return "Logement";
        case CategorieDepense::TRANSPORT:    return "Transport";
        case CategorieDepense::LOISIRS:      return "Loisirs";
        case CategorieDepense::SANTE:        return "Sante";
        default:                             return "Autre";
    }
}
