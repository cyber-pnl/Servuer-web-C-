#ifndef LOREMROUTE_H
#define LOREMROUTE_H

#include "Route.hpp"
#include "Request.hpp"
#include "Response.hpp"
#include <string>

class LoremRoute : public Route {
public:
    // Constructeur

    // Surcharge de la méthode pour correspondre à la requête (GET sur "/lorem")
    bool match(const Request& request) override;

    // Surcharge de l'opérateur pour renvoyer une page "Lorem Ipsum"
    Response operator()(const Request& request)  override;

    // Méthode pour obtenir le chemin ("/lorem")

    // Méthode pour obtenir la méthode HTTP autorisée (GET)
};

#endif // LOREMROUTE_H
