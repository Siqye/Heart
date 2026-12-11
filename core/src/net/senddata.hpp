#pragma once
#include "../scene/entity2d.hpp"

namespace heartCore {
	enum class CommunicationCode {
		NO_MESSAGE = -1,
		DATA_SEND,
		DATA_ERROR,
		DATA_WARNING,
		DATA_DESYNC,
		COMMUNICATION_ERROR
	};

	// полная хуятина
	struct SendData {
		std::vector<Entity2d> others;
		std::string message;
		CommunicationCode code;
	};
}