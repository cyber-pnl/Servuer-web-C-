#include "DateTimeRoute.hpp"
#include <iomanip> // Ajouté pour std::put_time
// Vérifie si la requête correspond à la route "/datetime" avec la méthode GET
bool DateTimeRoute::match(const Request& request) {
    return request.getVerb() == RouteVerb::GET && request.getUrl().find("/datetime") == 0;
}

// Renvoie une réponse avec la date et l'heure dans la langue spécifiée
Response DateTimeRoute::operator()(const Request& request) {
    // Extraire le paramètre de langue de l'URL
    std::string url = request.getUrl();
    std::string lang = url.substr(url.find("?lang=") + 6); // Supposons que l'URL est sous la forme "/datetime?lang=fr"

    // Obtenir la date et l'heure actuelles
    std::time_t t = std::time(nullptr);
    std::tm* localTime = std::localtime(&t);

    // Formatage de la date et de l'heure selon la langue
    std::ostringstream oss;
    if (lang == "fr") {
        oss << "Date et heure: " << std::put_time(localTime, "%d/%m/%Y %H:%M:%S");
    } else if (lang == "en") {
        oss << "Date and Time: " << std::put_time(localTime, "%m/%d/%Y %I:%M:%S %p");
    } else {
        oss << "Unsupported language. Please use 'fr' or 'en'.";
    }

    Response response(200, "OK", {}, oss.str());
    response.setHeader("Content-Type", "text/plain");
    response.setHeader("Content-Length", std::to_string(oss.str().size()));
    return response;
}
