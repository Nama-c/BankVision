#include "Pret.h"
#include <cmath>

QString statutPretVersTexte(StatutPret s) {
    switch (s) {
        case StatutPret::VALIDE: return "Valide";
        case StatutPret::REFUSE: return "Refuse";
        default:                 return "En attente";
    }
}

Pret::Pret(int id, int clientId, const QString& compteIban,
           double montant, double tauxAnnuelPourcent, int dureeMois)
    : id(id), clientId(clientId), compteIban(compteIban),
      montant(montant), tauxAnnuelPourcent(tauxAnnuelPourcent), dureeMois(dureeMois)
{
    dateDemande = QDateTime::currentDateTime();
}

double Pret::calculerMensualite() const {
    if (dureeMois <= 0) return 0.0;
    double tauxMensuel = (tauxAnnuelPourcent / 100.0) / 12.0;
    if (tauxMensuel <= 0.0) return montant / dureeMois;

    double facteur = std::pow(1.0 + tauxMensuel, dureeMois);
    return montant * (tauxMensuel * facteur) / (facteur - 1.0);
}

double Pret::calculerCoutTotal() const {
    return calculerMensualite() * dureeMois;
}
