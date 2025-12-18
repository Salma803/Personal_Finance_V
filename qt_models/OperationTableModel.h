/**
 * @file OperationTableModel.h
 * @brief Modèle Qt pour l'affichage des opérations dans une QTableView
 * @author FinanceApp Team
 * @date 2025
 */

#ifndef OPERATIONTABLEMODEL_H
#define OPERATIONTABLEMODEL_H

#include <QAbstractTableModel>
#include <QList>

class Operation;

/**
 * @class OperationTableModel
 * @brief Modèle Qt héritant de QAbstractTableModel pour afficher les opérations
 * 
 * Implémente le pattern MVC de Qt. Ce modèle sert uniquement à l'affichage
 * et à l'édition dans les vues Qt. Il ne contient pas de logique métier.
 */
class OperationTableModel : public QAbstractTableModel {
    Q_OBJECT

public:
    /**
     * @brief Colonnes du tableau
     */
    enum Columns {
        COL_ID = 0,        ///< Identifiant
        COL_NOM,           ///< Nom de l'opération
        COL_DATE,          ///< Date
        COL_MONTANT,       ///< Montant
        COL_TYPE,          ///< Type (Revenu/Depense)
        COL_COMPTE,        ///< Compte associé
        COL_CATEGORIE,     ///< Catégorie
        COL_COUNT          ///< Nombre de colonnes
    };

    /**
     * @brief Constructeur
     * @param parent Parent Qt
     */
    explicit OperationTableModel(QObject* parent = nullptr);

    /**
     * @brief Destructeur
     */
    ~OperationTableModel() override;

    // QAbstractItemModel interface
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex& index, const QVariant& value, int role = Qt::EditRole) override;
    Qt::ItemFlags flags(const QModelIndex& index) const override;

    /**
     * @brief Ajoute une opération au modèle
     * @param operation L'opération à ajouter
     */
    void addOperation(Operation* operation);

    /**
     * @brief Supprime une opération du modèle
     * @param row L'index de la ligne à supprimer
     * @return true si la suppression réussit
     */
    bool removeRows(int row, int count, const QModelIndex& parent = QModelIndex()) override;

    /**
     * @brief Insère des lignes dans le modèle
     * @param row Position d'insertion
     * @param count Nombre de lignes à insérer
     * @param parent Index parent
     * @return true si l'insertion réussit
     */
    bool insertRows(int row, int count, const QModelIndex& parent = QModelIndex()) override;

    /**
     * @brief Obtient l'opération à une ligne donnée
     * @param row Index de la ligne
     * @return Pointeur vers l'opération, ou nullptr
     */
    Operation* getOperation(int row) const;

    /**
     * @brief Remplace toutes les opérations du modèle
     * @param operations Nouvelle liste d'opérations
     */
    void setOperations(const QList<Operation*>& operations);

    /**
     * @brief Obtient toutes les opérations du modèle
     * @return Liste des opérations
     */
    QList<Operation*> getOperations() const { return m_operations; }

private:
    QList<Operation*> m_operations;  ///< Liste des opérations affichées
};

#endif // OPERATIONTABLEMODEL_H


