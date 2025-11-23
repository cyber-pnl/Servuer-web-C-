#ifndef ROUTER_HPP
#define ROUTER_HPP

#include <vector>
#include <memory>
#include "Request.hpp"
#include "Response.hpp"
#include "Route.hpp" // Assurez-vous d'avoir une classe de base Route


class Router {
public:
    // Ajoute une route à la liste des routes
    void addRoute(std::shared_ptr<Route> route);

    // Traite la requête en testant les routes
    Response handleRequest(const Request& request);

private:
    std::vector<std::shared_ptr<Route>> m_routes; // Liste des routes
};



#endif // ROUTER_HPP
