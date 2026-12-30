//#define TEST3D

#ifndef TEST3D
#include "src/test.hpp"

int main()
{
	heartCore::Game game(1280, 720, "my first c++ game");

	game.play();
	return 0;
}

#else

#include "src/graphics/API/window.hpp"
#include "src/graphics/API/renderer3d.hpp"
#include "src/graphics/API/shader.hpp"

using namespace heartCore;
using namespace graphics;
using namespace API;

int main() {
	Window window(800, 600, "3dtest");

	Shader shader("src/shader/basic3dVert.glsl", "src/shader/basic3dFrag.glsl");

	shader.bind();
	shader.setUniformMat4f("projection", maths::mat4::perspective(90, 4.0f / 3.0f, 0.1f, 50.0f));

	Renderer3d renderer;

	Object3d object(maths::vec3(-2.5f, -2.5f, -5.0f), maths::vec3(1.0f, 1.0f, 1.0f), maths::vec4(1, 0, 1, 1));
	
	while (window.close()) {
		window.clear();

		renderer.begin();
		renderer.submit(&object);
		renderer.end();
		renderer.draw();

		window.update();
	}
}

#endif