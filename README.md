# BankVision — Interface Graphique de Gestion Bancaire

Application de bureau C++/Qt permettant de gérer des comptes bancaires,
effectuer des opérations financières et visualiser des statistiques en
temps réel. Projet complet basé sur le cahier des charges du cours
« C++ et les Bibliothèques Graphiques ».

## Prérequis

- CMake ≥ 3.16
- Qt 6 (modules **Widgets**, **Sql**, **Charts**, **PrintSupport**)
- Un compilateur C++17 (GCC, Clang ou MSVC)
- Le pilote SQLite pour Qt Sql (`QSQLITE`, fourni de base avec Qt)

## Compilation

```bash
mkdir build && cd build
cmake .. -DCMAKE_PREFIX_PATH=/chemin/vers/Qt6
cmake --build . --parallel
```

## Exécution

```bash
./BankVision        # Linux/macOS
BankVision.exe       # Windows
```

Au premier lancement, la base SQLite `data/banque.db` est créée
automatiquement à côté de l'exécutable, avec deux comptes de démonstration :

| Rôle   | Identifiant | Mot de passe | Comptes créés                          |
|--------|-------------|---------------|-----------------------------------------|
| Client | `demo`      | `demo1234`    | Compte courant (150 000) + épargne (500 000) |
| Admin  | `admin`     | `admin1234`   | Accès au module Administration          |

## Fonctionnalités implémentées

- **Authentification** : hachage SHA-256 (`QCryptographicHash`), verrouillage
  temporaire après 3 essais infructueux, interface bleu nuit avec animation
  de chargement.
- **Gestion des comptes** : création (courant / épargne / professionnel),
  solde en temps réel avec indicateur coloré (rouge < 0, vert > objectif),
  historique des 30 dernières transactions triées, export CSV.
- **Opérations bancaires** : dépôt (confirmation animée), retrait (vérification
  de solde), virement interne/externe en 2 étapes (saisie puis confirmation),
  demande de prêt avec simulation de mensualités (formule d'amortissement
  standard).
- **Tableaux de bord & statistiques** : courbe d'évolution du solde sur 12
  mois dessinée avec `QPainter`, camembert de répartition des dépenses par
  catégorie (`QtCharts`), histogramme recettes/dépenses, indicateurs clés
  (solde moyen, dépense max, taux d'épargne).
- **Administration** : liste des clients et de leurs comptes, validation ou
  refus des demandes de prêt en attente (le prêt validé crédite automatiquement
  le compte du client).

## Architecture

```
BankVision/
├── CMakeLists.txt
├── main.cpp
├── models/          # Client, CompteBancaire, Transaction, Pret, Banque (cache mémoire)
├── views/            # Fenêtres Qt Widgets + widgets/ (GraphiqueSolde, CamembertDepenses, IndicateurSolde)
├── controllers/       # AuthController, CompteController, StatController
├── data/              # DataManager (SQLite via QtSql) + banque.db (générée)
└── resources/         # style.qss, resources.qrc, images/
```

`DataManager` est le seul point d'accès à la base SQLite ; `Banque` est un
cache en mémoire chargé au démarrage et synchronisé à chaque opération.
Les contrôleurs orchestrent modèle + persistance et sont appelés depuis les
vues, qui ne contiennent aucune logique métier.

## Notes

- Génération de rapport PDF mensuel (module Administration, bonus) : peut être
  ajoutée facilement via `QPrinter` + `QPainter` en s'appuyant sur les données
  déjà exposées par `StatController` — le module `PrintSupport` est déjà lié
  dans `CMakeLists.txt` pour cet usage.
- Les montants sont affichés en FCFA ; changez le suffixe dans les widgets si
  vous visez une autre devise.
