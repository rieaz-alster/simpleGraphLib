#include "backends/opengles2/OpenGLES2Renderer.h"
#include "GLES2/gl2.h"

const char* vertexSource = R"(
	// Vertex shader source code
	attribute vec4 a_Position;
	void main() {
		gl_Position = a_Position;
	}
)";

const char* fragmentSource = R"(
	// Fragment shader source code
	precision mediump float;
	void main() {
		gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0);
	}
)";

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

	// Create program and link shaders
	uiProgramObject = glCreateProgram();
	glAttachShader(uiProgramObject, vertexShader);
	glAttachShader(uiProgramObject, fragmentShader);
	glLinkProgram(uiProgramObject);

	// Use the program
	glUseProgram(uiProgramObject);

	// TODO: Attach vertex, texture, and colors to the shader

}