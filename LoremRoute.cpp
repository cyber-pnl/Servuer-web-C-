#include "LoremRoute.hpp"
#include "Request.hpp"
#include "Response.hpp"

// Vérifie si la requête correspond à la route "/lorem" avec la méthode GET
bool LoremRoute::match(const Request& request) {
    return request.getVerb() == RouteVerb::GET && request.getUrl() == "/lorem";
}

// Renvoie une réponse avec une page "Lorem Ipsum"
Response LoremRoute::operator()(const Request& request) {
    // Créer le corps de la réponse
    std::string body = 
        "<html><head><title>Lorem Ipsum</title></head><body>"
        "<h1>Lorem Ipsum</h1>"
        "<p>Lorem ipsum dolor sit amet, consectetur adipiscing elit.</p>"
        "</body></html>";

    // Créer la réponse
    Response response(200, "OK", {}, body);
    response.setHeader("Content-Type", "text/html");
    response.setHeader("Content-Length", std::to_string(body.size()));  // Ajouter Content-Length
    response.setHeader("Connection", "close");  // Ajouter Connection: close

    return response;
}
