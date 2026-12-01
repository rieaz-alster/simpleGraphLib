/* 

Main entry point of the simpleGraph library.
It holds the renderer, the actual thingie that do the real work of rendering the graph.

*/

#include "simpleGraph.h"
#include "config.h"

// #if GRAPHLIB_BACKEND == GRAPHLIB_BACKEND_VECTOR
//     #include "backends/vector/VectorRenderer.h"

// #elif GRAPHLIB_BACKEND == GRAPHLIB_BACKEND_OPENGL
//     #include "backends/opengl/GlRenderer.h"

#if GRAPHLIB_BACKEND == GRAPHLIB_BACKEND_OPENGLES
    #include "backends/opengles/OpenGLESRenderer.h"

#endif

SimpleGraph::SimpleGraph()
{

}

SimpleGraph::~SimpleGraph()
{

}

void SimpleGraph::Initialize()
{

}

Renderer* SimpleGraph::CreateRenderer()
{
// #if GRAPHLIB_BACKEND == GRAPHLIB_BACKEND_VECTOR
//     #include "backends/vector/VectorRenderer.h"

// #elif GRAPHLIB_BACKEND == GRAPHLIB_BACKEND_OPENGL
//     #include "backends/opengl/GlRenderer.h"

#if GRAPHLIB_BACKEND == GRAPHLIB_BACKEND_OPENGLES
    return std::make_unique<OpenGLESRenderer>();
#endif

    return renderer;
}

