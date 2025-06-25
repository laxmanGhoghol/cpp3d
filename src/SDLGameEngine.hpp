#include <SDL2/SDL.h>
#include <iostream>
#include <algorithm>
#include <vector>

struct vec3d
{
    float x, y, z;
};

struct Vertex
{
    vec3d pos; // position
    // vec3d normal;    // normal
    // vec2d uv;        // uv
    // uint32_t color;  //color
};

struct mat4
{
    float m[4][4] = {0};
};


struct Vector4D{
    float val[4] = {0};


    Vector4D(vec3d v, float w){
        val[0] = v.x;
        val[1] = v.y;
        val[2] = v.z;
        val[3] = w;
    }

    Vector4D(){}


    float& operator[](int i){
        return val[i];
    }

};

Vector4D operator*( const mat4& m, const Vector4D& v){
    Vector4D result;
    for(int i = 0; i < 4; i++){
        for(int j = 0; j < 4; j++){
            result[i] += m.m[i][j] * v.val[j];
        }
    }
    return result;
};

class Mesh
{
public:
    std::vector<Vertex> vertices;
    std::vector<uint16_t> indices;

    Mesh(std::vector<Vertex> vertices, std::vector<u_int16_t> indices)
    {
        this->vertices = vertices;
        this->indices = indices;
    }

    void scale(float x, float y, float z){
            mat4 m = {0.0f};
            m.m[0][0] = x;
            m.m[1][1] = y;
            m.m[2][2] = z;
            m.m[3][3] = 1.0f;

        for(Vertex& v : vertices){
            Vector4D temp(v.pos, 1.0f);
            Vector4D v1 = m * temp;
            v.pos.x = v1.val[0];
            v.pos.y = v1.val[1];
            v.pos.z = v1.val[2];
        }
    }
};

class SDLGameEngine
{
    int width, height;
    uint32_t *framebuffer;
    SDL_Renderer *renderer;
    SDL_Texture *screenTexture;
    SDL_Window *window;

    void initialize()
    {
        // Initialize SDL
        if (SDL_Init(SDL_INIT_VIDEO) < 0)
        {
            std::cerr << "SDL could not initialize! SDL_Error: " << SDL_GetError() << std::endl;
            exit(1);
        }

        // Create a window
        window = SDL_CreateWindow(
            "SDL2 Simple Pixel",
            SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
            this->width, this->height, SDL_WINDOW_SHOWN);
        if (!window)
        {
            std::cerr << "Window could not be created! SDL_Error: " << SDL_GetError() << std::endl;
            SDL_Quit();
            exit(1);
        }

        // Create a renderer
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
        if (!renderer)
        {
            std::cerr << "Renderer could not be created! SDL_Error: " << SDL_GetError() << std::endl;
            SDL_DestroyWindow(window);
            SDL_Quit();
            exit(1);
        }

        screenTexture = SDL_CreateTexture(
            renderer, SDL_PIXELFORMAT_ARGB8888,
            SDL_TEXTUREACCESS_STREAMING, width, height);
    }
    void putPixel(uint32_t *framebuffer, int x, int y, uint32_t color)
    {
        if (x >= 0 && x < this->width && y >= 0 && y < this->height)
            framebuffer[y * this->width + x] = color;
    }
    bool insideTriangle(float px, float py, const vec3d &v0, const vec3d &v1, const vec3d &v2)
    {
        float dX = px - v2.x;
        float dY = py - v2.y;
        float dX21 = v2.x - v1.x;
        float dY12 = v1.y - v2.y;
        float D = dY12 * (v0.x - v2.x) + dX21 * (v0.y - v2.y);
        float s = dY12 * dX + dX21 * dY;
        float t = (v2.y - v0.y) * dX + (v0.x - v2.x) * dY;
        if (D < 0)
            return (s <= 0) && (t <= 0) && (s + t >= D);
        return (s >= 0) && (t >= 0) && (s + t <= D);
    }
    void scaleX(float &x)
    {
        x = (x + 1.0f) * 0.5f * this->width;
    }

    void scaleY(float &y)
    {
        y = (1.0f - y) * 0.5f * this->height;
    }

public:
    SDLGameEngine(int width, int height)
    {
        this->width = width;
        this->height = height;

        framebuffer = new uint32_t[width * height];

        this->initialize();
    }

    void start()
    {
        this->onCreate();
        this->update();
    }

    void update()
    {
        bool quit = false;
        SDL_Event e;
        Uint32 lastTime = SDL_GetTicks(); // in milliseconds

        while (!quit)
        {
            Uint32 currentTime = SDL_GetTicks();
            float delta = (currentTime - lastTime) / 1000.0f; // convert to seconds
            lastTime = currentTime;

            // check event queue
            while (SDL_PollEvent(&e) != 0)
            {
                if (e.type == SDL_QUIT)
                {
                    quit = true;
                }
                if (e.type == SDL_KEYDOWN)
                {
                    std::cout << "Key Pressed: " << std::endl;
                }
            }

            onUpdate(delta);

            SDL_UpdateTexture(screenTexture, nullptr, framebuffer, this->width * sizeof(uint32_t));
            SDL_RenderClear(renderer);
            SDL_RenderCopy(renderer, screenTexture, nullptr, nullptr);
            SDL_RenderPresent(renderer);
        }
    }

    void virtual onCreate() = 0;
    void virtual onUpdate(float delta) = 0;

    void drawTriangle(vec3d v0, vec3d v1, vec3d v2, uint32_t color = 0xFF044177)
    {

        scaleX(v0.x);
        scaleY(v0.y);

        scaleX(v1.x);
        scaleY(v1.y);

        scaleX(v2.x);
        scaleY(v2.y);

        // Bounding box
        int minX = std::max(0, (int)std::floor(std::min({v0.x, v1.x, v2.x})));
        int maxX = std::min(this->width - 1, (int)std::ceil(std::max({v0.x, v1.x, v2.x})));
        int minY = std::max(0, (int)std::floor(std::min({v0.y, v1.y, v2.y})));
        int maxY = std::min(this->height - 1, (int)std::ceil(std::max({v0.y, v1.y, v2.y})));

        for (int y = minY; y <= maxY; ++y)
        {
            for (int x = minX; x <= maxX; ++x)
            {
                if (insideTriangle(x + 0.5f, y + 0.5f, v0, v1, v2))
                {
                    putPixel(framebuffer, x, y, color);
                }
            }
        }
    }

    void renderMesh(Mesh &mesh)
    {
        for (size_t i = 0; i < mesh.indices.size(); i += 3)
        {
            Vertex &v0 = mesh.vertices[mesh.indices[i]];
            Vertex &v1 = mesh.vertices[mesh.indices[i + 1]];
            Vertex &v2 = mesh.vertices[mesh.indices[i + 2]];

            this->drawTriangle(v0.pos, v1.pos, v2.pos);
        }
    }
    virtual ~SDLGameEngine()
    {
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
    }
};