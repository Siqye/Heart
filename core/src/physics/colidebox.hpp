#pragma once
#include "../maths/maths.hpp"

#define MEDIUM_DENSITY_FLOAT 0.3f
#define MEDIUM_DENSITY_DOUBLE 0.3
#define POTENTIAL_LENGHT 3.0f

namespace heartCore { namespace physics {
	struct ColideBox2d {
		maths::vec2& min; // position
		maths::vec2& size;
		maths::vec2 max; // position + size

		float weight;
		maths::vec2 speed;

		float maxSpeed;

		ColideBox2d(maths::vec2& position, maths::vec2& size, float weight, float maxSpeed);

		static bool checkAABB(const ColideBox2d& first, const ColideBox2d& second);

		void calculateAABB(ColideBox2d& other);
		void calculateOBB(ColideBox2d& other);
		bool checkPotential(ColideBox2d& other);
		void impulse(maths::vec2 direction, float power);

		void update();

		void setWeight(float weight);
		void setMaxSpeed(float speed);
		//void setPosition(maths::vec2 position);
		void setSpeed(maths::vec2 speed);
	};
} }