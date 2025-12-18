/**
 * @file CompteListModel.h
 * @brief Modèle Qt pour l'affichage des comptes dans une QListView
 * @author FinanceApp Team
 * @date 2025
 */

#ifndef COMPTELISTMODEL_H
#define COMPTELISTMODEL_H

#include <QAbstractListModel>
#include <QList>

class Compte;

/**
 * @class CompteListModel
 * @brief Modèle Qt héritant de QAbstractListModel pour afficher les comptes
 * 
 * Implémente le pattern MVC de Qt. Ce modèle sert uniquement à l'affichage
 * dans les vues Qt. Il ne contient pas de logique métier.
 */
class CompteListModel : public QAbstractListModel {
    Q_OBJECT

public:
    /**
     * @brief Rôles personnalisés pour l'affichage
     */
    enum Roles {
        NomRole = Qt::UserRole + 1,  ///< Nom du compte
        SoldeRole,                    ///< Solde du compte
        IdRole                        ///< Identifiant du compte
    };

    /**
     * @brief Constructeur
     * @param parent Parent Qt
     */
    explicit CompteListModel(QObject* parent = nullptr);

    /**
     * @brief Destructeur
     */
    ~CompteListModel() override;

    // QAbstractItemModel interface
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    /**
     * @brief Ajoute un compte au modèle
     * @param compte Le compte à ajouter
     */
    void addCompte(Compte* compte);

    /**
     * @brief Supprime un compte du modèle
     * @param row L'index de la ligne à supprimer
     * @return true si la suppression réussit
     */
    bool removeRows(int row, int count, const QModelIndex& parent = QModelIndex()) override;

    /**
     * @brief Obtient le compte à une ligne donnée
     * @param row Index de la ligne
     * @return Pointeur vers le compte, ou nullptr
     */
    Compte* getCompte(int row) const;

    /**
     * @brief Remplace tous les comptes du modèle
     * @param comptes Nouvelle liste de comptes
     */
    void setComptes(const QList<Compte*>& comptes);

    /**
     * @brief Obtient tous les comptes du modèle
     * @return Liste des comptes
     */
    QList<Compte*> getComptes() const { return m_comptes; }

private:
    QList<Compte*> m_comptes;  ///< Liste des comptes affichés
};

#endif // COMPTELISTMODEL_H


