#ifndef NOT_FOUND_ROUTE_HPP
#define NOT_FOUND_ROUTE_HPP

#include "Route.hpp"
#include "Request.hpp"
#include "Response.hpp"

class NotFoundRoute : public Route {
public:
    // Vérifie si la requête correspond à cette route
    bool match(const Request& request) override;

    // Renvoie une réponse 404 avec un message d'erreur
    Response operator()(const Request& request) override;
};

#endif // NOT_FOUND_ROUTE_HPP
