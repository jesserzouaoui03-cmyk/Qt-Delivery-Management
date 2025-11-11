#include "client.h"

// Constructeur par défaut
Client::Client()
{
}

// Constructeur avec paramètres
Client::Client(const QString &id, const QString &nom, const QString &prenom, int age)
    : m_id(id), m_nom(nom), m_prenom(prenom), m_age(age)
{
}

// Accesseurs
QString Client::getId() const
{
    return m_id;
}

QString Client::getNom() const
{
    return m_nom;
}

QString Client::getPrenom() const
{
    return m_prenom;
}

int Client::getAge() const
{
    return m_age;
}

// Mutateurs
void Client::setId(const QString &id)
{
    m_id = id;
}

void Client::setNom(const QString &nom)
{
    m_nom = nom;
}

void Client::setPrenom(const QString &prenom)
{
    m_prenom = prenom;
}

void Client::setAge(int age)
{
    m_age = age;
}
