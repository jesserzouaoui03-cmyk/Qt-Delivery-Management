#include "commandes.h"

// Constructeur par défaut
Commandes::Commandes()
{
}

// Constructeur avec paramètres
Commandes::Commandes(int id, const QString &titre, const QString &description, const QString &date_commande)
    : id(id), titre(titre), description(description), date_commande(date_commande)
{
}

// Getters
int Commandes::getId() const
{
    return id;
}

QString Commandes::getTitre() const
{
    return titre;
}

QString Commandes::getDescription() const
{
    return description;
}

QString Commandes::getDateCommande() const
{
    return date_commande;
}

// Setters
void Commandes::setId(int i)
{
    id = i;
}

void Commandes::setTitre(const QString &t)
{
    titre = t;
}

void Commandes::setDescription(const QString &d)
{
    description = d;
}

void Commandes::setDateCommande(const QString &dc)
{
    date_commande = dc;
}
