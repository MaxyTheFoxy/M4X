#ifndef RENDERER_H_INCLUDED
#define RENDERER_H_INCLUDED
#include "raylib.h"
#include "Game.h"
#include <raymath.h>

class Renderer
{
public:
    Renderer ( const Galaxy& galaxy );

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

    // CULLING STUFF
    bool IsInCameraFrustum ( // frankensteined from example code......seems to work.......
        Vector3 position,
        float radius,
        Vector3 cameraPosition,
        Vector3 cameraForward,
        Vector3 cameraRight,
        Vector3 cameraUp,
        float fovY,
        float aspectRatio
    )
    {
        Vector3 toObject = Vector3Subtract ( position, cameraPosition ); // calculate its position relative to the camera

        float depth = Vector3DotProduct ( toObject, cameraForward );

        if ( depth < -radius ) // if its behind, don't render
            return false;

        // calculate the frustum dimensions at a given depth

        float projectedDepth = fmaxf ( depth, 0.0f ); // objects intersecting the camera plane clamp the projected depth when calculating the frustum dimensions
        float halfHeight =
            projectedDepth * tanf ( fovY * DEG2RAD * 0.5f );

        float halfWidth = halfHeight * aspectRatio;

        float horizontal = Vector3DotProduct ( toObject, cameraRight );
        float vertical = Vector3DotProduct ( toObject, cameraUp );

        // too far to the side
        if ( fabsf ( horizontal ) > halfWidth + radius )
            return false;

        // too far up and down
        if ( fabsf ( vertical ) > halfHeight + radius )
            return false;

        return true;
    }
};

#endif // RENDERER_H_INCLUDED
