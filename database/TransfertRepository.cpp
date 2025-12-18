#include "TransfertRepository.h"
#include "DatabaseManager.h"
#include "../model_metier/Transfert.h"
#include "../model_metier/Compte.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QDate>

TransfertRepository::TransfertRepository()
{
}

bool TransfertRepository::insert(Transfert* transfert)
{
    if (!transfert || !transfert->getSource() || !transfert->getDestination()) {
        return false;
    }

    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.prepare(R"(
        INSERT INTO transferts (id, montant, date, source_id, destination_id)
        VALUES (:id, :montant, :date, :source_id, :destination_id)
    )");

    query.bindValue(":id", transfert->getId().toString());
    query.bindValue(":montant", transfert->getMontant());
    query.bindValue(":date", transfert->getDate().toString(Qt::ISODate));
    query.bindValue(":source_id", transfert->getSource()->getId().toString());
    query.bindValue(":destination_id", transfert->getDestination()->getId().toString());

    if (!query.exec()) {
        qDebug() << "Erreur insertion transfert:" << query.lastError().text();
        return false;
    }

    return true;
}

bool TransfertRepository::remove(const QUuid& id)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.prepare("DELETE FROM transferts WHERE id = :id");
    query.bindValue(":id", id.toString());

    if (!query.exec()) {
        qDebug() << "Erreur suppression transfert:" << query.lastError().text();
        return false;
    }

    return true;
}

QList<Transfert*> TransfertRepository::findByCompte(const QUuid& compteId)
{
    QList<Transfert*> transferts;
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.prepare(R"(
        SELECT * FROM transferts 
        WHERE source_id = :compte_id OR destination_id = :compte_id
    )");
    query.bindValue(":compte_id", compteId.toString());

    if (!query.exec()) {
        return transferts;
    }

    // Note: Pour créer les objets Transfert, il faudrait aussi charger les comptes
    // Cette implémentation est simplifiée - dans un vrai projet, on utiliserait
    // les repositories correspondants pour charger les comptes
    while (query.next()) {
        // Implémentation simplifiée - nécessiterait de charger les comptes source et destination
    }

    return transferts;
}

Transfert* TransfertRepository::findById(const QUuid& id)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.prepare("SELECT * FROM transferts WHERE id = :id");
    query.bindValue(":id", id.toString());

    if (!query.exec() || !query.next()) {
        return nullptr;
    }

    // Implémentation simplifiée - nécessiterait de charger les comptes source et destination
    return nullptr;
}

