#ifndef DATETIME_ROUTE_HPP
#define DATETIME_ROUTE_HPP

#include "Route.hpp"
#include "Request.hpp"
#include "Response.hpp"
#include <string>
#include <ctime>
#include <locale>
#include <codecvt>
#include <sstream>

class DateTimeRoute : public Route {
public:
    bool match(const Request& request);
    Response operator()(const Request& request);
};

#endif // DATETIME_ROUTE_HPP
