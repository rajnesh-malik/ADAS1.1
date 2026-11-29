
#include <cassert>
#include <iostream>

#include "applications/FCW.h"

using namespace adas;

int main()
{
    FCW fcw(3.0, 1.5);

    // Test 1: Safe condition
    RadarData safe{ 60.0, 5.0, 1.0, true };

    assert(
        fcw.process(safe).level ==
        WarningLevel::NO_WARNING
    );

    // Test 2: Warning condition
    RadarData warning{ 20.0, 8.0, 2.0, true };

    assert(
        fcw.process(warning).level ==
        WarningLevel::WARNING
    );

    // Test 3: Critical condition
    RadarData critical{ 10.0, 10.0, 3.0, true };

    assert(
        fcw.process(critical).level ==
        WarningLevel::CRITICAL_WARNING
    );

    // Test 4: No closing speed
    RadarData stationary{ 50.0, 0.0, 4.0, true };

    assert(
        fcw.process(stationary).level ==
        WarningLevel::NO_WARNING
    );

    // Test 5: Invalid measurement
    RadarData invalid{ -5.0, 10.0, 5.0, true };

    assert(
        fcw.process(invalid).level ==
        WarningLevel::INVALID_DATA
    );

    // Test 6: Missing target
    RadarData missing{ 20.0, 10.0, 6.0, false };

    assert(
        fcw.process(missing).level ==
        WarningLevel::INVALID_DATA
    );

    std::cout << "All FCW tests passed!\n";

    return 0;
}
