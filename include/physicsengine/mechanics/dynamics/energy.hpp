#ifndef PHYSICSENGINE_ENERGY_HPP
#define PHYSICSENGINE_ENERGY_HPP

#include <mathengine/algebra/vectors/vec3d.hpp>
#include <physicsengine/core/object.hpp>
#include <physicsengine/core/constants.hpp>
#include <physicsengine/mechanics/kinematics/motion.hpp>
#include <physicsengine/mechanics/dynamics/forces.hpp>

namespace physicsengine
{
    namespace energy
    {
        using vec = mathengine::vectors::vec3d;

        /**
         * @brief computes the gravitational potential energy of an object near a planet's surface: mass * g * height.
         *
         * the result is positive when the object is above the reference level and negative when it is below.
         * it assumes @p g is constant over the heights involved.
         *
         * @param mass the mass of the object, in kilograms.
         * @param g the magnitude of gravitational acceleration, in metres per second squared.
         * @param height the height relative to the chosen reference level, in metres.
         * @return the gravitational potential energy, in joules.
         */
        double gravitational_potential_energy(double mass, double g, double height);

        /**
         * @brief computes the elastic potential energy stored in an ideal spring: 0.5 * k * displacement^2.
         *
         * the result is the same for stretching and compressing by the same amount.
         * it assumes the spring obeys hooke's law.
         *
         * @param k the spring constant, in newtons per metre.
         * @param displacement the displacement from the spring's natural length, in metres.
         * @return the spring potential energy, in joules.
         */
        double spring_potential_energy(double k, double displacement);

        /**
         * @brief computes the translational kinetic energy of an object: 0.5 * mass * (velocity . velocity).
         *
         * the direction of motion does not affect the result, and rotational energy is not included.
         *
         * @param mass the mass of the object, in kilograms.
         * @param velocity the velocity of the object, in metres per second.
         * @return the kinetic energy, in joules.
         */
        double kinetic_energy(double mass, const vec &velocity);

        /**
         * @brief computes the gravitational potential energy of two masses: -G * m_a * m_b / r.
         *
         * the energy is zero when the masses are infinitely far apart, so it is negative at any
         * finite distance. valid for point masses, or spheres that do not overlap. the distance
         * must be greater than zero, which this function does not check.
         *
         * @param mass_a the first mass in kg.
         * @param mass_b the second mass in kg.
         * @param distance the distance between their centers in meters.
         * @return the potential energy in joules.
         */
        double orbital_potential_energy(double mass_a, double mass_b, double distance);

        /**
         * @brief computes the total mechanical energy: kinetic + potential.
         *
         * it stays constant when only conservative forces, such as gravity and ideal springs, do work.
         *
         * @param kinetic the kinetic energy, in joules.
         * @param potential the total potential energy (gravitational plus spring), in joules.
         * @return the mechanical energy, in joules.
         */
        double mechanical_energy(double kinetic, double potential);

    }
}

#endif