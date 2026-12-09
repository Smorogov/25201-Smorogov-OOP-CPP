#include "Universe.h"

Universe::Universe()
    : name("Unnamed universe"),
    width(10),
    height(10),
    offsetX(0),
    offsetY(0),
    birthRules{3},
    survivalRules{2, 3} {}