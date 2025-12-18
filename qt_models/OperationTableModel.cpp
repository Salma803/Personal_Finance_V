#include "OperationTableModel.h"
#include "../model_metier/Operation.h"
#include "../model_metier/Revenu.h"
#include "../model_metier/Depense.h"
#include "../model_metier/Compte.h"
#include "../model_metier/Categorie.h"
#include <QDate>
#include <QString>

OperationTableModel::OperationTableModel(QObject* parent)
    : QAbstractTableModel(parent)
{
}

OperationTableModel::~OperationTableModel()
{
    // Ne pas supprimer les opérations car elles sont gérées ailleurs
}

int OperationTableModel::rowCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    return m_operations.size();
}

int OperationTableModel::columnCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    return COL_COUNT;
}

QVariant OperationTableModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() >= m_operations.size()) {
        return QVariant();
    }

    Operation* operation = m_operations.at(index.row());
    if (!operation) {
        return QVariant();
    }

    if (role == Qt::DisplayRole || role == Qt::EditRole) {
        switch (index.column()) {
            case COL_ID:
                return operation->getId().toString();
            case COL_NOM:
                return operation->getNom();
            case COL_DATE:
                return operation->getDate().toString(Qt::ISODate);
            case COL_MONTANT:
                return QString::number(operation->getMontant(), 'f', 2);
            case COL_TYPE:
                if (dynamic_cast<Revenu*>(operation)) {
                    return "Revenu";
                } else if (dynamic_cast<Depense*>(operation)) {
                    return "Dépense";
                }
                return "Inconnu";
            case COL_COMPTE:
                return operation->getCompte() ? operation->getCompte()->getNom() : QString();
            case COL_CATEGORIE:
                return operation->getCategorie() ? operation->getCategorie()->getNom() : QString();
            default:
                return QVariant();
        }
    }

    if (role == Qt::TextAlignmentRole) {
        if (index.column() == COL_MONTANT) {
            return static_cast<int>(Qt::AlignRight | Qt::AlignVCenter);
        }
    }

    return QVariant();
}

QVariant OperationTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole) {
        switch (section) {
            case COL_ID: return "ID";
            case COL_NOM: return "Nom";
            case COL_DATE: return "Date";
            case COL_MONTANT: return "Montant";
            case COL_TYPE: return "Type";
            case COL_COMPTE: return "Compte";
            case COL_CATEGORIE: return "Catégorie";
            default: return QVariant();
        }
    }
    return QVariant();
}

bool OperationTableModel::setData(const QModelIndex& index, const QVariant& value, int role)
{
    if (!index.isValid() || index.row() >= m_operations.size() || role != Qt::EditRole) {
        return false;
    }

    Operation* operation = m_operations.at(index.row());
    if (!operation) {
        return false;
    }

    bool changed = false;

    switch (index.column()) {
        case COL_NOM: {
            QString nom = value.toString();
            if (nom != operation->getNom()) {
                operation->setNom(nom);
                changed = true;
            }
            break;
        }
        case COL_DATE: {
            QDate date = value.toDate();
            if (date.isValid() && date != operation->getDate()) {
                operation->setDate(date);
                changed = true;
            }
            break;
        }
        case COL_MONTANT: {
            double montant = value.toDouble();
            if (montant > 0 && montant != operation->getMontant()) {
                operation->setMontant(montant);
                changed = true;
            }
            break;
        }
        default:
            return false;
    }

    if (changed) {
        emit dataChanged(index, index, {role});
        return true;
    }

    return false;
}

Qt::ItemFlags OperationTableModel::flags(const QModelIndex& index) const
{
    if (!index.isValid()) {
        return Qt::NoItemFlags;
    }

    Qt::ItemFlags flags = Qt::ItemIsEnabled | Qt::ItemIsSelectable;

    // Permettre l'édition pour certaines colonnes
    if (index.column() == COL_NOM || index.column() == COL_DATE || index.column() == COL_MONTANT) {
        flags |= Qt::ItemIsEditable;
    }

    return flags;
}

void OperationTableModel::addOperation(Operation* operation)
{
    if (!operation) return;

    beginInsertRows(QModelIndex(), m_operations.size(), m_operations.size());
    m_operations.append(operation);
    endInsertRows();
}

bool OperationTableModel::removeRows(int row, int count, const QModelIndex& parent)
{
    Q_UNUSED(parent);

    if (row < 0 || row + count > m_operations.size()) {
        return false;
    }

    beginRemoveRows(QModelIndex(), row, row + count - 1);
    for (int i = 0; i < count; ++i) {
        m_operations.removeAt(row);
    }
    endRemoveRows();

    return true;
}

bool OperationTableModel::insertRows(int row, int count, const QModelIndex& parent)
{
    Q_UNUSED(parent);

    beginInsertRows(QModelIndex(), row, row + count - 1);
    // Les opérations doivent être ajoutées après via setData ou addOperation
    endInsertRows();

    return true;
}

Operation* OperationTableModel::getOperation(int row) const
{
    if (row < 0 || row >= m_operations.size()) {
        return nullptr;
    }
    return m_operations.at(row);
}

void OperationTableModel::setOperations(const QList<Operation*>& operations)
{
    beginResetModel();
    m_operations = operations;
    endResetModel();
}


