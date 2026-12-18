#ifndef RENDERER_H_INCLUDED
#define RENDERER_H_INCLUDED
#include "raylib.h"
#include "Game.h"

class Renderer
{
public:
    Renderer(const Galaxy& galaxy);

    void Initialize();
    void Clear();
    void Draw();
    void Present();
    void Shutdown();

private:
    const Galaxy& galaxy;
    Font fixedsysFont;
    Camera3D camera;
    Image starCircleImg;
    Texture2D starCircleTexture;
};

#endif // RENDERER_H_INCLUDED
