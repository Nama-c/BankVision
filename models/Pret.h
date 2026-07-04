#pragma once
#include <QString>
#include <QDateTime>

enum class StatutPret { EN_ATTENTE, VALIDE, REFUSE };

QString statutPretVersTexte(StatutPret s);

class Pret {
public:
    Pret() = default;
    Pret(int id, int clientId, const QString& compteIban,
         double montant, double tauxAnnuelPourcent, int dureeMois);

    int      getId()          const { return id; }
    int      getClientId()    const { return clientId; }
    QString  getCompteIban()  const { return compteIban; }
    double   getMontant()     const { return montant; }
    double   getTauxAnnuel()  const { return tauxAnnuelPourcent; }
    int      getDureeMois()   const { return dureeMois; }
    StatutPret getStatut()    const { return statut; }
    QDateTime  getDateDemande() const { return dateDemande; }

    void setId(int v) { id = v; }
    void setStatut(StatutPret s) { statut = s; }

    // Simulation de mensualite (amortissement constant, formule standard)
    double calculerMensualite() const;
    double calculerCoutTotal() const;

private:
    int        id = -1;
    int        clientId = -1;
    QString    compteIban;
    double     montant = 0.0;
    double     tauxAnnuelPourcent = 0.0;
    int        dureeMois = 12;
    StatutPret statut = StatutPret::EN_ATTENTE;
    QDateTime  dateDemande;
};
