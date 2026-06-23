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

    QVBoxLayout *layout = new QVBoxLayout(this);

    QLabel *titre = new QLabel("Connexion");
    QLineEdit *email = new QLineEdit();
    QLineEdit *motDePasse = new QLineEdit();
    QPushButton *btnConnexion = new QPushButton("Se connecter");

    email->setPlaceholderText("Email");
    motDePasse->setPlaceholderText("Mot de passe");
    motDePasse->setEchoMode(QLineEdit::Password);

    layout->addWidget(titre);
    layout->addWidget(email);
    layout->addWidget(motDePasse);
    layout->addWidget(btnConnexion);

    setLayout(layout);
}