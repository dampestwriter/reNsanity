#pragma once

#include "engine/vu/vu1_hle_contract.h"
#include "engine/twinsanity/vu1/library_common.h"

class ZeroKick {
public:
    static bool RunA(const Vu1HleInput& in, Vu1HleOutput& out);
    static bool RunC(const Vu1HleInput& in, Vu1HleOutput& out);

    static bool RunCContForDraw(const Vu1HleInput& in, Vu1HleOutput& out);
    static bool RunAContForDraw(const Vu1HleInput& in, Vu1HleOutput& out);

private:
    static bool RunStub(const Vu1HleInput& in, Vu1HleOutput& out, int cls);
};
