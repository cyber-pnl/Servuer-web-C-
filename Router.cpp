#include "Request.hpp"
#include "Response.hpp"
#include "LoremRoute.hpp"
#include "DateTimeRoute.hpp"
#include "Router.hpp"
#include "BadRequestRoute.hpp"
#include "NotFoundRoute.hpp"
#include "InternalServerErrorRoute.hpp"
#include "FaviconRoute.hpp"  // Inclure la route pour les erreurs 500
Response Router::handleRequest(const Request& request) {
    try {
        // Vérifier si la requête est mal formée
        if (request.isMalformed()) {
            BadRequestRoute badRequestRoute;
            return badRequestRoute(request); // Retourner 400 Bad Request
        }

        // Parcourir les routes pour trouver une correspondance
        for (const auto& route : m_routes) {
            if (route->match(request)) {
                return (*route)(request); // Appeler la route appropriée
            }
        }

        // Si aucune route ne correspond, retourner 404 Not Found
        NotFoundRoute notFoundRoute;
        return notFoundRoute(request); // Retourner 404 Not Found
    } catch (...) {
        InternalServerErrorRoute internalServerErrorRoute;
        return internalServerErrorRoute(request); // Retourner 500 Internal Server Error
    }
}
void Router::addRoute(std::shared_ptr<Route> route) {
    m_routes.push_back(route);
}
