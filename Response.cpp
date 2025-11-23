#include "Response.hpp"

// Constructeur

Response response(200, "OK", {}, 
    "<html><head><title>Lorem Ipsum</title></head><body>"
    "<h1>Lorem Ipsum</h1>"
    "<p>Lorem ipsum dolor sit amet, consectetur adipiscing elit.</p>"
    "</body></html>"
);
Response::Response(const int& code, const std::string& statusText,
                   const std::map<std::string, std::string>& headers, const std::string& body)
    : r_code(code), r_statusText(statusText), r_headers(headers), r_body(body) {}

// Méthode pour obtenir le code de statut
int Response::getStatusCode() const {
    return r_code;
}

// Méthode pour obtenir le texte de statut
std::string Response::getStatusText() const {
    return r_statusText;
}

// Méthode pour obtenir les en-têtes
std::map<std::string, std::string> Response::getHeader() const {
    return r_headers;
}

// Méthode pour obtenir le corps de la réponse
std::string Response::getBody() const {
    return r_body;
}

// Méthode pour définir un en-tête
void Response::setHeader(const std::string& key, const std::string& value) {
    r_headers[key] = value;
}

// Surcharge de l'opérateur d'entrée pour Response (si nécessaire)
std::istream& operator>>(std::istream& is, Response& re) {
    // Implémente la lecture d'une réponse à partir du flux d'entrée si nécessaire
    return is;
}

// Surcharge de l'opérateur de sortie pour Response
std::ostream& operator<<(std::ostream& os, const Response& re) {
    os << re.getStatusCode() << " " << re.getStatusText() << "\r\n";  // Affiche le code de statut et le texte
    os << "Headers:\n";  // Titre des en-têtes
    for (const auto& header : re.getHeader()) {
        os << header.first << ": " << header.second << "\n";  // Affiche chaque en-tête
    }
    os << "\n" << re.getBody() << "\n";  // Affiche le corps
    return os;
}
// Setters
void Response::setStatusCode(int statusCode) {
    r_code = statusCode;
}

void Response::setStatusText(const std::string& statusText) {
    r_statusText = statusText;
}

void Response::setBody(const std::string& body) {
    r_body = body;
}
std::string Response::toString() const {
    std::string response;

    // Première ligne : statut
    response += "HTTP/1.1 " + std::to_string(r_code) + " " + r_statusText + "\r\n";

    // En-têtes
    for (const auto& header : r_headers) {
        response += header.first + ": " + header.second + "\r\n";
    }

    // Séparation entre les en-têtes et le corps
    response += "\r\n";

    // Corps
    response += r_body;

    return response;
}