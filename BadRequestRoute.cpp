#include "BadRequestRoute.hpp"
#include "Request.hpp"
#include "Response.hpp"

// Vérifie si la requête correspond à cette route (jamais vrai pour BadRequestRoute)
bool BadRequestRoute::match(const Request& request) {
    return false; // Cette route ne correspond jamais
}

// Renvoie une réponse 400 avec un message d'erreur
Response BadRequestRoute::operator()(const Request& request) {
    // Créer le corps de la réponse
    std::string body = 
        "<html><head><title>400 Bad Request</title></head><body>"
        "<h1>400 Bad Request</h1>"
        "<p>La requête envoyée au serveur était mal formée.</p>"
        "</body></html>";

    // Créer la réponse
    Response response(400, "Bad Request", {}, body);
    response.setHeader("Content-Type", "text/html");
    response.setHeader("Content-Length", std::to_string(body.size()));  // Ajouter Content-Length
    response.setHeader("Connection", "close");  // Ajouter Connection: close

    return response;
}
