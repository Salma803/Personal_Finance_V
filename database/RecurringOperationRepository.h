/**
 * @file RecurringOperationRepository.h
 * @brief Repository pour la gestion des opérations récurrentes en base de données
 * @author FinanceApp Team
 * @date 2025
 */

#ifndef RECURRINGOPERATIONREPOSITORY_H
#define RECURRINGOPERATIONREPOSITORY_H

#include <QList>
#include <QUuid>

class Depense;
class Revenu;
class Compte;
class Categorie;

/**
 * @class RecurringOperationRepository
 * @brief Gère la persistance des opérations récurrentes dans la base de données
 * 
 * Pattern Repository (DAO) pour les opérations récurrentes.
 * Permet de définir des opérations qui seront générées automatiquement.
 */
class RecurringOperationRepository {
public:
    /**
     * @brief Constructeur
     */
    RecurringOperationRepository();

    /**
     * @brief Insère une opération récurrente en base de données
     * @param operation L'opération récurrente (Depense ou Revenu avec estRecurrente = true)
     * @param jour Le jour du mois où l'opération doit être générée (1-31)
     * @return true si l'insertion réussit, false sinon
     */
    bool insert(Depense* depense, int jour);
    bool insert(Revenu* revenu, int jour);

    /**
     * @brief Supprime une opération récurrente de la base de données
     * @param id L'identifiant de l'opération récurrente
     * @return true si la suppression réussit, false sinon
     */
    bool remove(const QUuid& id);

    /**
     * @brief Génère les opérations récurrentes pour le mois en cours
     * @return Liste des opérations générées
     */
    QList<Depense*> generateRecurringExpenses();
    QList<Revenu*> generateRecurringIncomes();
};

#endif // RECURRINGOPERATIONREPOSITORY_H

