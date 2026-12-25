#ifndef PHYSICSENGINE_CONSTANTS_HPP
#define PHYSICSENGINE_CONSTANTS_HPP

namespace physicsengine
{
    namespace constants
    {
        // UNIVERSAL CONSTANTS
        inline constexpr double GRAVITATION = 6.67430e-11; // Nm^2/kg^2
        inline constexpr double AU = 1.495978707e11; // in meters

        // masses (kg)
        inline constexpr double MASS_SUN = 1.9885e30;
        inline constexpr double MASS_MERCURY = 3.3010e23;
        inline constexpr double MASS_VENUS = 4.8673e24;
        inline constexpr double MASS_EARTH = 5.9722e24;
        inline constexpr double MASS_MOON = 7.346e22;
        inline constexpr double MASS_MARS = 6.4169e23;
        inline constexpr double MASS_JUPITER = 1.89813e27;
        inline constexpr double MASS_SATURN = 5.6832e26;
        inline constexpr double MASS_URANUS = 8.6811e25;
        inline constexpr double MASS_NEPTUNE = 1.02409e26;

        // mean radii (m)
        inline constexpr double RADIUS_SUN = 6.957e8;
        inline constexpr double RADIUS_MERCURY = 2.4397e6;
        inline constexpr double RADIUS_VENUS = 6.0518e6;
        inline constexpr double RADIUS_EARTH = 6.371e6;
        inline constexpr double RADIUS_MOON = 1.7374e6;
        inline constexpr double RADIUS_MARS = 3.3895e6;
        inline constexpr double RADIUS_JUPITER = 6.9911e7;
        inline constexpr double RADIUS_SATURN = 5.8232e7;
        inline constexpr double RADIUS_URANUS = 2.5362e7;
        inline constexpr double RADIUS_NEPTUNE = 2.4622e7;

        // average orbital distance from the Sun, semi-major axis (m)
        inline constexpr double ORBIT_MERCURY = 5.7909e10;
        inline constexpr double ORBIT_VENUS = 1.08210e11;
        inline constexpr double ORBIT_EARTH = 1.49598e11;
        inline constexpr double ORBIT_MARS = 2.27956e11;
        inline constexpr double ORBIT_JUPITER = 7.78479e11;
        inline constexpr double ORBIT_SATURN = 1.432041e12;
        inline constexpr double ORBIT_URANUS = 2.867043e12;
        inline constexpr double ORBIT_NEPTUNE = 4.514953e12;

        // Moon's distance from Earth, not the Sun (m)
        inline constexpr double ORBIT_MOON = 3.844e8;

    }
}
#endif
