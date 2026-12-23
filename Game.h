#ifndef M4XGAME_H
#define M4XGAME_H
#include "Utilities.h"
#include "CivAndSpecies.h"
#include "libktsys.h"
//#include <FastNoise/FastNoise.h>
#include <iostream>
#include <chrono>
#include <algorithm>
#include <cmath>
#include <string>

/////////////////
//MAJOR CLASSES//
/////////////////
class CelestialBody;
class Tile;
class StarSystem;
class KeplerianOrbit;
class Resource;

struct Time
{
    std::chrono::year_month_day date
    {
        std::chrono::year{2026} / std::chrono::September / 26 // founding of the project. if this date comes up you did something wrong...
    };
    std::chrono::hours current_hour {0};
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
    std::string name = "Placeholder";

    CelestialBody * parent = nullptr; // what it orbits

    CelestialBodyType type = CBT_TERRESTRIAL;

    RemnantType remnant_type = RMTT_NONE;
    double mass = 5.972e21; // tons. mass of earth. maybe switch to kilotons?
    long int radius = 6371; // km. radius of earth. long int used in order to fit supergiant stars
    int temp = 274; // temperature in K

    const double age = 4.5e9; // in years. don't bother incrementing, this is for generation ONLY
    const double metallicity = 1.0; // only use if star

    RGB color{255, 0, 255}; // if you see a bright magenta body something is wrong

    // KeplerianOrbit orbit;

    // masses must add up to mass above
    std::vector<Resource> atmosphere; // self expl
    std::vector<Resource> volatiles; // liquids, ice
    std::vector<Resource> bulk; // rock

    std::vector<Tile> tiles; // hexes

    // Constructor

    CelestialBody (
        const std::string& name,
        CelestialBodyType type,
        RemnantType remnant_type,
        double mass,
        long int radius,
        int temp,
        const double age
        // const KeplerianOrbit& orbit
    )
        : name ( name ),
          type ( type ),
          remnant_type ( remnant_type ),
          mass ( mass ),
          radius ( radius ),
          temp ( temp ),
          age ( age )
          // orbit ( orbit )
    {
    }
};

class StarSystem
{
    // NOTE: THIS SHOULD NOT CONTAIN MUCH! BODIES' ORBITS ARE DEFINED IN TERMS OF EACH OTHER ETC
public:
    std::string sys_name = "Placeholder";

    std::vector<CelestialBody> bodies;

    double posx{};
    double posy{};
    double posz{};

    // have systemMass here to be distributed between star and planets

    RGB sysDotColor = {255, 0, 255}; // if you see a bright magenta dot something is wrong
    float sysDotSize = 0.2f;

    StarSystem ( double x, double y, double z )
        : posx ( x ), posy ( y ), posz ( z )
    {
    }

    // star system creation function, for now a total placeholder!


    CelestialBody evolveStar ( double mass, double age, double metallicity )
    {
        double initialMass = mass / MSUN; // adjust to solar masses
        double lifetime = 0;

        if ( initialMass < 0.5 ) // smol
            lifetime = 1.0e10 * pow ( initialMass, -3.0 );
        else if ( initialMass < 2.0 ) // normal
            lifetime = 1.0e10 * pow ( initialMass, -2.5 );
        else // big
            lifetime = 1.0e10 * pow ( initialMass, -2.8 );

        lifetime *= pow ( std::max ( 0.01, metallicity ), 0.1 ); // correct for metallicity
        double t = age / lifetime; // normalized
        double Z = std::max ( 0.01, metallicity ); // clamp metallicity to be safe

        CelestialBodyType type = CBT_STAR;

        RemnantType remnant_type = RMTT_NONE;

        long int radius = 0;
        int temp = 0;
        double luminosity = 0.0;

        // main sequence
        if ( t < 1.0 )
            {
                double evolution = 1.0 + 0.4 * pow ( t, 2.0 );

                radius = 696340.0 * pow ( initialMass, 0.8 ) * pow ( Z, 0.05 );
                radius *= 1.0 + 0.15 * t;

                luminosity = pow ( initialMass, 3.5 ) * pow ( Z, -0.15 );
                luminosity *= evolution;

                temp = 5772.0 * pow ( luminosity / pow ( radius / 696340.0, 2.0 ), 0.25 );
            }

        // red giant branch
        else if ( t < 1.15 )
            {
                double g = ( t - 1.0 ) / 0.15; // progress through the giant stage

                radius = 696340.0 * ( pow ( initialMass, 0.8 ) * ( 1.0 + 0.5 * g )
                                      + 100.0 * pow ( initialMass, 0.3 ) * pow ( g, 2.0 ) );

                luminosity = pow ( initialMass, 3.5 ) * ( 1.0 + 100.0 * g );
                temp = 5772.0 * pow ( luminosity / pow ( radius / 696340.0, 2.0 ), 0.25 );
            }

        // horizontal branch / helium burning
        else if ( t < 1.25 )
            {
                double g = ( t - 1.15 ) / 0.10;

                radius = 696340.0 * 10.0 * pow ( initialMass, 0.2 );
                luminosity = 50.0 * initialMass * ( 1.0 - 0.2 * g );

                temp = 5772.0 * pow ( luminosity / pow ( radius / 696340.0, 2.0 ), 0.25 );
            }

        // asymptotic giant branch
        else if ( t < 1.30 )
            {
                double g = ( t - 1.25 ) / 0.05;

                radius = 696340.0 * 150.0 * pow ( initialMass, 0.25 );
                luminosity = 2000.0 * pow ( initialMass, 0.5 ) * ( 0.5 + 0.5 * g );

                temp = 5772.0 * pow ( luminosity / pow ( radius / 696340.0, 2.0 ), 0.25 );
            }

        // remnant phase
        else
            {
                type = CBT_STARREMNANT; // starn't

                double remnantMass = 0.0;
                double coolingAge = std::max ( 1.0e6, age - lifetime * 1.30 );

                // white dwarf
                if ( initialMass < 8.0 )
                    {
                        remnant_type = RMTT_WD;
                        remnantMass = 0.109 * initialMass + 0.394;
                        remnantMass = std::clamp ( remnantMass, 0.45, 1.35 );

                        double Mch = 1.44;

                        radius = 696340.0 * 0.0112 * sqrt (
                                     pow ( Mch / remnantMass, 2.0 / 3.0 ) -
                                     pow ( remnantMass / Mch, 2.0 / 3.0 )
                                 );

                        temp = 100000.0 * pow ( coolingAge / 1.0e6, -0.18 );
                        temp = std::clamp ( temp, 2000, 150000 );
                    }

                // neutron star
                else if ( initialMass < 20.0 )
                    {
                        remnant_type = RMTT_NS;

                        remnantMass = 1.4;

                        radius = 12;
                        temp = 1000000.0 * pow ( coolingAge / 1.0e5, -0.25 );
                        temp = std::max ( 10000, temp );
                    }

                // black hole
                else
                    {
                        remnant_type = RMTT_BH;

                        remnantMass = std::max ( 3.0, initialMass * 0.2 );

                        radius = 1; // ADD SHWARZSHILD LATER?
                        temp = 0; // hawking radiation is negligible at our masses
                    }

                mass = remnantMass * MSUN; // convert remnant mass back to tons
            }

        // ensure valid values
        radius = std::max ( 1L, radius );
        temp = std::max ( 0, temp );

        // now name the star. wait, why did i put this here? whatever
        std::string name = "";

        for ( int i = 0; i < 4; ++i )
            name += static_cast<char> ( kt::getRandom ( 'A', 'Z' ) );

        name += '-' ;
        name += std::to_string ( std::abs ( static_cast<int> ( posx / KM_IN_LY ) ) );
        name += std::to_string ( std::abs ( static_cast<int> ( posy / KM_IN_LY ) ) );
        name += std::to_string ( std::abs ( static_cast<int> ( posz / KM_IN_LY ) ) );

        // name system for star
        sys_name = name;

        // logging
        std::string diagText = std::format (
                                   "Generated a star with identifier {}\n Mass (MSun): {:.2f}\n Type: {}\n Radius (RSun): {:.2f}\n Temperature (K): {}\n Age (yr): {:.2f}\n\n",
                                   name,
                                   mass / MSUN,
                                   CBTToString ( type ),
                                   radius / 696340.0,
                                   temp,
                                   age
                               );
        std::cout << diagText;
        return CelestialBody (
                   name,
                   type,
                   remnant_type,
                   mass,
                   radius,
                   temp,
                   age
               );
    }

    void initSystem()
    {
        // kroupa initial mass function (IMF). dN/dM proportional to M^-alpha
        // dN/dM = number of stars per unit mass interval. means that the number of stars decreases rapidly as mass increases

        auto samplePowerLaw = [] ( double min, double max, double alpha ) // random value from a power-law distribution
        {
            double u = kt::getRandom ( 0.0, 1.0 );
            double exponent = 1.0 - alpha;

            return pow (
                       pow ( min, exponent ) +
                       u * ( pow ( max, exponent ) - pow ( min, exponent ) ),
                       1.0 / exponent
                   );
        };

        // calculate relative probability of each IMF segment
        auto integral = [] ( double min, double max, double alpha, double coefficient )
        {
            return coefficient *
                   ( pow ( max, 1.0 - alpha ) - pow ( min, 1.0 - alpha ) )
                   / ( 1.0 - alpha );
        };

        double w1 = integral ( 0.08, 0.5, 1.3, 1.0 );
        double w2 = integral ( 0.5, 100.0, 2.3, 0.5 );

        double mass; // select which to sample from

        if ( kt::getRandom ( 0.0, 1.0 ) < w1 / ( w1 + w2 ) )
            mass = samplePowerLaw ( 0.08, 0.5, 1.3 );
        else
            mass = samplePowerLaw ( 0.5, 100.0, 2.3 );

        // stellar age distribution.. mixture of a younger thin-disk population and an older population. unlike mass, age doesn't have one universal distribution.
        double age;

        if ( kt::getRandom ( 0.0, 1.0 ) < 0.75 ) // 25% old. make tweakable?
            {
                // young: 0 - 8 billion years
                age = 8.0e9 * pow ( kt::getRandom ( 0.0, 1.0 ), 1.3 );
            }
        else
            {
                // old: 8 - 13.2 billion years
                // could be fun to make age of the universe tweakable and not hardcoded
                age = 8.0e9 + 5.2e9 * sqrt ( kt::getRandom ( 0.0, 1.0 ) );
            }

        // met distribution
        // [Fe/H] first (what the formulas i pilfered used), then converted to Z/Zsun
        double ageGyr = age / 1.0e9;

        // age-metallicity relation
        double meanFeH = 0.10 - 0.035 * ageGyr;

        // gaussian scatter using the central limit theorem
        double scatter = 0.0;

        for ( int i = 0; i < 12; i++ )
            scatter += kt::getRandom ( -0.5, 0.5 );

        scatter *= 0.20;

        double metallicity = pow ( 10.0, meanFeH + scatter );

        metallicity = std::clamp ( metallicity, 0.03, 3.0 );

        // actually create the object
        CelestialBody star = evolveStar ( mass * MSUN, age, metallicity );

        // postprocessing
        star.color = tempToRGB ( star.temp );

        // this stuff is expensive for some reason.
        // set dot color to star color
        if ( star.type == CBT_STAR )
            sysDotColor = star.color;

        if ( star.type == CBT_STARREMNANT && star.radius > 2 ) // wd or neutron star
            sysDotColor = { star.color };

        if ( star.type == CBT_STARREMNANT && star.radius == 1 ) // black hole
            sysDotColor = { 50, 50, 50 };

        // set dot size based on star radius
        // 696340 = Sun radius,
// change this value  vvvvvv
        sysDotSize = std::max ( 0.005f, 0.07f * std::log10 ( 1.0f + static_cast<float> ( star.radius ) / 696340.0f ) / std::log10 ( 2.0f ) ); // max so star remnants are not microscopic

        bodies.emplace_back ( // add
            star
        );
    }
    /*
        void setTempToBB()
        {
            for ( CelestialBody& body : bodies )
                {
                    body.color = tempToRGB ( body.temp );
                }
        }
    */
    /*
        void setStarProperties()
        {

            auto star = std::find_if (
                            bodies.begin(),
                            bodies.end(),
                            [] ( const CelestialBody & body )
            {
                return body.type == CBT_STAR || body.type == CBT_STARREMNANT;
            }
                        );

            if ( star != bodies.end() )
                {
                    // set dot color to star color
                    if ( star->type == CBT_STAR )
                        sysDotColor = star->color;

                    if ( star->type == CBT_STARREMNANT && star->radius > 2 ) // wd or neutron star
                        sysDotColor = { star->color };

                    if ( star->type == CBT_STARREMNANT && star->radius == 1 ) // black hole
                        sysDotColor = { 20, 20, 20 };

                    // set dot size based on star radius
                    // 696340 = Sun radius, which should result in 0.03f
                    sysDotSize = ( 0.03f
                                   * std::log10 ( 1.0f + static_cast<float> ( star->radius ) / 696340.0f ) / std::log10 ( 2.0f ) );
                }
        }
        */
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
    StarSystem& createStarSystem ( double x, double y, double z )
    {
        return starSystems.emplace_back ( x, y, z );
    }

    void generateStarsElliptical()
    {
        while ( starSystems.size() < EXPECTED_STAR_COUNT )
            {
                // using gaussian
                double stdd = 7.0;

                double sigmaX = m_width / stdd;
                double sigmaY = m_height / stdd;
                double sigmaZ = m_depth / stdd;

                double x = kt::getRandom ( -stdd / 2 * sigmaX, stdd / 2 * sigmaX );
                double y = kt::getRandom ( -stdd / 2 * sigmaY, stdd / 2 * sigmaY );
                double z = kt::getRandom ( -stdd / 2 * sigmaZ, stdd / 2 * sigmaZ );

                double density = std::exp (
                                     -0.5 * (
                                         ( x * x ) / ( sigmaX * sigmaX ) +
                                         ( y * y ) / ( sigmaY * sigmaY ) +
                                         ( z * z ) / ( sigmaZ * sigmaZ )
                                     )
                                 );

                if ( kt::getRandom ( 0.0, 1.0 ) < density && std::abs(x) > 1.0 && std::abs(y) > 1.0 && std::abs(z) > 1.0) // avoid placing too close to the center to leave room for the bh
                    {
                        createStarSystem ( x, y, z );
                    }
            }
    }

    void generateStarsSpiral ( int armCount )
    {
        // pilfered logarithmic spiral code
        // todo add bars

        // spiral parameters
        const double pitchAngle = 30.0 * PI / 180.0; // angle between a spiral arm and an imaginary circle centred on the galaxy
        const double pitchTangent = std::tan ( pitchAngle ); // need for log spiral

        const double armPeriod = // angle between consecutive arms
            armCount > 0 ? ( 2.0 * PI / armCount ) : 0.0;

        const double armOffset = // random rotation of the galaxy
            armCount > 0 ? kt::getRandom ( 0.0, armPeriod ) : 0.0;

        const double planarSize = std::min ( m_width, m_depth );
        const double armWidth = planarSize * 0.03;

        const double referenceRadius = planarSize * 0.25; // rr of log spiral

        constexpr double armContrast = 0.85; // 0 = no arms, 1 = strictly defined arms

        while ( starSystems.size() < EXPECTED_STAR_COUNT )
            {
                // same as in elliptic one really
                double stdd = 7.0;

                double sigmaX = m_width / stdd;
                double sigmaY = m_height / stdd;
                double sigmaZ = m_depth / stdd;

                double x = kt::getRandom (
                               -stdd / 2 * sigmaX,
                               stdd / 2 * sigmaX
                           );

                double y = kt::getRandom (
                               -stdd / 2 * sigmaY,
                               stdd / 2 * sigmaY
                           );

                double z = kt::getRandom (
                               -stdd / 2 * sigmaZ,
                               stdd / 2 * sigmaZ
                           );

                double gaussianDensity = std::exp (
                                             -0.5 * (
                                                 ( x * x ) / ( sigmaX * sigmaX ) +
                                                 ( y * y ) / ( sigmaY * sigmaY ) +
                                                 ( z * z ) / ( sigmaZ * sigmaZ )
                                             )
                                         );

                double radius = std::hypot ( x, z ); // coord to polar coord
                double theta = std::atan2 ( z, x );

                // need to start at 1 or it bugs out
                double armFactor = 1.0;

                if ( armCount > 0 && radius > 1e-9 ) // sanity check
                    {

                        double spiralPhase = // wheres it on the spiral
                            theta -
                            std::log ( radius / referenceRadius ) / pitchTangent;

                        // angular distance to the nearest arm
                        double phaseDifference = std::remainder (
                                                     spiralPhase - armOffset,
                                                     armPeriod
                                                 );

                        // perpendicular distance from the spiral arm
                        double distanceToArm =
                            radius *
                            std::abs ( std::sin ( pitchAngle ) ) *
                            phaseDifference;

                        // t
                        double normalizedDistance = distanceToArm / armWidth;

                        double armDensity = std::exp (
                                                -0.5 * normalizedDistance * normalizedDistance
                                            );
                        armFactor =
                            ( 1.0 - armContrast ) +
                            armContrast * armDensity;
                    }

                double density = gaussianDensity * armFactor;

                if ( kt::getRandom ( 0.0, 1.0 ) < density )
                    {
                        createStarSystem ( x, y, z );
                    }
            }
    }

    void generateStars()  // this sounds stupid but case switch has some annoying restrictions on variable declarations
    {
        if ( gal_type == GT_ELLIPTICAL )
            generateStarsElliptical();

        if ( gal_type == GT_DISK )
            generateStarsElliptical();

        if ( gal_type == GT_SPIRAL2 )
            generateStarsSpiral ( 2 );

        if ( gal_type == GT_SPIRAL4 )
            generateStarsSpiral ( 4 );

        // init
        std::cout << "Evolving stars...\n";

        for ( StarSystem& system : starSystems ) //
            {

                system.initSystem();


            }

        /*      std::cout << "Determining blackbody colors...\n";

              for ( StarSystem& system : starSystems ) //
                  {
                      system.setTempToBB();
                  }
        *//*
std::cout << "Setting star visual sizes and colors...\n";

for ( StarSystem& system : starSystems ) //
{
MaxTheFox,
—
12:22 AM
btw I realized

system.setStarProperties(); // takes far longer than it ought to. FIX!!!!!!!

This does not take as long actually
I moved the code to the star gen code and it has the same delay
A likely culprit is the renderer init
}
*/
    }

    // sanity checks sc_
    void sc_removeStarsTooClose()
    {
        std::vector<bool> remove ( starSystems.size(), false ); // stars to be axed

        for ( size_t i = 0; i < starSystems.size(); ++i )
            {
                for ( size_t j = i + 1; j < starSystems.size(); ++j )
                    {
                        double dx = starSystems[i].posx - starSystems[j].posx;
                        double dy = starSystems[i].posy - starSystems[j].posy;
                        double dz = starSystems[i].posz - starSystems[j].posz;

                        if ( dx * dx + dy * dy + dz * dz < MIN_STAR_DISTANCE_SQ )
                            {
                                remove[j] = true;
                            }
                    }
            }

        size_t i = 0;
        std::erase_if ( starSystems, [&] ( const auto& )
        {
            return remove[i++];
        } );
    }

   /* int starsThatAreTooClose = 0;
    void sc_findStarsTooClose ( )
    {

        for ( size_t i = 0; i < starSystems.size(); ++i )
            {
                for ( size_t j = i + 1; j < starSystems.size(); ++j )
                    {
                        double dx = starSystems[i].posx - starSystems[j].posx;
                        double dy = starSystems[i].posy - starSystems[j].posy;
                        double dz = starSystems[i].posz - starSystems[j].posz;

                        if ( dx * dx + dy * dy + dz * dz < MIN_STAR_DISTANCE_SQ )
                            {
                                starsThatAreTooClose++;
                            }
                    }
            }
    }*/

    int removedStars = 0;
    int sc_getRemovedStarNum(){
        return EXPECTED_STAR_COUNT - starSystems.size();
    }

    void placeCentralBlackHole()
    {
       // return;
        StarSystem& cbh = createStarSystem ( 0, 0, 0 );

        cbh.bodies.emplace_back ( // using Sag A* rn
            "Central Black Hole",
            CBT_STARREMNANT,
            RMTT_BH,
            8.2e40,
            12700000,
            1,
            10e9
        );

        cbh.sysDotColor = { 70, 50, 70 }; // special dark ourple
        cbh.sysDotSize = 0.4f; // bigger than i'd normally have it have heh
    }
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







#endif
