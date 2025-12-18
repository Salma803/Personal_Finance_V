# Structure de l'Interface Utilisateur - FinanceApp

Ce document décrit la structure de l'interface utilisateur créée pour matérialiser visuellement toutes les fonctionnalités métier.

---

## 📐 Architecture UI Globale

L'application utilise une **fenêtre principale (`MainWindow.ui`)** avec un **QTabWidget central** organisant 5 onglets :

1. **Dashboard** - Vue d'ensemble
2. **Comptes** - Gestion des comptes
3. **Opérations** - Gestion des revenus et dépenses
4. **Catégories** - Gestion des catégories hiérarchiques
5. **Budgets** - Gestion des budgets mensuels

---

## 🟦 1. Dashboard (`tabDashboard`)

### Objectif
Vue globale de la situation financière de l'utilisateur.

### Composants UI
- **QLabel `labelSoldeTotal`** : Affiche le solde total de tous les comptes
- **QLabel `labelRevenusMois`** : Affiche le total des revenus du mois en cours
- **QLabel `labelDepensesMois`** : Affiche le total des dépenses du mois en cours
- **QTableView `tableViewRecentOperations`** : Affiche les dernières opérations (tous comptes confondus)

### Widgets associés
- `QGroupBox` pour organiser les statistiques
- Layouts horizontaux pour aligner les statistiques

**Note** : Ces valeurs sont calculées dynamiquement depuis les modèles métier (pas de stockage).

---

## 🟩 2. Comptes (`tabAccounts`)

### Objectif
Visualiser et gérer les comptes de l'utilisateur avec leurs opérations.

### Structure
L'onglet est divisé en deux panneaux :

#### Panneau gauche - Liste des comptes
- **QTableView `tableViewAccounts`** : Liste de tous les comptes
  - Colonnes : Nom, Type, Solde (calculé dynamiquement)
- **QPushButton `pushButtonAddAccount`** : Ajouter un compte
- **QPushButton `pushButtonDeleteAccount`** : Supprimer le compte sélectionné
- **QPushButton `pushButtonViewAccountDetails`** : Voir les détails du compte
- **QPushButton `pushButtonTransfer`** : Transférer vers un autre compte (ouvre `TransferDialog`)

#### Panneau droit - Détails du compte
- **QGroupBox `groupBoxAccountInfo`** : Informations du compte sélectionné
  - `labelAccountName` : Nom du compte
  - `labelAccountType` : Type (Courant/Épargne)
  - `labelAccountBalance` : Solde courant (calculé dynamiquement)
- **QGroupBox `groupBoxAccountOperations`** : Opérations du compte
  - **QTableView `tableViewAccountOperations`** : Liste des opérations du compte sélectionné

**Note** : Le solde affiché est calculé dynamiquement via `Compte::mettreAJourSolde()` (revenus - dépenses + transferts entrants - transferts sortants).

---

## 🔁 Transferts - Dialog (`TransferDialog.ui`)

### Objectif
Dialog pour créer un transfert entre deux comptes.

### Composants UI
- **QComboBox `comboBoxSourceAccount`** : Sélection du compte source (débité)
- **QComboBox `comboBoxDestinationAccount`** : Sélection du compte destination (crédité)
- **QDoubleSpinBox `doubleSpinBoxAmount`** : Montant du transfert (min: 0.01, max: 999999.99, suffix: " €")
- **QDateEdit `dateEditTransfer`** : Date du transfert (avec calendrier popup)
- **QDialogButtonBox `buttonBox`** : Boutons OK/Cancel

### Accès
Ce dialog est accessible depuis l'onglet Comptes via le bouton "Transférer vers un autre compte".

**Note** : Les transferts sont pris en compte dans le calcul du solde des comptes.

---

## 🟥 3. Opérations (`tabOperations`)

### Objectif
Gérer les revenus, dépenses et opérations récurrentes.

### Composants UI
- **QLineEdit `lineEditFilterOperations`** : Filtre de recherche
- **QPushButton `pushButtonFilterOperations`** : Appliquer le filtre
- **QTableView `tableViewOperations`** : Tableau de toutes les opérations
  - Tri activé
  - Sélection par ligne
  - Couleurs alternées
- **QPushButton `pushButtonAddIncome`** : Ajouter un revenu (ouvre `AddIncomeDialog`)
- **QPushButton `pushButtonAddExpense`** : Ajouter une dépense (ouvre `AddExpenseDialog`)
- **QPushButton `pushButtonEditOperation`** : Modifier l'opération sélectionnée
- **QPushButton `pushButtonDeleteOperation`** : Supprimer l'opération sélectionnée
- **QGroupBox `groupBoxOperationDetails`** : Détails de l'opération sélectionnée
  - Nom, Date, Montant, Type, Catégorie

---

## 🔁 AddExpenseDialog (`AddExpenseDialog.ui`)

### Objectif
Dialog pour ajouter une dépense (normale ou récurrente).

### Composants UI
- **QLineEdit `lineEditName`** : Nom de la dépense
- **QDoubleSpinBox `doubleSpinBoxAmount`** : Montant (min: 0.01, suffix: " €")
- **QDateEdit `dateEditExpense`** : Date de la dépense (avec calendrier)
- **QComboBox `comboBoxAccount`** : Sélection du compte (obligatoire)
- **QComboBox `comboBoxCategory`** : Sélection de la catégorie (obligatoire pour les dépenses)
- **QCheckBox `checkBoxRecurring`** : Opération récurrente
- **QComboBox `comboBoxFrequency`** : Fréquence (Mensuelle/Trimestrielle/Annuelle)
  - **Activé uniquement si `checkBoxRecurring` est coché**
- **QSpinBox `spinBoxDay`** : Jour du mois (1-31)
  - **Activé uniquement si `checkBoxRecurring` est coché**
- **QDialogButtonBox `buttonBox`** : Boutons OK/Cancel

### Logique
- Si récurrente : L'opération est ajoutée à `recurring_operations`
- Sinon : L'opération est ajoutée à `operations`

---

## 🔁 AddIncomeDialog (`AddIncomeDialog.ui`)

### Objectif
Dialog pour ajouter un revenu (normal ou récurrent).

### Composants UI
- **QLineEdit `lineEditName`** : Nom du revenu
- **QDoubleSpinBox `doubleSpinBoxAmount`** : Montant (min: 0.01, suffix: " €")
- **QDateEdit `dateEditIncome`** : Date du revenu (avec calendrier)
- **QComboBox `comboBoxAccount`** : Sélection du compte (obligatoire)
- **QComboBox `comboBoxCategory`** : Sélection de la catégorie (optionnelle pour les revenus)
- **QLineEdit `lineEditProvenance`** : Provenance du revenu (ex: "Salaire", "Freelance")
- **QCheckBox `checkBoxRecurring`** : Opération récurrente
- **QComboBox `comboBoxFrequency`** : Fréquence (Mensuelle/Trimestrielle/Annuelle)
  - **Activé uniquement si `checkBoxRecurring` est coché**
- **QSpinBox `spinBoxDay`** : Jour du mois (1-31)
  - **Activé uniquement si `checkBoxRecurring` est coché**
- **QDialogButtonBox `buttonBox`** : Boutons OK/Cancel

### Logique
- Si récurrente : L'opération est ajoutée à `recurring_operations`
- Sinon : L'opération est ajoutée à `operations`

---

## 🏷️ 4. Catégories (`tabCategories`)

### Objectif
Visualiser et gérer les catégories et sous-catégories (hiérarchie parent/enfant).

### Composants UI
- **QTreeView `treeViewCategories`** : Vue hiérarchique des catégories
  - Catégories par défaut (user_id = NULL, non supprimables)
  - Catégories personnalisées (user_id = NOT NULL, supprimables)
  - Sous-catégories (relation parent/enfant)
- **QPushButton `pushButtonAddCategory`** : Ajouter une catégorie personnalisée
- **QPushButton `pushButtonAddSubCategory`** : Ajouter une sous-catégorie (nécessite une catégorie parente sélectionnée)
- **QPushButton `pushButtonDeleteCategory`** : Supprimer la catégorie sélectionnée
  - **Désactivé** si catégorie par défaut (user_id = NULL)

### Hiérarchie
- Les catégories peuvent avoir des enfants (sous-catégories)
- La relation parent/enfant est gérée via `parent_id` dans la table `categories`

---

## 📊 5. Budgets (`tabBudgets`)

### Objectif
Gérer les budgets mensuels par catégorie.

### Composants UI
- **QLabel `labelBudgetsMonth`** : Affiche le mois et l'année courants (ex: "Janvier 2025")
- **QTableView `tableViewBudgets`** : Tableau des budgets
  - Colonnes :
    - Catégorie
    - Budget mensuel
    - Dépenses du mois
    - Reste (budget - dépenses)
- **QDoubleSpinBox `doubleSpinBoxBudgetAmount`** : Définir/modifier le budget mensuel
  - Min: 0, Max: 999999.99, Suffix: " €", Décimales: 2
- **QPushButton `pushButtonSetBudget`** : Définir le budget pour la catégorie sélectionnée

### Logique
- Un budget est unique par (catégorie, mois, année)
- Le budget est réinitialisé automatiquement chaque mois
- Le reste = budget - dépenses du mois pour cette catégorie
- Alertes visuelles en cas de dépassement (à implémenter dans le code C++)

---

## 🔗 Connexion UI ↔ Logique Métier

### Modèles Qt Utilisés

#### Dashboard
- `OperationTableModel` pour `tableViewRecentOperations`

#### Comptes
- `CompteListModel` ou modèle de table personnalisé pour `tableViewAccounts`
- `OperationTableModel` pour `tableViewAccountOperations`

#### Opérations
- `OperationTableModel` avec `QSortFilterProxyModel` pour `tableViewOperations`

#### Catégories
- Modèle hiérarchique (QStandardItemModel ou modèle personnalisé) pour `treeViewCategories`

#### Budgets
- Modèle de table personnalisé pour `tableViewBudgets`

### Repositories Utilisés

Toutes les opérations CRUD utilisent les repositories existants :
- `CompteRepository` : Gestion des comptes
- `OperationRepository` : Gestion des opérations
- `TransfertRepository` : Gestion des transferts
- `CategoryRepository` : Gestion des catégories
- `BudgetRepository` : Gestion des budgets
- `RecurringOperationRepository` : Gestion des opérations récurrentes
- `UserRepository` : Récupération de l'utilisateur par défaut

### Principe MVC Respecté

- ❌ **Aucune requête SQL dans les widgets**
- ❌ **Aucune logique métier dans l'UI**
- ✅ **L'UI délègue aux repositories via le contrôleur (MainWindow)**
- ✅ **Les modèles Qt adaptent les données métier pour l'affichage**

---

## 📄 Fichiers UI Créés

1. **ui/MainWindow.ui** - Fenêtre principale avec QTabWidget et 5 onglets
2. **ui/TransferDialog.ui** - Dialog pour les transferts entre comptes
3. **ui/AddExpenseDialog.ui** - Dialog pour ajouter une dépense (avec support récurrent)
4. **ui/AddIncomeDialog.ui** - Dialog pour ajouter un revenu (avec support récurrent)

---

## ✅ Validation

Tous les fichiers UI :
- ✅ Sont en XML Qt Designer (format .ui)
- ✅ Ont été ajoutés au CMakeLists.txt
- ✅ Utilisent des `objectName` explicites
- ✅ Matérialisent visuellement toutes les fonctionnalités métier
- ✅ Respectent l'architecture MVC (pas de SQL, pas de logique métier)

---

## 🎯 Prochaines Étapes (Code C++)

Pour connecter l'UI à la logique :

1. **MainWindow.cpp** : Connecter les signaux/slots des nouveaux widgets
2. **Créer les classes Dialog** :
   - `TransferDialog` (header + cpp)
   - `AddExpenseDialog` (header + cpp)
   - `AddIncomeDialog` (header + cpp)
3. **Créer les modèles Qt manquants** :
   - Modèle hiérarchique pour `treeViewCategories`
   - Modèle de table pour `tableViewBudgets`
   - Modèle de table pour `tableViewAccounts`
4. **Implémenter les calculs dynamiques** :
   - Solde total (Dashboard)
   - Revenus/dépenses du mois (Dashboard)
   - Solde des comptes (Comptes)
   - Reste du budget (Budgets)

---

## 📝 Notes Techniques

### Opérations Récurrentes
- Les champs de fréquence sont désactivés par défaut dans les dialogs
- Ils doivent être activés via un slot `connect(checkBoxRecurring, &QCheckBox::toggled, ...)`
- Exemple : `comboBoxFrequency->setEnabled(checkBoxRecurring->isChecked())`

### Catégories Hiérarchiques
- Le `QTreeView` nécessite un modèle hiérarchique (QStandardItemModel ou modèle personnalisé)
- Les catégories par défaut (user_id = NULL) ne doivent pas être supprimables
- Vérifier dans le code C++ avant de permettre la suppression

### Budgets
- Le budget est unique par (catégorie, mois, année) → contrainte UNIQUE en base
- Utiliser `BudgetRepository::insertOrUpdate()` pour gérer cela

