#ifndef REQUEST_H
#define REQUEST_H

#include <string>
#include <map>
#include <iostream>

enum class RouteVerb {
    GET,
    POST,
    PUT,
    DELETE,
    PATCH
};

class Request {
private:
    RouteVerb m_verb;  // Verbe HTTP (GET, POST, etc.)
    std::string m_url;  // URL de la requête
    std::map<std::string, std::string> m_headers;  // En-têtes HTTP
    std::string m_body;  // Corps de la requête

public:
    // Constructeurs
    Request();
    Request(RouteVerb verb, const std::string& url, const std::map<std::string, std::string>& headers, const std::string& body);

    bool isMalformed() const;
    // Setters
    void setVerb(RouteVerb verb);
    void setUrl(const std::string& url);
    void setHeader(const std::string& key, const std::string& value);
    void setBody(const std::string& body);

    // Getters
    RouteVerb getVerb() const;
    std::string getUrl() const;
    std::string getHeader(const std::string& key) const;
    std::map<std::string, std::string> getHeaders() const;
    std::string getBody() const;

    // Méthode pour générer une représentation de la requête
    std::string toString() const;

    // Surcharge des opérateurs de flux
    friend std::istream& operator>>(std::istream& is, Request& request);
    friend std::ostream& operator<<(std::ostream& os, const Request& request);
};

#endif // REQUEST_H
