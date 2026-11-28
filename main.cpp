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
    1. FIGURE OUT BETTER SCALING OF SIZE - REAL SIZE OF GALAXIES IS UNTENABLE! (maybe tie the dimensions to GalaxySize while we're at it)
    2. Start making galaxy gen, integrating raylib while we're at it.
----------------------------------------------------
╔═╗┬ ┬┌─┐┌┐┌┌─┐┌─┐┬  ┌─┐┌─┐
║  ├─┤├─┤││││ ┬├┤ │  │ ││ ┬
╚═╝┴ ┴┴ ┴┘└┘└─┘└─┘┴─┘└─┘└─┘
    - 260926: created this file with some dummy code
    - 131126: returned to the file, added our library, changed dummy code
    - 281126: v0.0.1 ! did some groundwork: made class Galaxy, class StarSystem. added calculation of approx amount of stars in a given galaxy
----------------------------------------------------

(c) Team Nogindra, all rights reserved, 2026
*/


#include <iostream>
#include <cmath>
#include <chrono>
#include <vector>
#include "libktsys.h" // kt::
#include "Game.h" // all classes live here
#include "raylib.h"
#include "raymath.h"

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
            gal_dim = { 1.89216e15, 1.89216e15, 1.89216e15 };
            break; // 200 ly
        case GS_MEDIUM:
            gal_dim = { 7.56864e15, 7.56864e15, 7.56864e15 };
            break; // 800 ly
        case GS_LARGE:
            gal_dim = { 3.027456e16, 3.027456e16, 3.027456e16 };
            break; // 3200 ly
        case GS_HUGE:
            gal_dim = { 1.2109824e17, 1.2109824e17, 1.2109824e17 };
            break; // 12800 ly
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
    std::cout << banner << currentVersion << '\n'; // welcome message

    Galaxy testgal {setupGalaxy(GS_HUGE, GT_DISK, 67)};

    testgal.printGalaxyStats();

    return 0;
}
