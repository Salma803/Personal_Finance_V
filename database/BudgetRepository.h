/**
 * @file BudgetRepository.h
 * @brief Repository pour la gestion des budgets en base de données
 * @author FinanceApp Team
 * @date 2025
 */

#ifndef BUDGETREPOSITORY_H
#define BUDGETREPOSITORY_H

#include <QList>
#include <QUuid>

class Budget;
class Categorie;

/**
 * @class BudgetRepository
 * @brief Gère la persistance des budgets dans la base de données
 * 
 * Pattern Repository (DAO) pour les budgets mensuels par catégorie.
 */
class BudgetRepository {
public:
    /**
     * @brief Constructeur
     */
    BudgetRepository();

    /**
     * @brief Insère ou met à jour un budget en base de données
     * @param budget Le budget à insérer/mettre à jour
     * @return true si l'opération réussit, false sinon
     */
    bool insertOrUpdate(Budget* budget);

    /**
     * @brief Supprime un budget de la base de données
     * @param id L'identifiant du budget à supprimer
     * @return true si la suppression réussit, false sinon
     */
    bool remove(const QUuid& id);

    /**
     * @brief Récupère un budget pour une catégorie, un mois et une année
     * @param categorieId L'identifiant de la catégorie
     * @param mois Le mois (1-12)
     * @param annee L'année
     * @return Pointeur vers le budget, ou nullptr si non trouvé
     */
    Budget* findByCategorieAndMonth(const QUuid& categorieId, int mois, int annee);

    /**
     * @brief Récupère tous les budgets pour un mois et une année
     * @param mois Le mois (1-12)
     * @param annee L'année
     * @return Liste des budgets
     */
    QList<Budget*> findByMonth(int mois, int annee);
};

#endif // BUDGETREPOSITORY_H

