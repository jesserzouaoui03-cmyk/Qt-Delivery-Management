#ifndef CLIENT_H
#define CLIENT_H

#include <QString>

/**
 * @brief La classe Client représente un client avec un ID, un nom, un prénom et un âge.
 */
class Client
{
public:
    // Constructeurs
    Client();
    Client(const QString &id, const QString &nom, const QString &prenom, int age);

    // Accesseurs (getters)
    QString getId() const;
    QString getNom() const;
    QString getPrenom() const;
    int getAge() const;

    // Mutateurs (setters)
    void setId(const QString &id);
    void setNom(const QString &nom);
    void setPrenom(const QString &prenom);
    void setAge(int age);

private:
    QString m_id;      // Identifiant du client
    QString m_nom;     // Nom du client
    QString m_prenom;  // Prénom du client
    int m_age;         // Âge du client
};

#endif // CLIENT_H
