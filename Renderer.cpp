#include "Renderer.h"
//#include "Game.h"
#include "raylib.h"
#include "raymath.h"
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

    // set up star billboard
    Image starCircleImg = GenImageColor ( 64, 64, BLANK ); // empty img

    ImageDrawCircle ( &starCircleImg, 32, 32, 30, YELLOW ); // draw yellow circle onto it

    starCircleTexture = LoadTextureFromImage ( starCircleImg ); // send to gpu

    // camera stuff
    camera = {{0}}; // double braces make clangd not yell at me
    camera.position = {galaxy.m_width * RENDER_SCALE * 0.1, galaxy.m_height * RENDER_SCALE * 0.1, galaxy.m_depth * RENDER_SCALE * 0.1};
    camera.target = {0.0f, 0.0f, 0.0f};
    camera.up = {0.0f, 1.0f, 0.0f};
    camera.fovy = 60.0f;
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
    // DisableCursor();
    UpdateCamera ( &camera, CAMERA_FREE );

    BeginMode3D ( camera );
    // important vars
    Vector3 cameraForward = Vector3Normalize ( // get where we're looking at
                                Vector3Subtract ( camera.target, camera.position )
                            );

    // camera's horizontal/right direction
    Vector3 cameraRight = Vector3Normalize (
                              Vector3CrossProduct ( cameraForward, camera.up )
                          );

// camera's actual vertical/up direction
    Vector3 cameraUp = Vector3Normalize (
                           Vector3CrossProduct ( cameraRight, cameraForward )
                       );

    // scaffolding
    DrawCubeWires ( // bounding box
    {0, 0, 0},
    ( float ) ( galaxy.m_width * RENDER_SCALE ),
    ( float ) ( galaxy.m_height * RENDER_SCALE ),
    ( float ) ( galaxy.m_depth * RENDER_SCALE ),
    RED
    );
    // DrawGrid ( 10.0, ( galaxy.m_width * RENDER_SCALE * 0.1 ) ); // central plane

    // render helper circle (hc)
    const float hcDistance = 10.0f;
    const float hcPixelRadius = 60.0f;

    // calculate world-space radius
    float radius = hcDistance * tanf ( camera.fovy * DEG2RAD * 0.5f ) * ( hcPixelRadius * 2.0f / GetScreenHeight() );



    Vector3 circlePosition = Vector3Add ( // slap it in front
                                 camera.position,
                                 Vector3Scale ( cameraForward, hcDistance )
                             );

    for ( int i = 1; i <= 16; i++ ) // concentric
        {
            DrawCircle3D (
                circlePosition,
                radius * i,
                ( Vector3 )
            {
                1.0f, 0.0f, 0.0f
            },
            90.0f,
            BLUE
            );
        }

// todo add sticks

    // render the stars
    Rectangle source =
    {
        0.0f,
        0.0f,
        ( float ) starCircleTexture.width,
        ( float ) starCircleTexture.height
    };

    for ( const StarSystem& system : galaxy.starSystems )
        {

            Vector3 starPosition =
            {
                system.posx * RENDER_SCALE,
                system.posy * RENDER_SCALE,
                system.posz * RENDER_SCALE
            };

            float distance = Vector3Distance ( camera.position, starPosition );

            float falloff = 8.0f;
            float opacity = 1.0f / ( // inverse square based falloff
                                1.0f + ( distance * distance ) / ( falloff * falloff )
                            );
            opacity = Clamp ( opacity, 0.08f, 1.0f ); // prevent stars from disappearing completely

            DrawBillboardPro ( // so they billboard vertically too
                camera,
                starCircleTexture,
                source,
                starPosition,
                cameraUp,
            {0.02f, 0.02f},
            {0.0f, 0.0f},
            0.0f,
            Fade ( YELLOW, opacity )
            );
        }

    EndMode3D();
    /*
        DrawTextEx (
            fixedsysFont,
            "Galaxy preview",
        {100, 50},
        32,
        2,
        RAYWHITE
        );
    */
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
    UnloadImage ( starCircleImg );
    UnloadTexture ( starCircleTexture );
    CloseWindow();
}
