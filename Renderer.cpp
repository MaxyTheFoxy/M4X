#include "Renderer.h"
//#include "Game.h"
#include "raylib.h"
#include "raymath.h"
//#include "Utilities.h"
#include "rlgl.h"
#include <iostream>
#include <string>
#include <algorithm>
#include <vector>

Renderer::Renderer ( const Galaxy& galaxy )
    : galaxy ( galaxy )
{
}

void Renderer::Initialize()
{

    InitWindow ( 1280, 800, "M4X" );
    fixedsysFont = LoadFont ( "resources/FSEX302.ttf" ); // fixedsys excelsior
    SetTargetFPS ( 90 );


    //BILLBOARD SETUP
    const int scale = 4;
    const int size = 64 * scale;
    Image starCircleImg = GenImageColor ( size, size, BLANK );
    ImageDrawCircle (
        &starCircleImg,
        32 * scale,
        32 * scale,
        30 * scale, // r
        WHITE
    );

    ImageDrawCircle (
        &starCircleImg,
        32 * scale,
        32 * scale,
        25 * scale, // r
        BLANK
    );

    ImageDrawCircle (
        &starCircleImg,
        32 * scale,
        32 * scale,
        20 * scale,
        WHITE
    );

    starCircleTexture = LoadTextureFromImage ( starCircleImg );

    //CAM INIT
    camera = {{0}}; // double braces make clangd not yell at me
    camera.position = {galaxy.m_width * RENDER_SCALE * 0.1, galaxy.m_height * RENDER_SCALE * 0.1, galaxy.m_depth * RENDER_SCALE * 0.1};
    camera.target = {0.0f, 0.0f, 0.0f};
    camera.up = {0.0f, 1.0f, 0.0f};
    camera.fovy = 90.0f;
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

    ////////////////////////
    //WORLD SCAFFOLDS//
    ////////////////////////
    DrawCubeWires ( // bounding box
    {0, 0, 0},
    ( float ) ( galaxy.m_width * RENDER_SCALE ),
    ( float ) ( galaxy.m_height * RENDER_SCALE ),
    ( float ) ( galaxy.m_depth * RENDER_SCALE ),
    RED
    );
    // DrawGrid ( 10.0, ( galaxy.m_width * RENDER_SCALE * 0.1 ) ); // central plane

    ////////////////////////
    //STAR RENDERING//
    ////////////////////////

    Rectangle source =
    {
        0.0f,
        0.0f,
        ( float ) starCircleTexture.width,
        ( float ) starCircleTexture.height
    };

    // for diag
    int visibleStars = 0;
    int culledStars = 0;

    float aspectRatio =
        ( float ) GetScreenWidth() / GetScreenHeight();

    struct Billboard
    {
        const StarSystem* system;
        Vector3 position;
        float depth;
    };

    std::vector<Billboard> billboards;
    billboards.reserve ( galaxy.starSystems.size() ); // prealloc memory

    // render helper circle (hc)
    const float hcDistance = 10.0f;
    const float hcPixelRadius = 32.0f;

    // calculate world-space radius
    float radius = hcDistance * tanf ( camera.fovy * DEG2RAD * 0.5f ) * ( hcPixelRadius * 2.0f / GetScreenHeight() );



    Vector3 circlePosition = Vector3Add ( // slap it in front
                                 camera.position,
                                 Vector3Scale ( cameraForward, hcDistance )
                             );

    for ( int i = 1; i <= 8; i++ ) // concentric
        {
            DrawCircle3D (
                circlePosition,
                radius * i * 1.5,
                ( Vector3 )
            {
                1.0f, 0.0f, 0.0f
            },
            90.0f,
            {
                32, 32, 200, static_cast<unsigned char> ( 255 - i * 20 ) // dimmen
            }
            );
        }

    // MAIN RENDERING LOOP
    for ( const StarSystem& system : galaxy.starSystems )
        {
            Vector3 starPosition =
            {
                system.posx * RENDER_SCALE,
                system.posy * RENDER_SCALE,
                system.posz * RENDER_SCALE
            };

            // pass 1 collect, calc distance, store
            if ( !IsInCameraFrustum ( // drop out of the loop if star isnt visible
                        starPosition,
                        0.03f,
                        camera.position,
                        cameraForward,
                        cameraRight,
                        cameraUp,
                        camera.fovy,
                        aspectRatio ) )
                {
                    culledStars++;
                    continue;
                }

            visibleStars++;

            // camera space depth
            float depth = Vector3DotProduct ( // the result tells us the star's distance along the camera's viewing direction
                              Vector3Subtract ( starPosition, camera.position ), // vector pointing from camera to star
                              cameraForward
                          );

            billboards.push_back ( {&system, starPosition, depth} ); // now add to vector
        }

    // sort far to near
    std::sort (
        billboards.begin(),
        billboards.end(),
        [] ( const Billboard & a, const Billboard & b )
    {
        return a.depth > b.depth;
    } );

    // pass 2 render
    rlDisableDepthMask();

    for ( const Billboard& billboard : billboards )
        {
            const StarSystem& system = *billboard.system;
            Vector3 starPosition = billboard.position;

            float distance = Vector3Distance (
                                 camera.position,
                                 starPosition
                             );

            float falloff = 128.0f; // 16

            float opacity = 1.0f / (
                                1.0f + ( distance * distance ) /
                                ( falloff * falloff )
                            );

            opacity = Clamp ( opacity, 0.08f, 1.0f );

            // make stars not shrink smaller than ~1.2 pixels
            float minSize = (
                                2.4f * distance * tanf ( camera.fovy * DEG2RAD * 0.5f )
                            ) / GetScreenHeight();

            float size = fmaxf ( system.sysDotSize, minSize );

            DrawBillboardPro (
                camera,
                starCircleTexture,
                source,
                starPosition,
                cameraUp,
            {size, size},
            {0.0f, 0.0f},
            0.0f,
            Fade ( toRaylibColor ( system.sysDotColor ), opacity )
            );
        }

    EndMode3D();

    ////////////////////////
    //ONSCREEN DIAGNOSTICS//
    ////////////////////////

    std::string diagText = std::format (
                               "Total stars: {}\n" // cnt
                               "Visible stars: {}\n" // cll
                               "Culled stars: {}\n" // ^
                             //  "Stars that are too close together: {}\n" // scl
                               "Too-close stars that were removed: {}\n" // ^
                               "Position (ly): {:.2f}, {:.2f}, {:.2f}", // pos

                               // cnt
                               galaxy.starSystems.size(),

                               // cll
                               visibleStars,
                               culledStars,

                               // scl
                              // galaxy.starsThatAreTooClose,
                               galaxy.removedStars,


                               // pos
                               camera.position.x / RENDER_SCALE / KM_IN_LY,
                               camera.position.y / RENDER_SCALE / KM_IN_LY,
                               camera.position.z / RENDER_SCALE / KM_IN_LY
                           );

    DrawTextEx (
        fixedsysFont,
        diagText.c_str(),
    {32, 32},
    16,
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
    UnloadImage ( starCircleImg );
    UnloadTexture ( starCircleTexture );
    CloseWindow();
}
