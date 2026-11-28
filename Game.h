#ifndef M4XGAME_H
#define M4XGAME_H

/////////////////////////
//ENUMS AND GLOBAL VARS// awawawawawa
/////////////////////////

const static std::string banner { "███╗   ███╗██╗  ██╗██╗  ██╗\n████╗ ████║██║  ██║╚██╗██╔╝\n██╔████╔██║███████║ ╚███╔╝ \n██║╚██╔╝██║╚════██║ ██╔██╗ \n██║ ╚═╝ ██║     ██║██╔╝ ██╗\n╚═╝     ╚═╝     ╚═╝╚═╝  ╚═╝\n"
};

const static std::string currentVersion { "M4X 0.0.1 (Pre-Alpha)" };

const double STARS_PER_LY3 = 0.004; // rough value, should not be used for anything but estimates
static const double KM_IN_LY = 9.461e12f; // 1 light-year (ly) = 9.461 trillion kilometres (km).

enum GalaxyType
{
    GT_ELLIPTICAL,
    GT_SPIRAL2, // 2 arms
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
    GS_TINY,  		// 50 ly to a side (4.7304e14 km)
    GS_SMALL,	    // 200 ly to a side (1.89216e15 km)
    GS_MEDIUM,		// 800 ly to a side (7.56864e15 km)
    GS_LARGE,  	 	// 3,200 ly to a side (3.027456e16 km)
    GS_HUGE,   	    // 12,800 ly to a side (1.2109824e17 km)
    GS_ONESYSTEM,   // 2 ly to a side (1.89216e13 km)... with one star in the middle
};

const char* GalaxyTypeToString ( GalaxyType type )
{
    switch ( type )
        {
        case GT_ELLIPTICAL:
            return "Elliptical";

        case GT_SPIRAL2:
            return "Spiral (2 arms)";

        case GT_SPIRAL2B:
            return "Barred Spiral (2 arms)";

        case GT_SPIRAL4:
            return "Spiral (4 arms)";

        case GT_SPIRAL4B:
            return "Barred Spiral (4 arms)";

        case GT_DISK:
            return "Disk";

        case GT_IRREGULAR:
            return "Irregular";

        case GT_UNIFORM_SPHERE:
            return "Uniform Sphere";

        case GT_UNIFORM_CUBE:
            return "Uniform Cube";

        case GT_2CLUSTERS:
            return "Two Clusters";

        case GT_ONESYSTEM:
            return "One Star System";

        case GT_IMAGE:
            return "Custom Image";

        default:
            return "Unknown";
        }
}

const char* GalaxySizeToString ( GalaxySize size )
{
    switch ( size )
        {
        case GS_TINY:
            return "Tiny (50 ly)";

        case GS_SMALL:
            return "Small (200 ly)";

        case GS_MEDIUM:
            return "Medium (800 ly)";

        case GS_LARGE:
            return "Large (3,200 ly)";

        case GS_HUGE:
            return "Huge (12,800 ly)";

        case GS_ONESYSTEM:
            return "One System";

        default:
            return "Unknown";
        }
}

/////////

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


    //----DIMENSIONS (approx. dimensions of Milky Way Width: w and d 946 quadrillion km, h 94.8 quadrillion km. Or: 100k light year, and 10k light year.
    // THIS SHOULD NEVER COME IN THIS IS A SENTINEL VALUE! GALAXIES IN GAME ARE WAY SMALLER!
private:
    double m_width { 9.46e17 };
    double m_depth { 9.46e17 };
    double m_height { 9.46e16 };

public:


    //----CONFIGURATION
    int seed { 42 };
    GalaxyType gal_type = GT_SPIRAL4B;
    GalaxySize gal_size = GS_LARGE;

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
    //----DERIVED VALUES
    const double VOL_LY3 =
        ( m_width / KM_IN_LY ) *
        ( m_depth / KM_IN_LY ) *
        ( m_height / KM_IN_LY );

    const long long EXPECTED_STAR_COUNT = VOL_LY3 * STARS_PER_LY3;

    //----FUNCTIONS
    void printGalaxyStats()
    {
        std::cout << "Width  (km): " << m_width << '\n';
        std::cout << "Depth  (km): " << m_depth << '\n';
        std::cout << "Height (km): " << m_height << '\n';
        std::cout << "Seed       : " << seed << '\n';
        std::cout << "Type       : " << GalaxyTypeToString ( gal_type ) << '\n';
        std::cout << "Size       : " << GalaxySizeToString ( gal_size ) << '\n';
        std::cout << "Exptd Stars: " << EXPECTED_STAR_COUNT << '\n';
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
#endif
