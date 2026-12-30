#pragma once
#include <glew.h>
#include <vector>
#include "../../maths/maths.hpp"
#include <cstddef>
#include "fontmanager.hpp"
#include "../../utils/char_loader.h"
#include "../../config.h"

namespace heartCore { namespace graphics { 
	namespace API {
	class StaticSprite;
	struct VertexData2d;
	class Texture;

	class Renderer2D {
	protected:
		GLuint VAO, VBO, IBO;

		std::vector<maths::mat4> m_transformStack;
		const maths::mat4* m_transformBack;

		FontManager m_fontManager;
		float m_textYSign = 1.0f;
	public:
		Renderer2D() {}
		~Renderer2D() {}

		virtual inline void push(const maths::mat4& matrix, bool override = false) {
			if (override) m_transformStack.push_back(matrix);

			else m_transformStack.push_back(m_transformStack.back() * matrix);

			m_transformBack = &m_transformStack.back();
		}

		virtual inline void pop() {
			if (m_transformStack.size() > 1) m_transformStack.pop_back();
			m_transformBack = &m_transformStack.back();
		}

		virtual void begin() {}
		void setTextYAxisDown(bool yAxisDown) { m_textYSign = yAxisDown ? -1.0f : 1.0f; }
		virtual void submit(const StaticSprite* sprite) = 0;
		virtual void submitText(std::string text, float scale, maths::vec2 position, maths::vec4 col, const std::string& font) = 0;
		virtual void end() {}
		virtual void draw() = 0;
	};
	}
} }
