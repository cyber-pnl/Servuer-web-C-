#ifndef RESPONSE_H
#define RESPONSE_H

#include <string>
#include <iostream>
#include <map>

class Response {
private:
    int r_code;  // Code de statut HTTP
    std::string r_statusText;  // Texte de statut HTTP
    std::map<std::string, std::string> r_headers;  // En-têtes HTTP
    std::string r_body;  // Corps de la réponse

public:
    // Constructeur
    Response(const int& code, const std::string& statusText, const std::map<std::string, std::string>& headers, const std::string& body);

    // Méthodes pour obtenir les attributs
    int getStatusCode () const;
    std::string getStatusText() const ;
    std::map<std::string, std::string> getHeader() const ;
    std::string getBody() const ;
    void setStatusCode(int statusCode);
    void setStatusText(const std::string& statusText);
    void setHeader(const std::string& key, const std::string& value);
    void setBody(const std::string& body);
    // Méthode pour définir les en-têtes
    std::string toString() const;
    // Surcharge des opérateurs pour l'entrée/sortie
    friend std::istream& operator>>(std::istream& is, Response& re);
    friend std::ostream& operator<<(std::ostream& os, const Response& re);
};

std::istream& operator>>(std::istream& is, Response& re);
std::ostream& operator<<(std::ostream& os, const Response& re);

#endif
