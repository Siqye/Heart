#pragma once
#include "../maths/maths.hpp"

namespace heartCore {
	class Camera2d {
	private:
		maths::vec2 m_position;
		maths::vec2 m_viewportSize{1.0f, 1.0f};
		float m_zoom = 1.0f;
		
	public:
		Camera2d();
		Camera2d(maths::vec2 initialPosition);

		void moveTo(maths::vec2 newPosition);
		void setViewportSize(maths::vec2 size);
		void pan(maths::vec2 screenDelta);
		void zoom(float factor);
		void zoomAt(maths::vec2 cursor, float factor);

		// Coordinates start at the top-left, and Y increases downward.
		maths::vec2 screenToWorld(maths::vec2 screen) const;
		maths::vec2 worldToScreen(maths::vec2 world) const;
		maths::mat4 projection() const;
	};
}
