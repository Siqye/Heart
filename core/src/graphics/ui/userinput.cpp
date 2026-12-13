#include "userinput.hpp"

namespace heartCore { namespace graphics { 
	UserInput::UserInput(std::shared_ptr<API::Window> context)
		: m_contextWindow(m_contextWindow)
	{

	}

	void UserInput::changeContext(std::shared_ptr<API::Window> context) {
		m_contextWindow = context;
	}

	void UserInput::throwMouseClick(const double& x, const double& y) {
		
	}

	void UserInput::throwButtonClick(int button) {
	
	}

} }