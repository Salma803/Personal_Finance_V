#include "Transfert.h"
#include "Compte.h"

Transfert::Transfert(double montant, const QDate& date, Compte* source, Compte* destination)
    : m_id(QUuid::createUuid())
    , m_montant(montant > 0 ? montant : 0)
    , m_date(date)
    , m_source(source)
    , m_destination(destination)
{
}


