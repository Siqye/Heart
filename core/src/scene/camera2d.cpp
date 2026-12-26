#include "camera2d.hpp"
#include <algorithm>

namespace heartCore {
	Camera2d::Camera2d() = default;

	Camera2d::Camera2d(maths::vec2 initialPosition) 
		: m_position(initialPosition)
	{ }

	void Camera2d::moveTo(maths::vec2 newPosition) {
		m_position = newPosition;
	}

	void Camera2d::setViewportSize(maths::vec2 size) {
		if (size.x > 0.0f && size.y > 0.0f)
			m_viewportSize = size;
	}

	void Camera2d::pan(maths::vec2 screenDelta) {
		m_position += screenDelta / maths::vec2(-m_zoom, m_zoom);
	}

	void Camera2d::zoom(float factor) {
		if (factor > 0.0f)
			m_zoom = std::clamp(m_zoom * factor, 0.05f, 256.0f);
	}

	void Camera2d::zoomAt(maths::vec2 cursor, float factor) {
		const auto before = screenToWorld(cursor);
		zoom(factor);
		m_position += before - screenToWorld(cursor);
	}

	maths::vec2 Camera2d::screenToWorld(maths::vec2 screen) const {
		const auto screenCenter = m_viewportSize / maths::vec2(2.0f, 2.0f);
		return m_position + (screen - screenCenter) / maths::vec2(m_zoom, m_zoom);
	}

	maths::vec2 Camera2d::worldToScreen(maths::vec2 world) const {
		return (world - m_position) * maths::vec2(m_zoom, m_zoom)
			+ m_viewportSize / maths::vec2(2.0f, 2.0f);
	}

	maths::mat4 Camera2d::projection() const {
		const maths::vec2 topLeft = screenToWorld({0.0f, 0.0f});
		const maths::vec2 bottomRight = screenToWorld(m_viewportSize);
		return maths::mat4::orthographic(topLeft.x, bottomRight.x,
			bottomRight.y, topLeft.y, 10.0f, 0.0f);
	}
}
