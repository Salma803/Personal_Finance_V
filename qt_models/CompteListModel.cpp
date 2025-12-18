#include "CompteListModel.h"
#include "../model_metier/Compte.h"
#include "../model_metier/CompteCourant.h"
#include "../model_metier/CompteEpargne.h"
#include <QString>

CompteListModel::CompteListModel(QObject* parent)
    : QAbstractListModel(parent)
{
}

CompteListModel::~CompteListModel()
{
    // Ne pas supprimer les comptes car ils sont gérés ailleurs
}

int CompteListModel::rowCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    return m_comptes.size();
}

QVariant CompteListModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() >= m_comptes.size()) {
        return QVariant();
    }

    Compte* compte = m_comptes.at(index.row());
    if (!compte) {
        return QVariant();
    }

    switch (role) {
        case Qt::DisplayRole:
        case NomRole:
            return compte->getNom();
        case SoldeRole:
            return compte->getSolde();
        case IdRole:
            return compte->getId().toString();
        default:
            return QVariant();
    }
}

QHash<int, QByteArray> CompteListModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[Qt::DisplayRole] = "display";
    roles[NomRole] = "nom";
    roles[SoldeRole] = "solde";
    roles[IdRole] = "id";
    return roles;
}

void CompteListModel::addCompte(Compte* compte)
{
    if (!compte) return;

    beginInsertRows(QModelIndex(), m_comptes.size(), m_comptes.size());
    m_comptes.append(compte);
    endInsertRows();
}

bool CompteListModel::removeRows(int row, int count, const QModelIndex& parent)
{
    Q_UNUSED(parent);

    if (row < 0 || row + count > m_comptes.size()) {
        return false;
    }

    beginRemoveRows(QModelIndex(), row, row + count - 1);
    for (int i = 0; i < count; ++i) {
        m_comptes.removeAt(row);
    }
    endRemoveRows();

    return true;
}

Compte* CompteListModel::getCompte(int row) const
{
    if (row < 0 || row >= m_comptes.size()) {
        return nullptr;
    }
    return m_comptes.at(row);
}

void CompteListModel::setComptes(const QList<Compte*>& comptes)
{
    beginResetModel();
    m_comptes = comptes;
    endResetModel();
}


