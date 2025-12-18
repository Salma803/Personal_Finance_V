#include "BudgetRepository.h"
#include "DatabaseManager.h"
#include "../model_metier/Budget.h"
#include "../model_metier/Categorie.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

BudgetRepository::BudgetRepository()
{
}

bool BudgetRepository::insertOrUpdate(Budget* budget)
{
    if (!budget || !budget->getCategorie()) return false;

    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    // Utiliser INSERT OR REPLACE pour gérer l'unicité (mois, annee, categorie_id)
    query.prepare(R"(
        INSERT OR REPLACE INTO budgets (id, mois, annee, categorie_id, montant)
        VALUES (:id, :mois, :annee, :categorie_id, :montant)
    )");

    query.bindValue(":id", budget->getId().toString());
    query.bindValue(":mois", budget->getMois());
    query.bindValue(":annee", budget->getAnnee());
    query.bindValue(":categorie_id", budget->getCategorie()->getId().toString());
    query.bindValue(":montant", budget->getMontant());

    if (!query.exec()) {
        qDebug() << "Erreur insertion/mise à jour budget:" << query.lastError().text();
        return false;
    }

    return true;
}

bool BudgetRepository::remove(const QUuid& id)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.prepare("DELETE FROM budgets WHERE id = :id");
    query.bindValue(":id", id.toString());

    if (!query.exec()) {
        qDebug() << "Erreur suppression budget:" << query.lastError().text();
        return false;
    }

    return true;
}

Budget* BudgetRepository::findByCategorieAndMonth(const QUuid& categorieId, int mois, int annee)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.prepare(R"(
        SELECT * FROM budgets 
        WHERE categorie_id = :categorie_id AND mois = :mois AND annee = :annee
    )");
    query.bindValue(":categorie_id", categorieId.toString());
    query.bindValue(":mois", mois);
    query.bindValue(":annee", annee);

    if (!query.exec() || !query.next()) {
        return nullptr;
    }

    double montant = query.value("montant").toDouble();
    // Note: Il faudrait charger la catégorie depuis son repository
    Categorie* categorie = nullptr; // À compléter si nécessaire
    
    Budget* budget = new Budget(mois, annee, categorie, montant);
    return budget;
}

QList<Budget*> BudgetRepository::findByMonth(int mois, int annee)
{
    QList<Budget*> budgets;
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.prepare("SELECT * FROM budgets WHERE mois = :mois AND annee = :annee");
    query.bindValue(":mois", mois);
    query.bindValue(":annee", annee);

    if (!query.exec()) {
        return budgets;
    }

    while (query.next()) {
        double montant = query.value("montant").toDouble();
        int budgetMois = query.value("mois").toInt();
        int budgetAnnee = query.value("annee").toInt();
        
        // Note: Il faudrait charger la catégorie depuis son repository
        Categorie* categorie = nullptr; // À compléter si nécessaire
        
        Budget* budget = new Budget(budgetMois, budgetAnnee, categorie, montant);
        budgets.append(budget);
    }

    return budgets;
}

