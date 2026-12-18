#ifndef M4XGAME_H
#define M4XGAME_H
#include "Utilities.h"
#include "libktsys.h"
#include <FastNoise/FastNoise.h>
#include <iostream>


/////////////////
//MAJOR CLASSES//
/////////////////
class CelestialBody;
class Tile;
class StarSystem;
class Organization;
class KeplerianOrbit;
class Resource;

class StarSystem
{
    // NOTE: THIS SHOULD NOT CONTAIN MUCH! BODIES' ORBITS ARE DEFINED IN TERMS OF EACH OTHER ETC
public:
    std::vector<CelestialBody*> bodies;

    double posx{};
    double posy{};
    double posz{};

    StarSystem ( double x, double y, double z )
        : posx ( x ), posy ( y ), posz ( z )
    {
    }
};

class Galaxy
{

    /* all distances are in km unless stated otherwise!
        notes go here....
    */

public:
    //----DIMENSIONS (approx. dimensions of Milky Way Width: w and d 946 quadrillion km, h 94.8 quadrillion km. Or: 100k light year, and 10k light year.
    // THIS SHOULD NEVER COME IN THIS IS A SENTINEL VALUE! GALAXIES IN GAME ARE WAY SMALLER!

    double m_width { 9.46e17 };
    double m_depth { 9.46e17 };
    double m_height { 9.46e16 };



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

    // dimgetters
    double widthLY() const
    {
        return m_width / KM_IN_LY;
    }

    double depthLY() const
    {
        return m_depth / KM_IN_LY;
    }

    double heightLY() const
    {
        return m_height / KM_IN_LY;
    }

    // creation
    void createStarSystem ( double x, double y, double z )
    {
        starSystems.emplace_back ( x, y, z );
    }

    void generateStars()  // CALL ONCE ONLY!!!!!!!!!
    {
        // complete placeholder. places the stars RANDOMLY without considering the distance or galaxy type. FIX LATER!
        while(starSystems.size() < EXPECTED_STAR_COUNT){
            createStarSystem(kt::getRandom(-m_width/2, m_width/2), kt::getRandom(-m_height/2, m_height/2), kt::getRandom(-m_depth/2, m_depth/2)); // it should not be out of order.
        }
    }
};

class Tile
{
public:
    CelestialBody* parent = nullptr; // where it is on
    Layer layer {LAYER_SURFACE};
};


class KeplerianOrbit
{
    // Orbital size and shape
    double semiMajorAxis{};           // km
    double eccentricity{};            // dimensionless

    // Orbital orientation (radians)
    double inclination{};
    double longitudeAscendingNode{};
    double argumentOfPeriapsis{};

    // Position at reference epoch
    double meanAnomalyAtEpoch{};      // radians
    double epoch{};                   // hours

    // Gravitational parameter
    double gravitationalParameter{};  // km^3 / h^2

    KeplerianOrbit (
        double semiMajorAxis,
        double eccentricity,
        double inclination,
        double longitudeAscendingNode,
        double argumentOfPeriapsis,
        double meanAnomalyAtEpoch,
        double epoch,
        double gravitationalParameter
    )
        : semiMajorAxis ( semiMajorAxis ),
          eccentricity ( eccentricity ),
          inclination ( inclination ),
          longitudeAscendingNode ( longitudeAscendingNode ),
          argumentOfPeriapsis ( argumentOfPeriapsis ),
          meanAnomalyAtEpoch ( meanAnomalyAtEpoch ),
          epoch ( epoch ),
          gravitationalParameter ( gravitationalParameter )
    {
    }

    // Orbital period in hours
    double getOrbitalPeriod() const
    {
        return 2.0 * std::numbers::pi *
               std::sqrt (
                   std::pow ( semiMajorAxis, 3 ) /
                   gravitationalParameter
               );
    }

    // Mean motion in radians per hour
    double getMeanMotion() const
    {
        return std::sqrt (
                   gravitationalParameter /
                   std::pow ( semiMajorAxis, 3 )
               );
    }
};

class CelestialBody
{
public:
    std::string name = "Placeholder";

    CelestialBody * parent = nullptr; // what it orbits

    CelestialBodyType type = CBT_TERRESTRIAL;
    double mass = 5.972e21; // tons. mass of earth. maybe switch to kilotons?
    long int radius = 6371; // km. radius of earth. long int used in order to fit supergiant stars
    int temp = 274; // temperature in K

    KeplerianOrbit orbit;

    // masses must add up to mass above
    std::vector<Resource> atmosphere; // self expl
    std::vector<Resource> volatiles; // liquids, ice
    std::vector<Resource> bulk; // rock

    std::vector<Tile> tiles; // hexes

    // Constructor
    /* MAKE CONSTRUCTOR AFTER IT'S SPECIFIED

    CelestialBody (
            const std::string& name,
            double mass,
            long int radius,
            const KeplerianOrbit& orbit
        )
            : name ( name ),
              mass ( mass ),
              radius ( radius ),
              orbit ( orbit )
        {
        }
    */
};




class Organization
{
public:
    std::vector<Organization*> parentOrgs;
    std::vector<Organization*> subjectOrgs;

};
#endif
