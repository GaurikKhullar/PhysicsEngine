#include <physicsengine/mechanics/dynamics/energy.hpp>

namespace physicsengine
{
    namespace energy
    {

        double gravitational_potential_energy(double mass, double g, double height)
        {
            return mass * g * height;
        }

        double spring_potential_energy(double k, double displacement)
        {
            return 0.5 * k * displacement * displacement;
        }

        double kinetic_energy(double mass, const vec &velocity)
        {
            return 0.5 * mass * mathengine::vectors::get_magnitude_squared(velocity);
        }

        double orbital_potential_energy(double mass_a, double mass_b, double distance)
        {
            return -constants::GRAVITATION * mass_a * mass_b / distance;
        }

        double mechanical_energy(double kinetic, double potential)
        {
            return kinetic + potential;
        }
    }
}