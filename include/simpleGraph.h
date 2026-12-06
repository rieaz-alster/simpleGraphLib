#ifndef SIMPLEGRAPH_H
#define SIMPLEGRAPH_H

#include "renderer.h"
#include <memory>

class SimpleGraph {
public:
    SimpleGraph();
    ~SimpleGraph();

    void Initialize();

protected:
    std::unique_ptr<Renderer> CreateRenderer();


private:
    std::unique_ptr<Renderer> renderer;
};

#endif // SIMPLEGRAPH_H