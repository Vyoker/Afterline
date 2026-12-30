#include "Engine.h"
#include <GLES3/gl3.h>
#include <algorithm>
namespace afterline {
void Engine::initialize(int width, int height) {
    initialized_ = true;
    glClearColor(0.075F, 0.090F, 0.075F, 1.0F);
    resize(width, height);
}
void Engine::resize(int width, int height) {
    width_ = std::max(width, 0);
    height_ = std::max(height, 0);
    if (width_ > 0 && height_ > 0) glViewport(0, 0, width_, height_);
}
void Engine::update(float deltaSeconds) {
    if (!initialized_) return;
    elapsedSeconds_ += std::clamp(deltaSeconds, 0.0F, 0.1F);
}
void Engine::render() {
    if (!initialized_) return;
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
void Engine::shutdown() { initialized_ = false; elapsedSeconds_ = 0.0F; }
}
