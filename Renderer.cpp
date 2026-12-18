#include "Renderer.h"
//#include "Game.h"
#include "raylib.h"
//#include "raymath.h" readd when needed
//#include "Utilities.h"
#include "rlgl.h"
#include <iostream>


Renderer::Renderer ( const Galaxy& galaxy )
    : galaxy ( galaxy )
{
}

void Renderer::Initialize()
{

    InitWindow ( 800, 600, "M4X" );
    fixedsysFont = LoadFont ( "resources/FSEX302.ttf" ); // fixedsys excelsior
    SetTargetFPS ( 60 );

    // camera stuff
    camera = {{0}}; // double braces make clangd not yell at me
    camera.position = {galaxy.m_width * RENDER_SCALE, galaxy.m_height * RENDER_SCALE + 3, galaxy.m_depth * RENDER_SCALE};
    camera.target = {0.0f, 0.0f, 0.0f};
    camera.up = {0.0f, 1.0f, 0.0f};
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    std::cout << "\n\nRenderer initialized\n";
}

void Renderer::Clear()
{
    std::cout << "Clearing screen\n";
}

void Renderer::Draw()
{
    BeginDrawing();

    ClearBackground ( BLACK );

    UpdateCamera ( &camera, CAMERA_ORBITAL );

    BeginMode3D ( camera );

    // scaffolding

    DrawCubeWires (
    {0, 0, 0},
    ( float ) ( galaxy.m_width * RENDER_SCALE ),
    ( float ) ( galaxy.m_height * RENDER_SCALE ),
    ( float ) ( galaxy.m_depth * RENDER_SCALE ),
    RED
    );
    DrawGrid ( 10.0, ( galaxy.m_width * RENDER_SCALE * 0.1 ) );

    // render the stars
    for ( const StarSystem& system : galaxy.starSystems )
        {
            DrawSphere ( {system.posx * RENDER_SCALE, system.posy * RENDER_SCALE, system.posz * RENDER_SCALE}, 0.1, YELLOW );
        }

    EndMode3D();

    DrawTextEx (
        fixedsysFont,
        "Galaxy preview",
    {100, 50},
    32,
    2,
    RAYWHITE
    );

    EndDrawing();
}

void Renderer::Present()
{


    std::cout << "Presenting frame\n";
}

void Renderer::Shutdown()
{
    // remember to unload everything
    UnloadFont ( fixedsysFont );
    CloseWindow();
}
