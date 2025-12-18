/**
 * @file UserRepository.h
 * @brief Repository pour la gestion des utilisateurs en base de données
 * @author FinanceApp Team
 * @date 2025
 */

#ifndef USERREPOSITORY_H
#define USERREPOSITORY_H

#include <QUuid>

class Utilisateur;

/**
 * @class UserRepository
 * @brief Gère la persistance des utilisateurs dans la base de données
 * 
 * Pattern Repository (DAO) pour les utilisateurs.
 * Aucune dépendance vers Qt Widgets, uniquement vers Qt Core et SQL.
 */
class UserRepository {
public:
    /**
     * @brief Constructeur
     */
    UserRepository();

    /**
     * @brief Insère un utilisateur en base de données
     * @param user L'utilisateur à insérer
     * @return true si l'insertion réussit, false sinon
     */
    bool insert(Utilisateur* user);

    /**
     * @brief Récupère l'utilisateur par défaut (le premier trouvé)
     * @return Pointeur vers l'utilisateur, ou nullptr si non trouvé
     */
    Utilisateur* findDefault();

    /**
     * @brief Récupère un utilisateur par son identifiant
     * @param id L'identifiant de l'utilisateur
     * @return Pointeur vers l'utilisateur, ou nullptr si non trouvé
     */
    Utilisateur* findById(const QUuid& id);
};

#endif // USERREPOSITORY_H

