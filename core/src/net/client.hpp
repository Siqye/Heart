#pragma once
#include "transport.hpp"
#include "server.hpp"

namespace heartCore { namespace net {
	class Client {
	private:
		Transport m_transport;
		Server m_server;
	public:
	};
} }