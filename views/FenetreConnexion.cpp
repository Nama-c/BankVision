#include "FenetreConnexion.h"
#include "../controllers/AuthController.h"
#include <QMessageBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QLineEdit>
#include <QPushButton>
#include <QFrame>
#include <QPixmap>
#include <QIcon>

FenetreConnexion::FenetreConnexion(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
}

void FenetreConnexion::setupUI()
{
    setWindowTitle("Connexion - BankVision");
    resize(1200, 700);

    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(0,0,0,0);

    /*
     * LEFT PANEL
     */

    QFrame *leftPanel = new QFrame;
    leftPanel->setObjectName("leftPanel");

    QVBoxLayout *leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setContentsMargins(60, 50, 60, 50);
    leftLayout->setSpacing(20);

    QLabel *logo = new QLabel;
    logo->setPixmap(
            QPixmap(":/images/logo.png").scaled(
                50,
                50,
                Qt::KeepAspectRatio,
                Qt::SmoothTransformation
            )
        );
        logo->setFixedSize(60,60);
        logo->setAlignment(Qt::AlignLeft);

    QLabel *title = new QLabel("Bienvenue 👋");
    title->setObjectName("title");

    QLabel *subtitle = new QLabel(
        "Connectez-vous à votre espace\npour continuer.");
    subtitle->setObjectName("subtitle");

    emailInput = new QLineEdit;
    emailInput->setPlaceholderText("Email");
    emailInput->setStyleSheet(
        "QLineEdit {"
        "color: #111827;"
        "background-color: #ffffff;"
        "border: 1px solid #d1d5db;"
        "padding: 8px 10px;"
        "border-radius: 6px;"
        "}"
    );

    passwordInput = new QLineEdit;
    passwordInput->setPlaceholderText("Mot de passe");
    passwordInput->setEchoMode(QLineEdit::Password);
    passwordInput->setStyleSheet(
        "QLineEdit {"
        "color: #111827;"
        "background-color: #ffffff;"
        "border: 1px solid #d1d5db;"
        "padding: 8px 10px;"
        "border-radius: 6px;"
        "}"
    );

    loginButton = new QPushButton("Se connecter");
    loginButton->setStyleSheet(
        "QPushButton {"
        "background-color: #1c3b6c;"
        "color: white;"
        "border: none;"
        "padding: 10px 16px;"
        "border-radius: 8px;"
        "}"
        "QPushButton:hover {"
        "background-color: #1B3A6B;"
        "}"
    );

    leftLayout->addWidget(logo);
    leftLayout->addSpacing(40);
    leftLayout->addWidget(title);
    leftLayout->addWidget(subtitle);
    leftLayout->addSpacing(30);
    leftLayout->addWidget(emailInput);
    leftLayout->addWidget(passwordInput);
    leftLayout->addWidget(loginButton);
    leftLayout->addStretch();

    /*
     * RIGHT PANEL
     */

    RightPanel *rightPanel = new RightPanel;
    rightPanel->setObjectName("rightPanel");

    QVBoxLayout *rightLayout = new QVBoxLayout(rightPanel);
    rightLayout->setAlignment(Qt::AlignCenter);

   

    QLabel *securityText =
        new QLabel("Votre sécurité, notre priorité");
    securityText->setObjectName("securityTitle");
    securityText->setAlignment(Qt::AlignCenter);

    rightLayout->addWidget(securityText);

    mainLayout->addWidget(leftPanel, 1);
    mainLayout->addWidget(rightPanel, 1);

    connect(loginButton, &QPushButton::clicked, this, [this]()
    {
        AuthController auth;

        if(auth.connecter(emailInput->text(),
                        passwordInput->text()))
        {
            QMessageBox::information(
                this,
                "Connexion",
                "Connexion réussie !");
        }
        else
        {
            QMessageBox::warning(
                this,
                "Erreur",
                "Email ou mot de passe incorrect.");
        }
    });
}