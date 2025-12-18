# Document d'Adaptations - FinanceApp

Ce document décrit les adaptations apportées au projet existant pour répondre aux nouvelles exigences, **sans recréer** l'architecture existante.

---

## ✅ Adaptations Réalisées

### 1. Gestion Utilisateur

#### DatabaseManager
- ✅ **Adaptation** : Ajout de `initializeDefaultData()` qui :
  - Vérifie si un utilisateur existe
  - Crée un utilisateur par défaut si nécessaire
  - Crée automatiquement les catégories par défaut (user_id = NULL)

#### UserRepository (NOUVEAU)
- ✅ **Création** : Repository pour gérer les utilisateurs
  - `findDefault()` : Récupère l'utilisateur par défaut
  - `findById()` : Récupère un utilisateur par son ID
  - `insert()` : Insère un utilisateur

**Choix d'architecture** : Utilisateur minimal, pas d'écran de login. Un utilisateur par défaut créé automatiquement au premier lancement.

---

### 2. Adaptation des Comptes

#### Table `comptes`
- ✅ **Adaptation** : Retrait du champ `solde` (calculé dynamiquement)
  - Avant : `solde REAL NOT NULL DEFAULT 0`
  - Après : Le solde n'est plus dans la table
- ✅ **Ajout** : `utilisateur_id` (déjà présent, utilisé)

#### CompteRepository
- ✅ **Adaptation** : `insert()` et `update()` ne stockent plus le solde
- ✅ **Adaptation** : `findById()` et `findAll()` ne chargent plus le solde depuis la DB

#### Compte (modèle métier)
- ✅ **Déjà correct** : `mettreAJourSolde()` calcule le solde dynamiquement à partir :
  - Des revenus (crédit)
  - Des dépenses (débit)
  - Des transferts entrants (crédit)
  - Des transferts sortants (débit)

**Justification** : Le solde est une valeur calculée, pas une donnée persistée. Cela évite les incohérences et garantit que le solde est toujours à jour.

---

### 3. Transferts Entre Comptes

#### Table `transferts`
- ✅ **Déjà existante** : Table créée avec les bonnes clés étrangères

#### TransfertRepository (NOUVEAU)
- ✅ **Création** : Repository pour gérer les transferts
  - `insert()` : Insère un transfert
  - `remove()` : Supprime un transfert
  - `findByCompte()` : Récupère tous les transferts d'un compte
  - `findById()` : Récupère un transfert par son ID

#### Compte (modèle métier)
- ✅ **Déjà correct** : `ajouterTransfertSource()` et `ajouterTransfertDestination()` mettent à jour le solde

**Choix d'architecture** : Les transferts sont pris en compte dans le calcul du solde via `mettreAJourSolde()`.

---

### 4. Adaptation des Catégories

#### Table `categories`
- ✅ **Adaptation** : Ajout du champ `user_id` :
  - `user_id = NULL` → Catégorie par défaut (non supprimable)
  - `user_id = NOT NULL` → Catégorie personnalisée (liée à un utilisateur)

#### CategoryRepository (NOUVEAU)
- ✅ **Création** : Repository pour gérer les catégories
  - `insert()` : Insère une catégorie (par défaut si user = nullptr)
  - `remove()` : Supprime uniquement les catégories personnalisées
  - `findDefaultCategories()` : Récupère les catégories par défaut
  - `findByUser()` : Récupère les catégories personnalisées d'un utilisateur
  - `findAll()` : Récupère toutes les catégories (défaut + personnalisées)

#### DatabaseManager
- ✅ **Adaptation** : `initializeDefaultData()` crée les catégories par défaut :
  - Alimentation, Transport, Logement, Santé, Loisirs, Shopping, Factures, Autre, Salaire, Autres revenus

**Choix d'architecture** : Distinction claire entre catégories système (non modifiables) et catégories utilisateur (modifiables).

---

### 5. Opérations

#### Table `operations`
- ✅ **Adaptation** : Retrait des champs `est_recurrente` et `frequence`
  - Ces champs sont maintenant dans `recurring_operations`

#### OperationRepository
- ✅ **Adaptation** : `insert()` et `update()` ne gèrent plus les champs récurrents
- ✅ **Adaptation** : Vérification que les dépenses ont une catégorie (règle métier)
  - Si `Depense` sans catégorie → erreur

**Justification** : Les opérations récurrentes sont gérées dans une table séparée pour éviter la duplication.

---

### 6. Opérations Récurrentes

#### Table `recurring_operations` (NOUVELLE)
- ✅ **Création** : Table pour stocker les opérations récurrentes
  - Champs : `id`, `nom`, `montant`, `type`, `compte_id`, `categorie_id`, `frequence`, `jour`, `provenance`
  - `jour` : Jour du mois où l'opération doit être générée (1-31)

#### RecurringOperationRepository (NOUVEAU)
- ✅ **Création** : Repository pour gérer les opérations récurrentes
  - `insert(Depense*, int jour)` : Insère une dépense récurrente
  - `insert(Revenu*, int jour)` : Insère un revenu récurrent
  - `remove()` : Supprime une opération récurrente
  - `generateRecurringExpenses()` : Génère les dépenses récurrentes du mois
  - `generateRecurringIncomes()` : Génère les revenus récurrents du mois

**Note** : La génération automatique peut être déclenchée au démarrage ou via un trigger SQLite (à implémenter selon besoins).

---

### 7. Budgets

#### Table `budgets`
- ✅ **Adaptation** : Ajout du champ `montant`
  - Avant : Pas de montant stocké
  - Après : `montant REAL NOT NULL CHECK(montant >= 0)`

#### Budget (modèle métier)
- ✅ **Adaptation** : Ajout de `m_montant` et méthodes associées
  - `getMontant()` : Retourne le montant du budget
  - `setMontant()` : Définit le montant du budget

#### BudgetRepository (NOUVEAU)
- ✅ **Création** : Repository pour gérer les budgets
  - `insertOrUpdate()` : Insère ou met à jour un budget (gère l'unicité mois/année/catégorie)
  - `remove()` : Supprime un budget
  - `findByCategorieAndMonth()` : Récupère un budget pour une catégorie/mois/année
  - `findByMonth()` : Récupère tous les budgets d'un mois/année

**Choix d'architecture** : Un budget est unique par catégorie/mois/année (contrainte UNIQUE en base).

---

## 📋 Récapitulatif des Nouveaux Fichiers

### Repositories (DAO)
1. `database/UserRepository.h/cpp` - Gestion des utilisateurs
2. `database/CategoryRepository.h/cpp` - Gestion des catégories (défaut + personnalisées)
3. `database/TransfertRepository.h/cpp` - Gestion des transferts
4. `database/BudgetRepository.h/cpp` - Gestion des budgets
5. `database/RecurringOperationRepository.h/cpp` - Gestion des opérations récurrentes

---

## 🔄 Modifications des Fichiers Existants

### DatabaseManager
- ✅ Ajout de `createRecurringOperationTable()`
- ✅ Ajout de `initializeDefaultData()`
- ✅ Adaptation de `createCompteTable()` (retrait solde)
- ✅ Adaptation de `createCategorieTable()` (ajout user_id)
- ✅ Adaptation de `createOperationTable()` (retrait est_recurrente/frequence)
- ✅ Adaptation de `createBudgetTable()` (ajout montant)

### CompteRepository
- ✅ `insert()` : Retrait du solde
- ✅ `update()` : Retrait du solde
- ✅ `findById()` / `findAll()` : Ne chargent plus le solde

### OperationRepository
- ✅ `insert()` : Retrait est_recurrente/frequence, vérification catégorie pour dépenses
- ✅ `update()` : Retrait est_recurrente/frequence, vérification catégorie pour dépenses

### Budget
- ✅ Ajout de `m_montant` et méthodes associées

---

## ⚠️ Points d'Attention

### Migration de Base de Données
Si une base de données existante est utilisée, il faudra créer un script de migration pour :
1. Retirer le champ `solde` de la table `comptes`
2. Ajouter le champ `user_id` à la table `categories`
3. Retirer les champs `est_recurrente` et `frequence` de la table `operations`
4. Ajouter le champ `montant` à la table `budgets`
5. Créer la table `recurring_operations`

**Recommandation** : Supprimer l'ancienne base de données au premier lancement pour bénéficier du schéma complet.

### Utilisateur par Défaut
L'utilisateur par défaut est créé automatiquement au premier lancement. Pour l'utiliser dans les repositories, il faudra :
1. Récupérer l'utilisateur par défaut via `UserRepository::findDefault()`
2. Passer son ID aux méthodes nécessitant un `user_id`

---

## 📊 Architecture Respectée

### ✅ Contraintes Respectées

1. **Pas de SQL dans les widgets** ✅
   - Toutes les requêtes SQL sont dans les repositories

2. **Pas de solde stocké** ✅
   - Le solde est calculé dynamiquement via `Compte::mettreAJourSolde()`

3. **Pas de recréation de classes existantes** ✅
   - Toutes les modifications sont des adaptations/extensions

4. **Architecture MVC stricte** ✅
   - Modèle métier : Logique pure (calcul de solde)
   - Repositories : Accès aux données uniquement
   - Modèles Qt : Adaptation pour affichage
   - UI : Contrôleur MVC

5. **SQLite uniquement** ✅
   - Toutes les tables sont en SQLite

---

## 🎯 Prochaines Étapes Recommandées

1. **Adaptation de l'UI** :
   - Ajouter la sélection de catégorie dans les dialogues d'opérations
   - Ajouter l'option "récurrente" avec fréquence
   - Créer une page "Budgets" pour gérer les budgets mensuels

2. **Chargement complet des données** :
   - Adapter les repositories pour charger les relations (compte → opérations, catégorie → parent)
   - Implémenter le chargement complet des transferts avec leurs comptes

3. **Génération des opérations récurrentes** :
   - Implémenter la logique complète de génération
   - Vérifier que les opérations ne sont pas générées en double

4. **Calcul du budget restant** :
   - Ajouter une méthode pour calculer le budget restant (budget - dépenses du mois)
   - Alerter en cas de dépassement

---

## 📝 Notes Techniques

### Calcul du Solde
Le solde est calculé dynamiquement dans `Compte::mettreAJourSolde()` :
```cpp
solde = Σ revenus - Σ dépenses + Σ transferts_entrants - Σ transferts_sortants
```

### Catégories par Défaut
- `user_id = NULL` dans la base de données
- Créées au premier lancement via `DatabaseManager::initializeDefaultData()`
- Non supprimables (vérifié dans `CategoryRepository::remove()`)

### Opérations Récurrentes
- Stockées dans `recurring_operations`
- Générées en opérations normales via `RecurringOperationRepository::generateRecurringX()`
- Fréquence : Mensuelle, Trimestrielle, Annuelle

### Budgets
- Unique par (catégorie, mois, année)
- Utilisé pour suivre les dépenses mensuelles par catégorie
- Le montant restant = budget - dépenses du mois

---

## ✅ Validation

Toutes les adaptations respectent :
- ✅ L'architecture MVC existante
- ✅ Les contraintes d'architecture (pas de SQL dans l'UI, pas de solde stocké)
- ✅ Le diagramme UML (relations, héritage)
- ✅ Les bonnes pratiques (repositories, séparation des responsabilités)

