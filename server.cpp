#include "server.h"
#include "Request.hpp"
#include "Response.hpp"
#include "LoremRoute.hpp"
#include "DateTimeRoute.hpp"
#include "Router.hpp"
#include "Route.hpp"
#include "BadRequestRoute.hpp"
#include "NotFoundRoute.hpp"
#include "InternalServerErrorRoute.hpp"  // Inclure la route pour les erreurs 500
#include <asio.hpp>
#include "FaviconRoute.hpp"
namespace centralesupelec::TP2 {

Server::Server(asio::io_context& ioContext) :
    m_io{ioContext},
    m_acceptor{ioContext, asio::ip::tcp::endpoint{asio::ip::tcp::v4(), 8080}} // PORT 8080
{
    // Ajouter les routes au routeur
    m_router.addRoute(std::make_shared<LoremRoute>());
	m_router.addRoute(std::make_shared<DateTimeRoute>());
    m_router.addRoute(std::make_shared<FaviconRoute>());

}

void Server::run() {
    for (;;) // Boucle infinie tant que des clients se connectent
    {
        asio::ip::tcp::iostream stream;
        m_acceptor.accept(stream.socket());

        for (;;) // Boucle infinie tant que le client est connecté
        {
            // Lire la requête HTTP
            std::string requestLine;
            std::getline(stream, requestLine);

            // Si le client est déconnecté
            if (!stream) {
                std::cout << "Le client est déconnecté" << std::endl;
                break;
            }

            // Création d'un objet Request à partir de la requête reçue
            Request request;
            std::istringstream requestStream(requestLine);
            requestStream >> request;

            // Traiter la requête avec le routeur
            Response response = m_router.handleRequest(request);

            // Envoyer la réponse au client
            stream << response.toString();
            stream.flush(); // Assurez-vous que la réponse est envoyée
        }
        stream.close(); // Fermer la connexion explicitement
    }
}

}
int main() {
    asio::io_context ioContext;
    centralesupelec::TP2::Server server{ioContext};

    server.run(); // Démarrer le serveur
}