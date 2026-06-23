#include "FenetreConnexion.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>

FenetreConnexion::FenetreConnexion(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("Connexion - BankVision");
    resize(400, 300);

    // --- Création des widgets ---
    QLabel *titre = new QLabel("Connexion");
    QLineEdit *email = new QLineEdit();
    QLineEdit *motDePasse = new QLineEdit();
    QPushButton *btnConnexion = new QPushButton("Se connecter");

    email->setPlaceholderText("Email");
    motDePasse->setPlaceholderText("Mot de passe");
    motDePasse->setEchoMode(QLineEdit::Password);

    // --- Noms d'objets (pour cibler dans le QSS) ---
    titre->setObjectName("titre");
    email->setObjectName("champSaisie");
    motDePasse->setObjectName("champSaisie");
    btnConnexion->setObjectName("btnConnexion");

    // --- Alignement du titre ---
    titre->setAlignment(Qt::AlignCenter);

    // --- Layout principal ---
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(40, 40, 40, 40); // marges autour du formulaire
    layout->setSpacing(15); // espace entre les widgets

    layout->addWidget(titre);
    layout->addSpacing(10);
    layout->addWidget(email);
    layout->addWidget(motDePasse);
    layout->addSpacing(10);
    layout->addWidget(btnConnexion);

    setLayout(layout);

    // --- Fond de la fenêtre ---
    setStyleSheet(R"(
        QWidget {
            background-color: #f4f6f9;
        }

        QLabel#titre {
            font-size: 24px;
            font-weight: bold;
            color: #2c3e50;
        }

        QLineEdit#champSaisie {
            padding: 10px;
            border: 1px solid #ccd1d9;
            border-radius: 8px;
            background-color: white;
            font-size: 14px;
            color: #2c3e50;
        }

        QLineEdit#champSaisie:focus {
            border: 1px solid #3498db;
        }

        QPushButton#btnConnexion {
            background-color: #3498db;
            color: white;
            border: none;
            border-radius: 8px;
            padding: 10px;
            font-size: 15px;
            font-weight: bold;
        }

        QPushButton#btnConnexion:hover {
            background-color: #2980b9;
        }

        QPushButton#btnConnexion:pressed {
            background-color: #1f6391;
        }
    )");
}