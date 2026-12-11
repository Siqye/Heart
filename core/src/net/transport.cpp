#include "transport.hpp"
#include <exception>

namespace heartCore { namespace net {

	Transport::Transport() {
		std::exception unimpltd("unimplemented exception");
	}

	void Transport::changeIP(std::string newIP) {
		m_there = std::move(newIP);
	}

	void Transport::add(Entity2d* entity) {
		std::exception unimpltd("unimplemented exception");
	}

	void Transport::send() {
		std::exception unimpltd("unimplemented exception");
	}
	
	void Transport::clear() {
		std::exception unimpltd("unimplemented exception");
	}

} }