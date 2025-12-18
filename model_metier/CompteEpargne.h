/**
 * @file CompteEpargne.h
 * @brief Classe représentant un compte épargne (sous-classe de Compte)
 * @author FinanceApp Team
 * @date 2025
 */

#ifndef COMPTEEPARGNE_H
#define COMPTEEPARGNE_H

#include "Compte.h"

/**
 * @class CompteEpargne
 * @brief Représente un compte épargne
 * 
 * Hérite de Compte sans ajout de fonctionnalités spécifiques.
 * Permet de distinguer les types de comptes dans le système.
 */
class CompteEpargne : public Compte {
public:
    /**
     * @brief Constructeur
     * @param nom Le nom du compte épargne
     */
    explicit CompteEpargne(const QString& nom);
};

#endif // COMPTEEPARGNE_H


