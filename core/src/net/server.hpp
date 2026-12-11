#pragma once
#include <vector>
#include "senddata.hpp"

namespace heartCore { namespace net {
	class Client;
	
	struct TrueData {
		std::vector<Entity2d> entities;
		std::string message;
		CommunicationCode code;
	};

	class Server {
	private:
		SendData m_sendData;
		std::vector<Client> m_clients;
	public:
	};
} }