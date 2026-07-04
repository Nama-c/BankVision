#pragma once
#include <QWidget>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QPropertyAnimation>

// Ecran de connexion : login / mot de passe, fond bleu nuit, logo, animation
class FenetreConnexion : public QWidget {
    Q_OBJECT
public:
    explicit FenetreConnexion(QWidget* parent = nullptr);

private slots:
    void tenterConnexion();

private:
    void construireInterface();
    void afficherErreur(const QString& message);
    void lancerAnimationChargement();

    QLineEdit*   champLogin;
    QLineEdit*   champMotDePasse;
    QPushButton* boutonConnexion;
    QLabel*      labelErreur;
    QLabel*      labelChargement;
    QPropertyAnimation* animationChargement = nullptr;
};
