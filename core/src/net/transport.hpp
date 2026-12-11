#pragma once
#include "senddata.hpp"

namespace heartCore { namespace net {
	class Transport {
	private:
		// ip
		std::string m_there;
		// mail
		SendData m_dataToSend;
	public:
		Transport();

		void changeIP(std::string newIP);

		void add(Entity2d* entity);
		void send();
		// cleans the dataToSend automaticly calls at the end of Transport::send()
		void clear();

		inline const std::string& getIP() { return m_there; }
	};
} }