#ifndef INTERNAL_SERVER_ERROR_ROUTE_HPP
#define INTERNAL_SERVER_ERROR_ROUTE_HPP

#include "Route.hpp"
#include "Response.hpp"
#include "Request.hpp"


class InternalServerErrorRoute : public Route {
public:
    // Vérifie si la requête correspond à cette route (jamais vrai pour InternalServerErrorRoute)
    bool match(const Request& request) override;

    // Renvoie une réponse 500 avec un message d'erreur
    Response operator()(const Request& request) override;
};

 // namespace centralesupelec::TP2

#endif // INTERNAL_SERVER_ERROR_ROUTE_HPP
