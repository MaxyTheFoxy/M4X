#include <utility>

#ifndef CIVANDSPECIES_H_INCLUDED
#define CIVANDSPECIES_H_INCLUDED

/// civ
class Organization
{
public:
    std::vector<Organization*> parentOrgs;
    std::vector<Organization*> subjectOrgs;

};

/// species

enum SpeciesCognitiveType
{
    SPCT_POP, // individualists
    SPCT_ORG, // hive mind
    SPCT_BUILDING, // building hive
    SPCT_TERRAIN, // wilderness
};
class Species
{
public:

// environment. comfort ranges
    std::pair<int, int> temp_range = {-20, 30};
    std::pair<double, double> press_range = {0.5, 2};
    std::pair<double, double> grav_range = {0.3, 1.5};
// add atmo comp breathability

    SpeciesCognitiveType cognitype = SPCT_POP;

};

#endif // CIVANDSPECIES_H_INCLUDED
