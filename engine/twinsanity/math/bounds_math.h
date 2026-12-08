#pragma once

#include "engine/twinsanity/math/math_library.h"

namespace title {

class BoundsMath {
public:
    using Vector = MathLibrary::Vector;
    struct Box { Vector minimum, maximum; };
};

}
