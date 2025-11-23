#include "InternalServerErrorRoute.hpp"
#include "Request.hpp"
#include "Response.hpp"

// Vérifie si la requête correspond à cette route (jamais vrai pour InternalServerErrorRoute)
bool InternalServerErrorRoute::match(const Request& request) {
    return false; // Cette route ne correspond jamais
}

// Renvoie une réponse 500 avec un message d'erreur
Response InternalServerErrorRoute::operator()(const Request& request) {
    // Créer le corps de la réponse
    std::string body =
        "<html><head><title>500 Internal Server Error</title></head><body>"
        "<h1>500 Internal Server Error</h1>"
        "<p>Une erreur est survenue sur le serveur. Veuillez réessayer plus tard.</p>"
        "</body></html>";

    // Créer la réponse
    Response response(500, "Internal Server Error", {}, body);
    response.setHeader("Content-Type", "text/html");
    response.setHeader("Content-Length", std::to_string(body.size()));  // Ajouter Content-Length
    response.setHeader("Connection", "close");  // Ajouter Connection: close

    return response;
}
