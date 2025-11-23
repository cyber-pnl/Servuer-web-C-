#include "NotFoundRoute.hpp"
#include "Request.hpp"
#include "Response.hpp"

// Vérifie si la requête correspond à cette route (jamais vrai pour NotFoundRoute)
bool NotFoundRoute::match(const Request& request) {
    return false; // Cette route ne correspond jamais
}

// Renvoie une réponse 404 avec un message d'erreur
Response NotFoundRoute::operator()(const Request& request) {
    // Créer le corps de la réponse
    std::string body = 
        "<html><head><title>404 Not Found</title></head><body>"
        "<h1>404 Not Found</h1>"
        "<p>La ressource demandée n'a pas été trouvée.</p>"
        "</body></html>";

    // Créer la réponse
    Response response(404, "Not Found", {}, body);
    response.setHeader("Content-Type", "text/html");
    response.setHeader("Content-Length", std::to_string(body.size()));  // Ajouter Content-Length
    response.setHeader("Connection", "close");  // Ajouter Connection: close

    return response;
}
