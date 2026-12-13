#pragma once
#include "../../graphics/API/window.hpp"

namespace heartCore { namespace graphics {

	class UserInput {
	private:
		std::shared_ptr<API::Window> m_context;
	public:
		UserInput(std::shared_ptr<API::Window> context);
		UserInput(const UserInput&) = default;
		UserInput(UserInput&&) = default;
		~UserInput() = default;

		UserInput& operator=(const UserInput& other) = default;
		UserInput& operator=(UserInput&& other) = default;

		
	};

} }