// Stores one ambulance, police, or fire response unit.
// Coordinates are sample map positions for the Mianwali demo.
#ifndef RESPONSE_UNIT_H
#define RESPONSE_UNIT_H
#include <string>
struct ResponseUnit {
    int id = 0;
    std::string name;
    std::string type;
    int x = 0, y = 0;
    bool available = true;
};
#endif
