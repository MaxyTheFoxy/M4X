#ifndef M4XUTILS_H // utility functions and globals live here
#define M4XUTILS_H
#include <array>
#include <chrono>
#include <unordered_map>
#include <variant>
#include <string>

/////////////////////////
//ENUMS AND GLOBAL VARS// awawawawawa
/////////////////////////

const static std::string banner { "███╗   ███╗██╗  ██╗██╗  ██╗\n████╗ ████║██║  ██║╚██╗██╔╝\n██╔████╔██║███████║ ╚███╔╝ \n██║╚██╔╝██║╚════██║ ██╔██╗ \n██║ ╚═╝ ██║     ██║██╔╝ ██╗\n╚═╝     ╚═╝     ╚═╝╚═╝  ╚═╝\n"
};

const static std::string currentVersion { "M4X 0.0.1 (Pre-Alpha)" };

const double STARS_PER_LY3 = 0.004; // rough value, should not be used for anything but estimates
static const double KM_IN_LY = 9.461e12f; // 1 light-year (ly) = 9.461 trillion kilometres (km).

constexpr double RENDER_SCALE = 1e-14; // for raylib

constexpr double SUN_MU = 1.32712440018e11 * 3600.0 * 3600.0; // gravitational parameter of Sun in km3/hr2
constexpr double AU = 149597870.7; // astronomical unit in km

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
    CBT_STARRREMNANT,
};



struct Time
{
    std::chrono::year_month_day date
    {
        std::chrono::year{2026} / std::chrono::September / 26 // founding of the project. if this date comes up you did something wrong...
    };
    std::chrono::hours current_hour {0};
};

////////////////////////// here go all the resource stuff. should be its own .h
enum ResourceCat
{
    RCAT_BULK,
    RCAT_REGULAR,
    RCAT_FINISHED,
    RCAT_STRATEGIC,
    RCAT_ZZZ_THIS_SHOULD_NEVER_APPEAR,
};

struct FinishedGoodData {
    int quality; // should be 0 to 5
};

struct MaterielData {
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
