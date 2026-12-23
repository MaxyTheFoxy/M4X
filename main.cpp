/*
███╗   ███╗██╗  ██╗██╗  ██╗
████╗ ████║██║  ██║╚██╗██╔╝
██╔████╔██║███████║ ╚███╔╝
██║╚██╔╝██║╚════██║ ██╔██╗
██║ ╚═╝ ██║     ██║██╔╝ ██╗
╚═╝     ╚═╝     ╚═╝╚═╝  ╚═╝

(Max's 4X)
(fonts: ANSI Shadow, Calvin S)
----------------------------------------------------
╔╦╗╔═╗╔╦╗╔═╗
 ║ ║ ║ ║║║ ║
 ╩ ╚═╝═╩╝╚═╝
    1. Scale stars more sensibly when rendering
    2. Implement Gaussians for stars
    3. Double star systems!
    2. Figure out a better way to do todos?
----------------------------------------------------
╔═╗┬ ┬┌─┐┌┐┌┌─┐┌─┐┬  ┌─┐┌─┐
║  ├─┤├─┤││││ ┬├┤ │  │ ││ ┬
╚═╝┴ ┴┴ ┴┘└┘└─┘└─┘┴─┘└─┘└─┘
    - 260926: created this file with some dummy code
    - 131126: returned to the file, added our library, changed dummy code
    - 281126: v0.0.1 ! did some groundwork: made class Galaxy, class StarSystem. added calculation of approx amount of stars in a given galaxy
    - 101226: worked more on galaxy generator, added perlin noise etc
    - 121226: reorganized slightly
    - 141226: made a window with dummy text, did some work on resource framework
    - 181226: the galaxy renderer is now semi-usable! still have placeholder stuff
    - 191226: added onscreen diagnostics. added culling. began work on galaxy shapes
    - 201226: 2-pass star rendering. colored stars. stellar evolution modeled now
    - 211226: further improved rendering (scale bigger, stars no longer shrink smaller than 1 pixel), stars are no longer solid circles, added central black hole, some other small improvements. spiral galaxies!!!
    - 231226: implemented pruning of too-close stars

----------------------------------------------------

    I do not use AI for coding (or other assets for that matter). Large chunks of uncommented code are usually example code I pilfered from elsewhere and modified for my purposes.

(c) Team Nogindra, all rights reserved, 2026
*/

// std
#include <iostream>
#include <cmath>
#include <chrono>
#include <vector>
#include <algorithm>
#include <stdlib.h>             // Required for: rand()
#include <math.h>               // Required for: cosf(), sinf()

// my
#include "libktsys.h" // kt::
#include "Game.h"
#include "Renderer.h"
#include "Utilities.h"

// 3th party
#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"
//#include <FastNoise/FastNoise.h>

Galaxy setupGalaxy ( GalaxySize gal_size, GalaxyType gal_type, int seed )
{
    struct GalDim
    {
        double w{};
        double d{};
        double h{};
    };

    GalDim gal_dim{ 0.0, 0.0, 0.0 };

    switch ( gal_size )
        {
        case GS_TINY:
            gal_dim = { 4.7304e14, 4.7304e14, 4.7304e14 };
            break; // 50 ly
        case GS_SMALL:
            gal_dim = { 1.41912e15, 1.41912e15, 1.41912e15 };
            break; // 150 ly
        case GS_MEDIUM:
            gal_dim = { 2.3652e15, 2.3652e15, 2.3652e15 };
            break; // 250 ly
        case GS_LARGE:
            gal_dim = { 3.78432e15, 3.78432e15, 3.78432e15 };
            break; // 400 ly
        case GS_HUGE:
            gal_dim = { 4.7304e15, 4.7304e15, 4.7304e15 };
            break; // 500 ly
        case GS_ONESYSTEM:
            gal_dim = { 1.89216e13, 1.89216e13, 1.89216e13 };
            break; // 2 ly but not really
        }

    switch ( gal_type )
        {
        case GT_SPIRAL2:
        case GT_SPIRAL2B:
        case GT_SPIRAL4:
        case GT_SPIRAL4B:
        case GT_DISK:
        case GT_IMAGE:
            gal_dim.h *= 0.1;
            break; // these are flat

        case GT_ELLIPTICAL:
        case GT_IRREGULAR:
        case GT_UNIFORM_CUBE:
        case GT_UNIFORM_SPHERE:
        case GT_2CLUSTERS:
        case GT_ONESYSTEM:
            break; // these are about as tall as they are wide
        }

    // add more...?

    return { gal_dim.w, gal_dim.d, gal_dim.h, seed, gal_type, gal_size};
}

int main()
{

    std::cout << banner << currentVersion << '\n';

    // init
    Galaxy testgal{setupGalaxy ( GS_MEDIUM, GT_SPIRAL2, 42069 ) };

    testgal.printGalaxyStats();
    testgal.generateStars();
    testgal.sc_removeStarsTooClose();
    //testgal.sc_findStarsTooClose ();
    testgal.removedStars = testgal.sc_getRemovedStarNum();
    testgal.placeCentralBlackHole();
    Renderer renderer ( testgal );

    renderer.Initialize();

    // /
    //GAME LOOP!
    //

    while ( !WindowShouldClose() )
        {
            // UPDATE
            // Game logic, input, movement
            float dt = GetFrameTime();

            // DRAW
            renderer.Draw();

        }

    renderer.Shutdown();
    return 0;
}
