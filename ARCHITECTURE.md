# Architecture FinanceApp - Justification Technique

## 🎯 Vue d'ensemble

FinanceApp implémente une architecture **MVC stricte** avec séparation claire des responsabilités, conforme aux exigences d'un projet universitaire de Génie Logiciel niveau 3.

---

## 📐 Architecture MVC

### 1. Modèle Métier (`model_metier/`)

**Rôle** : Représente les concepts métier de l'application (Compte, Operation, etc.)

**Caractéristiques** :
- ❌ **Aucune dépendance Qt** - Classes C++ pures
- ❌ **Aucune logique d'affichage**
- ✅ Logique métier uniquement (calcul de solde, gestion des opérations)

**Classes principales** :
- `Compte` (abstraite) → `CompteCourant`, `CompteEpargne`
- `Operation` (abstraite) → `Revenu`, `Depense`
- `Categorie`, `Budget`, `Transfert`, `Utilisateur`

**Traduction UML → C++** :
- Association UML → pointeurs/references C++
- Héritage UML → héritage C++
- Agrégation → QList<*>

---

### 2. Couche de Persistance (`database/`)

**Rôle** : Gère l'accès aux données SQLite

#### DatabaseManager (Singleton)
- Ouvre la connexion SQLite
- Crée le schéma de base de données
- Gère le cycle de vie de la connexion

**Traduction UML → SQLite** :
- Classes abstraites → champ `type` (CHECK constraint)
  - Ex: `Compte` → champ `type IN ('CompteCourant', 'CompteEpargne')`
  - Ex: `Operation` → champ `type IN ('Revenu', 'Depense')`
- Relations UML → clés étrangères
  - Ex: `Operation.compte` → `compte_id` (FK vers `comptes`)
  - Ex: `Operation.categorie` → `categorie_id` (FK vers `categories`)
- Agrégations → FK avec CASCADE ou SET NULL

#### Repositories (Pattern DAO)
- `OperationRepository` : INSERT, UPDATE, DELETE, SELECT pour les opérations
- `CompteRepository` : INSERT, UPDATE, DELETE, SELECT pour les comptes

**Responsabilités** :
- ✅ Accès aux données
- ❌ Aucune logique métier
- ❌ Aucune dépendance vers Qt Widgets

---

### 3. Modèles Qt (`qt_models/`)

**Rôle** : Adapter le modèle métier pour l'affichage dans les vues Qt

#### QAbstractItemModel
- `OperationTableModel` (hérite de `QAbstractTableModel`)
  - Contient `QList<Operation*>`
  - Implémente `rowCount`, `columnCount`, `data`, `setData`, `flags`
  - Supporte l'édition in-place

- `CompteListModel` (hérite de `QAbstractListModel`)
  - Contient `QList<Compte*>`
  - Implémente les rôles personnalisés (NomRole, SoldeRole, IdRole)

**Pourquoi QAbstractItemModel ?**
1. **Séparation vue/modèle** : Le modèle ne connaît pas la vue
2. **Réutilisabilité** : Un modèle peut être utilisé par plusieurs vues
3. **Délégation** : La vue demande les données au modèle (pas de copie)
4. **Filtrage** : Compatible avec `QSortFilterProxyModel`

**Différence avec le modèle métier** :
- Modèle métier : logique métier, pas de dépendance Qt
- Modèle Qt : adaptation pour affichage, dépendance Qt Core uniquement

---

### 4. Vue/Contrôleur (`ui/`)

**Rôle** : Interface utilisateur et coordination

#### MainWindow (Contrôleur)
- Coordonne l'interaction entre :
  - Les modèles Qt (OperationTableModel, CompteListModel)
  - Les repositories (persistance)
  - Les vues (QTableView, QListView)

**Responsabilités** :
- ✅ Gestion des événements utilisateur (clics, sélections)
- ✅ Validation des entrées utilisateur
- ✅ Orchestration des opérations (créer/modifier/supprimer)
- ❌ Aucune logique métier
- ❌ Aucune requête SQL directe

**Vues utilisées** :
- `QTableView` : Affichage des opérations (via OperationTableModel)
- `QListView` : Affichage des comptes (via CompteListModel)
- `QSortFilterProxyModel` : Filtrage des opérations

---

## 🔄 Flux de données

### Création d'une opération

```
Utilisateur clique "Nouvelle Opération"
    ↓
MainWindow::onCreerOperation()
    ↓
1. Demande les informations (QInputDialog)
2. Crée un objet Revenu/Depense (modèle métier)
3. Compte::ajouterOperation() → met à jour le solde (logique métier)
4. OperationTableModel::addOperation() → ajoute à la vue
5. OperationRepository::insert() → sauvegarde en DB
```

### Affichage des opérations

```
1. DatabaseManager ouvre SQLite
2. OperationRepository::findAll() → charge depuis DB
3. OperationTableModel::setOperations() → met à jour le modèle
4. QTableView demande les données via data()
5. QSortFilterProxyModel filtre si nécessaire
```

---

## ✅ Respect des contraintes

### ❌ Interdictions respectées

1. **Pas de SQL dans l'UI** ✅
   - Toutes les requêtes SQL sont dans les repositories

2. **Pas de logique métier dans les vues** ✅
   - La logique est dans le modèle métier (ex: `Compte::mettreAJourSolde()`)

3. **Pas d'héritage Qt dans le modèle métier** ✅
   - Les classes métier n'héritent pas de QObject ou autres classes Qt

4. **Pas de tout-en-un MainWindow** ✅
   - MainWindow délègue aux repositories et modèles

### ✅ Exigences respectées

1. **Architecture MVC stricte** ✅
   - Séparation claire : Modèle, Vue, Contrôleur

2. **QAbstractItemModel obligatoire** ✅
   - OperationTableModel et CompteListModel héritent de QAbstractItemModel

3. **SQLite pour la persistance** ✅
   - DatabaseManager gère SQLite
   - Repositories font les requêtes

4. **Documentation Doxygen** ✅
   - Tous les fichiers .h documentés

---

## 🎤 Points à défendre à l'oral

### 1. Séparation MVC

**Question** : "Comment garantissez-vous la séparation MVC ?"

**Réponse** :
- Modèle métier : Aucune dépendance Qt, logique pure
- Vue : QTableView/QListView, affichage uniquement
- Contrôleur : MainWindow coordonne, pas de logique métier
- Validation : Les classes métier sont testables indépendamment de Qt

### 2. Rôle des QAbstractItemModel

**Question** : "Pourquoi utiliser QAbstractItemModel au lieu de passer directement le modèle métier ?"

**Réponse** :
- **Délégation** : La vue demande les données, pas de copie (efficace)
- **Découplage** : Le modèle métier ne dépend pas de Qt
- **Réutilisabilité** : Un modèle peut servir plusieurs vues
- **Fonctionnalités Qt** : Tri, filtrage (QSortFilterProxyModel), édition in-place

### 3. Traduction UML → SQLite

**Question** : "Comment traduisez-vous les classes abstraites UML en SQLite ?"

**Réponse** :
- Classes abstraites → Table avec champ `type` + CHECK constraint
  - Ex: `Operation` abstraite → table `operations` avec `type IN ('Revenu', 'Depense')`
- Relations UML → Clés étrangères
  - Ex: `Operation.compte` → `compte_id` FK
- Héritage UML → Polymorphisme en C++, discrimination par type en SQL

### 4. Choix d'architecture

**Question** : "Pourquoi avoir une couche Repository en plus du DatabaseManager ?"

**Réponse** :
- **Séparation des responsabilités** : DatabaseManager = connexion, Repository = opérations CRUD
- **Testabilité** : Les repositories peuvent être mockés
- **Évolutivité** : Facile de changer de base de données (interface Repository)
- **Réutilisabilité** : Même logique d'accès aux données depuis plusieurs endroits

---

## 📊 Schéma de l'architecture

```
┌─────────────────────────────────────────────────────────┐
│                    MainWindow (UI/Controller)           │
│  - Coordonne l'interaction                              │
│  - Gère les événements utilisateur                      │
└──────────────┬──────────────────────────┬───────────────┘
               │                          │
               │                          │
    ┌──────────▼──────────┐    ┌─────────▼──────────┐
    │ OperationTableModel │    │ CompteListModel    │
    │ (QAbstractTableModel)│    │ (QAbstractListModel)│
    └──────────┬──────────┘    └─────────┬──────────┘
               │                          │
               │                          │
    ┌──────────▼──────────┐    ┌─────────▼──────────┐
    │   Operation (Métier)│    │   Compte (Métier)  │
    │   Revenu, Depense   │    │   CompteCourant    │
    │                     │    │   CompteEpargne    │
    └──────────┬──────────┘    └─────────┬──────────┘
               │                          │
               │                          │
    ┌──────────▼──────────────────────────▼──────────┐
    │        OperationRepository                     │
    │        CompteRepository                        │
    └──────────┬─────────────────────────────────────┘
               │
               │
    ┌──────────▼──────────┐
    │  DatabaseManager    │
    │     (Singleton)     │
    └──────────┬──────────┘
               │
               │
    ┌──────────▼──────────┐
    │      SQLite DB      │
    └─────────────────────┘
```

---

## 🔍 Justifications techniques

### Pourquoi Singleton pour DatabaseManager ?
- Une seule connexion à la base de données
- Garantit l'initialisation avant utilisation
- Facilite l'accès global sans passer par des paramètres

### Pourquoi pas de smart pointers ?
- Les objets sont gérés par Qt (parent/child) ou par les repositories
- Dans un vrai projet, on pourrait utiliser `std::unique_ptr` ou `QScopedPointer`

### Pourquoi QList<Operation*> et non QList<Operation> ?
- Polymorphisme : On stocke des pointeurs vers Revenu/Depense
- Performance : Évite les copies
- Partage : Plusieurs références possibles (modèle Qt + compte)

---

## 📝 Conclusion

L'architecture respecte strictement les principes MVC :
- **Modèle métier** : Pur, testable, réutilisable
- **Vue** : Affichage uniquement, pas de logique
- **Contrôleur** : Coordination, orchestration
- **Persistance** : Couche dédiée (repositories)
- **Adaptation Qt** : Modèles Qt séparés du modèle métier

Cette architecture permet :
- ✅ Maintenabilité
- ✅ Testabilité
- ✅ Évolutivité
- ✅ Séparation des responsabilités


