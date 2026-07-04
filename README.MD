BankVision 💳

BankVision est une application desktop de gestion de portefeuilles électroniques (Wallet Management) développée en C++ avec le framework Qt et connectée à une base de données PostgreSQL.

Le projet a pour objectif de permettre la gestion complète de comptes wallets ainsi que le suivi des transactions financières de manière simple, sécurisée et efficace.

⸻

🚀 Fonctionnalités

Gestion des Wallets

* Création d’un wallet
* Consultation des informations d’un wallet
* Modification des informations d’un wallet
* Suppression d’un wallet

Chaque wallet contient :

* Nom du titulaire
* Prénom du titulaire
* Téléphone (unique)
* Code de sécurité
* Solde

⸻

Gestion des Transactions

* Effectuer un dépôt
* Effectuer un retrait
* Historique des transactions
* Affichage du type de transaction :
    * Dépôt
    * Retrait

Chaque transaction contient :

* Code de transaction
* Montant
* Date et heure
* Type

⸻

⚙️ Règles de Validation

Le système applique plusieurs règles :

* Le numéro de téléphone est obligatoire et unique
* Le nom et prénom sont obligatoires
* Le solde initial doit être positif ou nul
* Le code du wallet est obligatoire
* Un retrait ne peut pas dépasser le solde disponible

⸻

🛠️ Technologies utilisées

* C++17
* Qt 6
* Qt Widgets
* Qt SQL Module
* PostgreSQL
* CMake

⸻

📂 Architecture du projet

BankVision/
│── main.cpp
│── CMakeLists.txt
│
├── models/
│   ├── Wallet.h
│   ├── Wallet.cpp
│   ├── Transaction.h
│   ├── Transaction.cpp
│
├── views/
│   ├── FenetreConnexion.h
│   ├── FenetreConnexion.cpp
│   ├── FenetreTableauBord.h
│   ├── FenetreTableauBord.cpp
│
├── database/
│   ├── DatabaseManager.h
│   ├── DatabaseManager.cpp
│
└── resources/

⸻

🔌 Installation

Prérequis

Installer :

* Qt 6
* PostgreSQL
* CMake
* Compilateur C++ compatible (GCC / Clang / MSVC)

⸻

Compilation

mkdir build
cd build
cmake ..
make

⸻

Exécution

./BankVision

⸻

🗄️ Base de données

Le projet utilise PostgreSQL avec une structure simple :

Table Wallet

Champ	Type
id	SERIAL
nom	VARCHAR
prenom	VARCHAR
telephone	VARCHAR UNIQUE
code	VARCHAR
solde	DECIMAL

Table Transaction

Champ	Type
id	SERIAL
wallet_id	INTEGER
montant	DECIMAL
dateHeure	TIMESTAMP
type	VARCHAR

⸻

🎯 Objectif pédagogique

Ce projet a été conçu dans le cadre d’un apprentissage en :

* Programmation orientée objet
* Développement desktop avec Qt
* Connexion base de données
* Architecture MVC
* Gestion d’événements graphiques

⸻

👨‍💻 Auteur

Développé par Chris-code dans le cadre de ses projets académiques et personnels.

Projet orienté vers l’apprentissage du développement logiciel, de la gestion de bases de données et de la conception d’applications financières.