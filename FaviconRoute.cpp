#include "FaviconRoute.hpp"
#include "Request.hpp"
#include "Response.hpp"
#include <fstream>
#include <sstream>
#include <vector>

// Vérifie si la requête correspond à /favicon.ico avec la méthode GET
bool FaviconRoute::match(const Request& request) {
    return request.getVerb() == RouteVerb::GET && request.getUrl() == "/favicon.ico";
}

// Renvoie une réponse avec l'icône favicon
Response FaviconRoute::operator()(const Request& request) {
    // Lire le fichier favicon.ico (assurez-vous que ce fichier existe dans le répertoire du projet)
    std::ifstream faviconFile("favicon.ico", std::ios::binary);

    if (!faviconFile.is_open()) {
        // Si le fichier favicon.ico est introuvable, retourner une réponse 404
        std::string body = 
            "<html><head><title>404 Not Found</title></head><body>"
            "<h1>404 Not Found</h1>"
            "<p>Favicon not found.</p>"
            "</body></html>";

        Response response(404, "Not Found", {}, body);
        response.setHeader("Content-Type", "text/html");
        response.setHeader("Content-Length", std::to_string(body.size()));
        response.setHeader("Connection", "close");

        return response;
    }

    // Lire le fichier en mémoire
    std::vector<char> buffer((std::istreambuf_iterator<char>(faviconFile)), std::istreambuf_iterator<char>());
    std::string faviconData(buffer.begin(), buffer.end());

    // Créer la réponse avec le fichier favicon.ico
    Response response(200, "OK", {}, faviconData);
    response.setHeader("Content-Type", "image/x-icon");
    response.setHeader("Content-Length", std::to_string(faviconData.size()));
    response.setHeader("Connection", "close");

    return response;
}
