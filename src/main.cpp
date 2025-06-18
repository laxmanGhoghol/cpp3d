#include "SDLGameEngine.hpp"

class MyGameEngine : public SDLGameEngine
{
public:
    MyGameEngine(int width, int height) : SDLGameEngine(width, height) {}

    void onCreate()
    {
        std::cout << "Initialized app" << std::endl;
    }

    void onUpdate(float delta)
    {
        this->drawTriangle({0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0xFF044177);
    }

    ~MyGameEngine()
    {
        std::cout << "Exiting... bye" << std::endl;
    }
};

int main(int argc, char const *argv[])
{
    SDLGameEngine *gameEngine = new MyGameEngine(800, 600);

    gameEngine->start();

    delete gameEngine;
    return 0;
}
