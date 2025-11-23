#ifndef FAVICONROUTE_HPP
#define FAVICONROUTE_HPP

#include "Route.hpp"
#include "Request.hpp"
#include "Response.hpp"

class FaviconRoute : public Route {
public:
    // Vérifie si la requête correspond à la route /favicon.ico
    bool match(const Request& request) override;

    // Renvoie une réponse avec le favicon
    Response operator()(const Request& request) override;
};

#endif // FAVICONROUTE_HPP
