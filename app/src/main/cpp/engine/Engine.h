#pragma once
namespace afterline {
class Engine {
public:
    void initialize(int width, int height);
    void resize(int width, int height);
    void update(float deltaSeconds);
    void render();
    void shutdown();
private:
    int width_ = 0;
    int height_ = 0;
    float elapsedSeconds_ = 0.0F;
    bool initialized_ = false;
};
}
