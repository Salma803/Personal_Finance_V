/**
 * @file TransfertRepository.h
 * @brief Repository pour la gestion des transferts en base de données
 * @author FinanceApp Team
 * @date 2025
 */

#ifndef TRANSFERTREPOSITORY_H
#define TRANSFERTREPOSITORY_H

#include <QList>
#include <QUuid>

class Transfert;
class Compte;

/**
 * @class TransfertRepository
 * @brief Gère la persistance des transferts dans la base de données
 * 
 * Pattern Repository (DAO) pour les transferts entre comptes.
 */
class TransfertRepository {
public:
    /**
     * @brief Constructeur
     */
    TransfertRepository();

    /**
     * @brief Insère un transfert en base de données
     * @param transfert Le transfert à insérer
     * @return true si l'insertion réussit, false sinon
     */
    bool insert(Transfert* transfert);

    /**
     * @brief Supprime un transfert de la base de données
     * @param id L'identifiant du transfert à supprimer
     * @return true si la suppression réussit, false sinon
     */
    bool remove(const QUuid& id);

    /**
     * @brief Récupère tous les transferts d'un compte (source ou destination)
     * @param compteId L'identifiant du compte
     * @return Liste des transferts
     */
    QList<Transfert*> findByCompte(const QUuid& compteId);

    /**
     * @brief Récupère un transfert par son identifiant
     * @param id L'identifiant du transfert
     * @return Pointeur vers le transfert, ou nullptr si non trouvé
     */
    Transfert* findById(const QUuid& id);
};

#endif // TRANSFERTREPOSITORY_H

