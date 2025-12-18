/**
 * @file CompteCourant.h
 * @brief Classe représentant un compte courant (sous-classe de Compte)
 * @author FinanceApp Team
 * @date 2025
 */

#ifndef COMPTECOURANT_H
#define COMPTECOURANT_H

#include "Compte.h"

/**
 * @class CompteCourant
 * @brief Représente un compte courant (compte bancaire standard)
 * 
 * Hérite de Compte sans ajout de fonctionnalités spécifiques.
 * Permet de distinguer les types de comptes dans le système.
 */
class CompteCourant : public Compte {
public:
    /**
     * @brief Constructeur
     * @param nom Le nom du compte courant
     */
    explicit CompteCourant(const QString& nom);
};

#endif // COMPTECOURANT_H


