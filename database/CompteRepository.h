/**
 * @file CompteRepository.h
 * @brief Repository pour la gestion des comptes en base de données
 * @author FinanceApp Team
 * @date 2025
 */

#ifndef COMPTEREPOSITORY_H
#define COMPTEREPOSITORY_H

#include <QList>
#include <QUuid>

class Compte;

/**
 * @class CompteRepository
 * @brief Gère la persistance des comptes dans la base de données
 * 
 * Pattern Repository (DAO) pour les comptes.
 * Aucune dépendance vers Qt Widgets, uniquement vers Qt Core et SQL.
 */
class CompteRepository {
public:
    /**
     * @brief Constructeur
     */
    CompteRepository();

    /**
     * @brief Insère un compte en base de données
     * @param compte Le compte à insérer
     * @return true si l'insertion réussit, false sinon
     */
    bool insert(Compte* compte);

    /**
     * @brief Met à jour un compte en base de données
     * @param compte Le compte à mettre à jour
     * @return true si la mise à jour réussit, false sinon
     */
    bool update(Compte* compte);

    /**
     * @brief Supprime un compte de la base de données
     * @param id L'identifiant du compte à supprimer
     * @return true si la suppression réussit, false sinon
     */
    bool remove(const QUuid& id);

    /**
     * @brief Récupère un compte par son identifiant
     * @param id L'identifiant du compte
     * @return Pointeur vers le compte, ou nullptr si non trouvé
     */
    Compte* findById(const QUuid& id);

    /**
     * @brief Récupère tous les comptes d'un utilisateur
     * @param utilisateurId L'identifiant de l'utilisateur
     * @return Liste des comptes de l'utilisateur
     */
    QList<Compte*> findByUtilisateur(const QUuid& utilisateurId);

    /**
     * @brief Récupère tous les comptes
     * @return Liste de tous les comptes
     */
    QList<Compte*> findAll();
};

#endif // COMPTEREPOSITORY_H


