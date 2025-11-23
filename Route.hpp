#ifndef ROUTE_H
#define ROUTE_H

#include "Request.hpp"  // Inclure la définition de la classe Request
#include "Response.hpp"  // Inclure la définition de la classe Request
#include <map>  // Inclure la bibliothèque pour std::map

#include <string>
#include <iostream>


class Route  {

public:
    // Constructeur
    Route() ;
    //Autres méthodes
    //virtual std::string getPath() const;
    virtual bool match(const Request& request) = 0;  // Méthode virtuelle pure
    virtual Response operator()(const Request& request) = 0;  // Méthode virtuelle pure

    };

#endif