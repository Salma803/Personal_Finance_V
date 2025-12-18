#include "RecurringOperationRepository.h"

#include "../model_metier/Compte.h"
#include "../model_metier/Categorie.h"
#include "../model_metier/Depense.h"
#include "../model_metier/Revenu.h"

#include "DatabaseManager.h"
#include "../model_metier/Depense.h"
#include "../model_metier/Revenu.h"
#include "../model_metier/Frequence.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QDate>

RecurringOperationRepository::RecurringOperationRepository()
{
}

bool RecurringOperationRepository::insert(Depense* depense, int jour)
{
    if (!depense || !depense->getEstRecurrente() || jour < 1 || jour > 31) {
        return false;
    }

    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.prepare(R"(
        INSERT INTO recurring_operations (id, nom, montant, type, compte_id, categorie_id, frequence, jour, provenance)
        VALUES (:id, :nom, :montant, :type, :compte_id, :categorie_id, :frequence, :jour, :provenance)
    )");

    query.bindValue(":id", depense->getId().toString());
    query.bindValue(":nom", depense->getNom());
    query.bindValue(":montant", depense->getMontant());
    query.bindValue(":type", "Depense");
    query.bindValue(":compte_id", depense->getCompte()->getId().toString());
    
    if (depense->getCategorie()) {
        query.bindValue(":categorie_id", depense->getCategorie()->getId().toString());
    } else {
        query.bindValue(":categorie_id", QVariant());
    }

    QString freqStr;
    switch (depense->getFrequence()) {
        case Frequence::Mensuelle: freqStr = "Mensuelle"; break;
        case Frequence::Trimestrielle: freqStr = "Trimestrielle"; break;
        case Frequence::Annuelle: freqStr = "Annuelle"; break;
    }
    query.bindValue(":frequence", freqStr);
    query.bindValue(":jour", jour);
    query.bindValue(":provenance", QVariant());

    if (!query.exec()) {
        qDebug() << "Erreur insertion opération récurrente (dépense):" << query.lastError().text();
        return false;
    }

    return true;
}

bool RecurringOperationRepository::insert(Revenu* revenu, int jour)
{
    if (!revenu || jour < 1 || jour > 31) {
        return false;
    }

    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.prepare(R"(
        INSERT INTO recurring_operations (id, nom, montant, type, compte_id, categorie_id, frequence, jour, provenance)
        VALUES (:id, :nom, :montant, :type, :compte_id, :categorie_id, :frequence, :jour, :provenance)
    )");

    query.bindValue(":id", revenu->getId().toString());
    query.bindValue(":nom", revenu->getNom());
    query.bindValue(":montant", revenu->getMontant());
    query.bindValue(":type", "Revenu");
    query.bindValue(":compte_id", revenu->getCompte()->getId().toString());
    
    if (revenu->getCategorie()) {
        query.bindValue(":categorie_id", revenu->getCategorie()->getId().toString());
    } else {
        query.bindValue(":categorie_id", QVariant());
    }

    query.bindValue(":frequence", "Mensuelle"); // Par défaut mensuel pour les revenus
    query.bindValue(":jour", jour);
    query.bindValue(":provenance", revenu->getProvenance());

    if (!query.exec()) {
        qDebug() << "Erreur insertion opération récurrente (revenu):" << query.lastError().text();
        return false;
    }

    return true;
}

bool RecurringOperationRepository::remove(const QUuid& id)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.prepare("DELETE FROM recurring_operations WHERE id = :id");
    query.bindValue(":id", id.toString());

    if (!query.exec()) {
        qDebug() << "Erreur suppression opération récurrente:" << query.lastError().text();
        return false;
    }

    return true;
}

QList<Depense*> RecurringOperationRepository::generateRecurringExpenses()
{
    QList<Depense*> expenses;
    QDate today = QDate::currentDate();
    int currentDay = today.day();
    int currentMonth = today.month();
    int currentYear = today.year();

    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.prepare(R"(
        SELECT * FROM recurring_operations 
        WHERE type = 'Depense' AND jour <= :current_day
    )");
    query.bindValue(":current_day", currentDay);

    if (!query.exec()) {
        return expenses;
    }

    // Note: Implémentation simplifiée - devrait aussi vérifier la fréquence
    // et si l'opération a déjà été générée ce mois-ci
    // Pour l'instant, on retourne une liste vide car cela nécessiterait
    // de charger les comptes et catégories depuis leurs repositories

    return expenses;
}

QList<Revenu*> RecurringOperationRepository::generateRecurringIncomes()
{
    QList<Revenu*> incomes;
    // Même logique que generateRecurringExpenses()
    return incomes;
}

