/**
 * @file Categorie.h
 * @brief Classe représentant une catégorie d'opération financière
 * @author FinanceApp Team
 * @date 2025
 */

#ifndef CATEGORIE_H
#define CATEGORIE_H

#include <QString>
#include <QUuid>
#include <QList>

/**
 * @class Categorie
 * @brief Représente une catégorie pour classer les opérations (revenus/dépenses)
 * 
 * Supporte une hiérarchie parent-enfant pour organiser les catégories.
 */
class Categorie {
public:
    /**
     * @brief Constructeur
     * @param nom Le nom de la catégorie
     * @param parent La catégorie parent (peut être nullptr pour une catégorie racine)
     */
    Categorie(const QString& nom, Categorie* parent = nullptr);

    /**
     * @brief Destructeur
     */
    ~Categorie() = default;

    // Getters
    QUuid getId() const { return m_id; }
    QString getNom() const { return m_nom; }
    Categorie* getParent() const { return m_parent; }
    QList<Categorie*> getEnfants() const { return m_enfants; }

    // Setters
    void setNom(const QString& nom) { m_nom = nom; }
    void setParent(Categorie* parent);
    
    /**
     * @brief Ajoute un enfant à cette catégorie
     * @param enfant La catégorie enfant à ajouter
     */
    void ajouterEnfant(Categorie* enfant);

    /**
     * @brief Supprime un enfant de cette catégorie
     * @param enfant La catégorie enfant à supprimer
     */
    void supprimerEnfant(Categorie* enfant);

private:
    QUuid m_id;                    ///< Identifiant unique de la catégorie
    QString m_nom;                 ///< Nom de la catégorie
    Categorie* m_parent;           ///< Catégorie parent (peut être nullptr)
    QList<Categorie*> m_enfants;   ///< Liste des catégories enfants
};

#endif // CATEGORIE_H


