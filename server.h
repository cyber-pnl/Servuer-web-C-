#include "asio.hpp"
#include "Router.hpp"
namespace centralesupelec::TP2
{
using asio::ip::tcp;

class Server
{
private:
	asio::io_context& m_io;
	tcp::acceptor m_acceptor;
    Router m_router; // Instance du routeur
	constexpr static int PORT = 8080;

public:
	explicit Server(asio::io_context& ioContext);
	void run();
};

}
