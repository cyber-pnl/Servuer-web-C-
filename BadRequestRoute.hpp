#ifndef BADREQUESTROUTE_HPP
#define BADREQUESTROUTE_HPP

#include "Route.hpp"



class BadRequestRoute : public Route {
public:
    // Vérifie si la requête correspond à cette route (jamais vrai pour BadRequestRoute)
    bool match(const Request& request) override;

    // Renvoie une réponse 400 avec un message d'erreur
    Response operator()(const Request& request) override;
};

// namespace centralesupelec::TP2

#endif // BADREQUESTROUTE_HPP
