#include "backends/opengles2/OpenGLES2Renderer.h"
#include "GLES2/gl2.h"

m_vertexShader = "\
attribute highp vec4 inVertex;\n\
attribute highp vec2 inTexCoord;\n\
attribute highp vec4 inColor;\n\
uniform mediump mat4 myProjMatrix;\n\
uniform mediump mat4 myViewMatrix;\n\
varying mediump vec2 texCoord;\n\
varying mediump vec4 color;\n\
void main(void)\n\
{\n\
    gl_Position = myProjMatrix * myViewMatrix * vec4(inVertex.xyz, 1.0);\n\
    texCoord = vec2(inTexCoord.xy);\n\
    color = inColor;\n\
}";

const char* vertexSource = R"(
	// Vertex shader source code
	attribute vec4 a_Position;
	void main() {
		gl_Position = a_Position;
	}
)";

	m_fragmentShader = "\
uniform sampler2D sTexture;\n\
varying mediump vec2 texCoord;\n\
varying mediump vec4 color;\n\
uniform bool isFont;\n\
void main(void)\n\
{\n\
    gl_FragColor = texture2D(sTexture, texCoord.xy) * color;\n\
    if(isFont)\n\
    {	gl_FragColor.w = texture2D(sTexture, texCoord).r;	}\n\
}";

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