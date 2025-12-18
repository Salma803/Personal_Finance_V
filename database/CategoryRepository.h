/**
 * @file CategoryRepository.h
 * @brief Repository pour la gestion des catégories en base de données
 * @author FinanceApp Team
 * @date 2025
 */

#ifndef CATEGORYREPOSITORY_H
#define CATEGORYREPOSITORY_H

#include <QList>
#include <QUuid>

class Categorie;
class Utilisateur;

/**
 * @class CategoryRepository
 * @brief Gère la persistance des catégories dans la base de données
 * 
 * Pattern Repository (DAO) pour les catégories.
 * Distingue les catégories par défaut (user_id NULL) et personnalisées.
 */
class CategoryRepository {
public:
    /**
     * @brief Constructeur
     */
    CategoryRepository();

    /**
     * @brief Insère une catégorie en base de données
     * @param categorie La catégorie à insérer
     * @return true si l'insertion réussit, false sinon
     */
    bool insert(Categorie* categorie, Utilisateur* user = nullptr);

    /**
     * @brief Supprime une catégorie (uniquement les personnalisées)
     * @param id L'identifiant de la catégorie
     * @return true si la suppression réussit, false sinon
     */
    bool remove(const QUuid& id);

    /**
     * @brief Récupère toutes les catégories par défaut (user_id NULL)
     * @return Liste des catégories par défaut
     */
    QList<Categorie*> findDefaultCategories();

    /**
     * @brief Récupère toutes les catégories personnalisées d'un utilisateur
     * @param userId L'identifiant de l'utilisateur
     * @return Liste des catégories personnalisées
     */
    QList<Categorie*> findByUser(const QUuid& userId);

    /**
     * @brief Récupère toutes les catégories (défaut + personnalisées)
     * @param userId L'identifiant de l'utilisateur pour les personnalisées
     * @return Liste de toutes les catégories
     */
    QList<Categorie*> findAll(const QUuid& userId);

    /**
     * @brief Récupère une catégorie par son identifiant
     * @param id L'identifiant de la catégorie
     * @return Pointeur vers la catégorie, ou nullptr si non trouvée
     */
    Categorie* findById(const QUuid& id);
};

#endif // CATEGORYREPOSITORY_H

