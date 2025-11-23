#include "Request.hpp"

// Constructeur par défaut
Request::Request() : m_verb(RouteVerb::GET), m_url("/"), m_body("") {}

// Constructeur paramétré
Request::Request(RouteVerb verb, const std::string& url, const std::map<std::string, std::string>& headers, const std::string& body)
    : m_verb(verb), m_url(url), m_headers(headers), m_body(body) {}

// Setters
void Request::setVerb(RouteVerb verb) {
    m_verb = verb;
}

void Request::setUrl(const std::string& url) {
    m_url = url;
}

void Request::setHeader(const std::string& key, const std::string& value) {
    m_headers[key] = value;
}

void Request::setBody(const std::string& body) {
    m_body = body;
}

// Getters
RouteVerb Request::getVerb() const {
    return m_verb;
}

std::string Request::getUrl() const {
    return m_url;
}

std::string Request::getHeader(const std::string& key) const {
    auto it = m_headers.find(key);
    if (it != m_headers.end()) {
        return it->second;
    }
    return "";
}

std::map<std::string, std::string> Request::getHeaders() const {
    return m_headers;
}

std::string Request::getBody() const {
    return m_body;
}

// Méthode pour générer une représentation de la requête HTTP sous forme de chaîne
std::string Request::toString() const {
    std::string request;

    // Première ligne : méthode et URL
    switch (m_verb) {
        case RouteVerb::GET: request += "GET "; break;
        case RouteVerb::POST: request += "POST "; break;
        case RouteVerb::PUT: request += "PUT "; break;
        case RouteVerb::DELETE: request += "DELETE "; break;
        case RouteVerb::PATCH: request += "PATCH "; break;
    }
    request += m_url + " HTTP/1.1\r\n";

    // En-têtes
    for (const auto& header : m_headers) {
        request += header.first + ": " + header.second + "\r\n";
    }

    // Séparation entre en-têtes et corps
    request += "\r\n";

    // Corps de la requête
    request += m_body;

    return request;
}

// Surcharge de l'opérateur >>
std::istream& operator>>(std::istream& is, Request& request) {
    // Lecture des informations (à implémenter selon tes besoins spécifiques)
    // Exemple : Lire la première ligne (verbe + URL)
    std::string line;
    std::string method;
    is >> method >> request.m_url;  // Ex: "GET /path"

    // Associer la méthode lue avec l'enum RouteVerb
    if (method == "GET") request.m_verb = RouteVerb::GET;
    else if (method == "POST") request.m_verb = RouteVerb::POST;
    else if (method == "PUT") request.m_verb = RouteVerb::PUT;
    else if (method == "DELETE") request.m_verb = RouteVerb::DELETE;
    else if (method == "PATCH") request.m_verb = RouteVerb::PATCH;

 // Lire les en-têtes
    while (std::getline(is, line) && line != "\r") {
        // Ignorer les lignes vides
        if (line.empty()) continue;

        // Trouver la position des deux-points pour séparer le nom de la valeur de l'en-tête
        size_t colonPos = line.find(':');
        if (colonPos != std::string::npos) {
            std::string key = line.substr(0, colonPos);
            std::string value = line.substr(colonPos + 2); // +2 pour sauter ": "
            request.setHeader(key, value);
        }
    }

    // Lire le corps de la requête (s'il y en a un)
    if (is.peek() != EOF) { // Vérifier s'il reste des données à lire
        std::string body;
        std::getline(is, body, '\0'); // Lire jusqu'à la fin du fichier
        request.setBody(body);
    }

    return is;
    return is;
}

// Surcharge de l'opérateur <<
std::ostream& operator<<(std::ostream& os, const Request& request) {
    os << request.toString();
    return os;
}

bool Request::isMalformed() const {
    // Vérifier si le verbe HTTP est défini
    if (m_verb == RouteVerb::GET && m_url.empty()) {
        return true;
    }

    // Vérifier si l'URL est vide
    if (m_url.empty()) {
        return true; 
    }

    if (m_verb == RouteVerb::POST && m_headers.find("Content-Lenght") == m_headers.end()) {
        return true; // En-tête Content-Type manquant pour une requête POST
    }

    // Ajoutez d'autres vérifications si nécessaire

    return false; // La requête n'est pas malformée
}