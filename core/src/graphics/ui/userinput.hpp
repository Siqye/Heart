#pragma once
#include "../../graphics/API/window.hpp"
#include "../API/staticsprite.hpp"
#include "../../logger/logger.hpp"
#include <vector>
#include <functional>

namespace heartCore { namespace graphics {

	struct UserInterfaceData {
		std::shared_ptr<API::StaticSprite> sprite;
		std::function<void()> clickReacion;
		int shortcut = 0;
		bool isWorking = false;
	};

	using pairVectorSpriteToReaction = std::vector<std::pair<std::shared_ptr<API::StaticSprite>, std::shared_ptr<std::function<void()>>>>;

	class UserInput {
	private:
		std::shared_ptr<API::Window> m_contextWindow;
		//std::unordered_map<std::shared_ptr<API::StaticSprite>, std::function<void()>> m_reactionSet;
		//pairVectorSpriteToReaction m_reactionSet;
		std::vector<UserInterfaceData> m_reactionSet;
		maths::mat4 m_projectionMatrix;
	public:
		UserInput(std::shared_ptr<API::Window> context, maths::mat4 projectionMatrix);
		UserInput(const UserInput&) = default;
		UserInput(UserInput&&) = default;
		~UserInput() = default;

		UserInput& operator=(const UserInput& other) = default;
		UserInput& operator=(UserInput&& other) = default;

		void add(std::shared_ptr<API::StaticSprite> sprite, std::function<void()> reaction, int shortcut = NULL);

		void changeContext(std::shared_ptr<API::Window> context);

		void throwMouseClick(const double& x, const double& y);
		void throwButtonClick(int button);
	};

} }