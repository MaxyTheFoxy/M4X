#ifndef M4XUTILS_H // utility functions and globals live here
#define M4XUTILS_H
#include <array>
#include <chrono>
#include <unordered_map>
#include <variant>
#include <raylib.h>
#include <string>
#include <cstdint>
#include <cmath>

/////////////////////////
//ENUMS AND GLOBAL VARS// awawawawawa
/////////////////////////

const static std::string banner { "███╗   ███╗██╗  ██╗██╗  ██╗\n████╗ ████║██║  ██║╚██╗██╔╝\n██╔████╔██║███████║ ╚███╔╝ \n██║╚██╔╝██║╚════██║ ██╔██╗ \n██║ ╚═╝ ██║     ██║██╔╝ ██╗\n╚═╝     ╚═╝     ╚═╝╚═╝  ╚═╝\n"
};

const static std::string currentVersion { "M4X 0.0.1 (Pre-Alpha)" };

constexpr double STARS_PER_LY3 = 0.004; // rough value, should not be used for anything but estimates
static constexpr double KM_IN_LY = 9.461e12f; // 1 light-year (ly) = 9.461 trillion kilometres (km).

constexpr double RENDER_SCALE = 3e-14; // for raylib

constexpr double SUN_MU = 1.32712440018e11 * 3600.0 * 3600.0; // gravitational parameter of Sun in km3/hr2
constexpr double MSUN = 1.989e27; // mass of sun in tons
constexpr double AU = 149597870.7; // astronomical unit in km

constexpr double MIN_STAR_DISTANCE = 1.0 * KM_IN_LY; // ly
constexpr double MIN_STAR_DISTANCE_SQ = MIN_STAR_DISTANCE * MIN_STAR_DISTANCE;

// colorstuff (srgb)
struct RGB
{
    uint8_t r, g, b;
};

inline Color toRaylibColor ( const RGB& rgb ) // use like DrawRectangle(67, 420, 1337, 69, ToRaylibColor(color));
{
    return Color{ rgb.r, rgb.g, rgb.b, 255 };
}

struct Blackbody
{
    float temp;
    RGB color;
};
static constexpr std::array<Blackbody, 17> blackbodyLUT = {{
        {1000, {255,  56,   0}},
        {1500, {255, 109,   0}},
        {2000, {255, 137,  18}},
        {2500, {255, 161,  72}},
        {3000, {255, 177, 110}},
        {3500, {255, 190, 137}},
        {4000, {255, 202, 161}},
        {4500, {255, 213, 180}},
        {5000, {255, 228, 206}},
        {5500, {255, 236, 224}},
        {6000, {255, 243, 239}},
        {6500, {255, 249, 253}},
        {7000, {245, 243, 255}},
        {7500, {235, 238, 255}},
        {8000, {227, 233, 255}},
        {9000, {214, 225, 255}},
        {10000, {204, 219, 255}}
    }
};

inline RGB tempToRGB ( int temp ) // in K
{
    temp = std::clamp ( temp, 1000, 10000 ); // maybe expand?

    for ( size_t i = 0; i < blackbodyLUT.size() - 1; ++i ) // find the surrounding lookup entries
        {
            const auto& a = blackbodyLUT[i];
            const auto& b = blackbodyLUT[i + 1];

            if ( temp <= b.temp ) // see if found correct interv
                {
                    float t = ( temp - a.temp ) / // lerp factor
                              ( b.temp - a.temp );

                    auto lerp = [t] ( uint8_t x, uint8_t y ) -> uint8_t
                    {
                        return static_cast<uint8_t> (
                            std::round ( x + t * ( y - x ) )
                        );
                    };

                    return
                    {
                        lerp ( a.color.r, b.color.r ),
                        lerp ( a.color.g, b.color.g ),
                        lerp ( a.color.b, b.color.b )
                    };
                }
        }

    return blackbodyLUT.back().color;
}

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

inline const char* GalaxyTypeToString ( GalaxyType type )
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

inline const char* GalaxySizeToString ( GalaxySize size )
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

enum CelestialBodyType
{
    CBT_DUMMY,

    CBT_ASTEROID,

    CBT_TERRESTRIAL,
    CBT_GASGIANT,

    CBT_STAR,
    CBT_STARREMNANT,
};

enum RemnantType
{
    RMTT_NONE, // remnan't
    RMTT_WD, // white dwarf
    RMTT_NS, // neutron star
    RMTT_BH, // black hole
};

inline const char* CBTToString ( CelestialBodyType type )
{
    switch ( type )
        {
        case CBT_DUMMY:
            return "if you see this it is a bug";

        case CBT_ASTEROID:
            return "Asteroid";

        case CBT_TERRESTRIAL:
            return "Terrestrial Planet";

        case CBT_GASGIANT:
            return "Gas Planet";

        case CBT_STAR:
            return "Star";

        case CBT_STARREMNANT:
            return "Stellar Remnant";

        default:
            return "Unknown";
        }
}

////////////////////////// here go all the resource stuff. should be its own .h
enum ResourceCat
{
    RCAT_BULK,
    RCAT_REGULAR,
    RCAT_FINISHED,
    RCAT_STRATEGIC,
    RCAT_ZZZ_THIS_SHOULD_NEVER_APPEAR,
};

struct FinishedGoodData
{
    int quality; // should be 0 to 5
};

struct MaterielData
{
    int placeholder;
};

struct Resource
{
    ResourceCat category;
    std::string name;
    std::string description;

    int value = 0; // the default market value of the resource. per-market value handled elsewhere

    bool isBuildingMat = false; // building materials.
    bool isShipMat = false; // can ship hulls be made from this?
    bool isOrganic = false; // self explanatory
    bool poweredStorage = false; // things like antimatter, or other unstable/very perishable resources, need to be stored under power
    std::variant<std::monostate, FinishedGoodData, MaterielData> customData; // sic for materiel it is for things like missiles and fighters. NOT MATERIAL!
};

inline std::unordered_map<std::string, Resource> resources =
{
    // DUMMY
    {
        "bugged_resource",  { // the ID of the resource
            RCAT_ZZZ_THIS_SHOULD_NEVER_APPEAR, // category
            "Max Sucks At Coding", // name
            "If you see this, it is a bug and you should report it.", // desc
            67,    // value
            false, // isBuildingMat
            false, // isShipMat
            false, // isOrganic
            false, // poweredStorage
            std::monostate{} // if it's a FG or a FG materiel
        }
    },

    // BULK



    // REG

    // FIN

    // STRAT
};

#endif

/*

{
        "placeholder",  {
            CAT_ZZZ_THIS_SHOULD_NEVER_APPEAR,
            "r",
            "rrrr",
            false,
            false
        }
    },

*/
