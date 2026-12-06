#include "backends/opengles2/OpenGLES2Renderer.h"

OpenGLES2Renderer::OpenGLES2Renderer() : Renderer() {
	// Constructor implementation
}

OpenGLES2Renderer::~OpenGLES2Renderer() {
	// Destructor implementation
}

void OpenGLES2Renderer::Initialize() {
	// Init shaders
	GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
	GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

	glShaderSource(vertexShader, 1, &vertexSource, nullptr);
	glShaderSource(fragmentShader, 1, &fragmentSource, nullptr);

	glCompileShader(vertexShader);
	glCompileShader(fragmentShader);
}