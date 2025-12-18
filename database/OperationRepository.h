/**
 * @file OperationRepository.h
 * @brief Repository pour la gestion des opérations en base de données
 * @author FinanceApp Team
 * @date 2025
 */

#ifndef OPERATIONREPOSITORY_H
#define OPERATIONREPOSITORY_H

#include <QList>
#include <QUuid>

class Operation;
class Compte;
class Categorie;

/**
 * @class OperationRepository
 * @brief Gère la persistance des opérations dans la base de données
 * 
 * Pattern Repository (DAO) pour les opérations.
 * Aucune dépendance vers Qt Widgets, uniquement vers Qt Core et SQL.
 */
class OperationRepository {
public:
    /**
     * @brief Constructeur
     */
    OperationRepository();

    /**
     * @brief Insère une opération en base de données
     * @param operation L'opération à insérer
     * @return true si l'insertion réussit, false sinon
     */
    bool insert(Operation* operation);

    /**
     * @brief Met à jour une opération en base de données
     * @param operation L'opération à mettre à jour
     * @return true si la mise à jour réussit, false sinon
     */
    bool update(Operation* operation);

    /**
     * @brief Supprime une opération de la base de données
     * @param id L'identifiant de l'opération à supprimer
     * @return true si la suppression réussit, false sinon
     */
    bool remove(const QUuid& id);

    /**
     * @brief Récupère une opération par son identifiant
     * @param id L'identifiant de l'opération
     * @return Pointeur vers l'opération, ou nullptr si non trouvée
     */
    Operation* findById(const QUuid& id);

    /**
     * @brief Récupère toutes les opérations d'un compte
     * @param compteId L'identifiant du compte
     * @return Liste des opérations du compte
     */
    QList<Operation*> findByCompte(const QUuid& compteId);

    /**
     * @brief Récupère toutes les opérations
     * @return Liste de toutes les opérations
     */
    QList<Operation*> findAll();
};

#endif // OPERATIONREPOSITORY_H


