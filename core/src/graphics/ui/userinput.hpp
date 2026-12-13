#pragma once
#include "../../graphics/API/window.hpp"
#include "../API/staticsprite.hpp"
#include <unordered_map>
#include <functional>

namespace heartCore { namespace graphics {

	class UserInput {
	private:
		std::shared_ptr<API::Window> m_contextWindow;
		std::unordered_map<std::shared_ptr<API::StaticSprite>, std::function<void()>> m_reactionSet;
	public:
		UserInput(std::shared_ptr<API::Window> context);
		UserInput(const UserInput&) = default;
		UserInput(UserInput&&) = default;
		~UserInput() = default;

		UserInput& operator=(const UserInput& other) = default;
		UserInput& operator=(UserInput&& other) = default;

		void changeContext(std::shared_ptr<API::Window> context);

		void throwMouseClick(const double& x, const double& y);
		void throwButtonClick(int button);
	};

} }