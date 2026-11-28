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
    - 281126: v0.0.1 ! did some groundwork: made class Galaxy, class StarSystem
----------------------------------------------------

(c) Team Nogindra, all rights reserved, 2026
*/


#include <iostream>
#include <cmath>
#include <chrono>
#include <vector>
#include "libktsys.h" // kt::
#include "raylib.h"
#include "raymath.h"

/////////////////////////
//ENUMS AND GLOBAL VARS//
/////////////////////////

const static std::string banner { "███╗   ███╗██╗  ██╗██╗  ██╗\n████╗ ████║██║  ██║╚██╗██╔╝\n██╔████╔██║███████║ ╚███╔╝ \n██║╚██╔╝██║╚════██║ ██╔██╗ \n██║ ╚═╝ ██║     ██║██╔╝ ██╗\n╚═╝     ╚═╝     ╚═╝╚═╝  ╚═╝\n"
};

const static std::string currentVersion { "M4X 0.0.1 (Pre-Alpha)" };

enum GalaxyType
{
    GT_ELLIPTICAL,
    GT_SPIRAL2,
    GT_SPIRAL2B, // barred
    GT_SPIRAL4,
    GT_SPIRAL4B,
    GT_DISK,
    GT_IRREGULAR,
    GT_UNIFORM_SPHERE,
    GT_UNIFORM_CUBE,
    GT_2CLUSTERS,
    GT_ONESYSTEM,
    GT_IMAGE,
};

enum GalaxySize
{
    GS_TINY,
    GS_SMALL,
    GS_MEDIUM,
    GS_LARGE,
    GS_HUGE,
    GS_ONESYSTEM,
};

enum Layer
{
    LAYER_UNDERGROUND,
    LAYER_SURFACE,
    LAYER_ATMOSPHERE,
};

struct Time
{
    std::chrono::year_month_day date
    {
        std::chrono::year{2026} / std::chrono::September / 26 // founding of the project. if this date comes up you did something wrong...
    };
    std::chrono::hours current_hour {0};
};
/////////////////
//MAJOR CLASSES//
/////////////////
class CelestialBody;
class Tile;
class StarSystem;
class Organization;

class Galaxy
{

    /* all distances are in km unless stated otherwise!
        notes go here....
    */


    //----DIMENSIONS (approx. dimensions of Milky Way Width: w and d 946 quadrillion km, h 94.8 quadrillion km. Or: 100k light year, and 10k light year. equivalent to GS_LARGE
private:
    double m_width { 9.46e17 };
    double m_depth { 9.46e17 };
    double m_height { 9.46e16 };

public:
    //----CONFIGURATION
    int seed { 42 };
    GalaxyType gal_type = GT_SPIRAL4B;
    GalaxySize gal_size = GS_LARGE; // pilky way

    //----GAME STATE (should this be here?)
    Time gameTime
    {
        std::chrono::year{2100} / std::chrono::January / 1,
        std::chrono::hours{12}
    };

    //----CONTENTS
    std::vector<StarSystem> starSystems;
    std::vector<Organization> topLevelOrgs; // a top level org is also known as an empire.

    //----CONSTRUCTORS
    Galaxy ( double w, double d, double h, int seed, GalaxyType t, GalaxySize s )
        : m_width{w}, m_depth{d}, m_height{h}, seed{seed}, gal_type{t}, gal_size{s}
    {

    }

    //----FUNCTIONS
    void printGalaxyStats()
    {
        std::cout << "Width  (km): " << m_width << '\n';
        std::cout << "Depth  (km): " << m_depth << '\n';
        std::cout << "Height (km): " << m_height << '\n';
        std::cout << "Seed       : " << seed << '\n';
        std::cout << "Type       : " << gal_type << '\n';
        std::cout << "Size       : " << gal_size << '\n';
        std::cout << "Curr.  date: " << gameTime.date << '\n';
        std::cout << "num.systems: " << starSystems.size() << '\n';
        std::cout << "num.empires: " << topLevelOrgs.size() << '\n';
    }
};

class Tile
{
public:
    CelestialBody* parent = nullptr; // where it is on
    Layer layer {LAYER_SURFACE};
};

class CelestialBody
{
public:
    CelestialBody* parent = nullptr; // what it orbits
    double mass = 5.972e21; // tons. mass of earth. maybe switch to kilotons?
    std::vector<Tile> tiles; // hexes

};

class StarSystem
{
public:
    std::vector<CelestialBody> bodies;

};

class Organization
{
public:
    int placeholder = 2;

};



int main()
{
    std::cout << banner << currentVersion << '\n'; // welcome message

    Galaxy testgal {9.46e17, 9.46e17, 9.46e16, 42, GT_SPIRAL2B, GS_LARGE};

    testgal.printGalaxyStats();

    return 0;
}
