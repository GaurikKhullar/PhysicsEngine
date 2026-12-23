# Kinematics

How things move: position, velocity and acceleration. So far this module covers one-dimensional motion, along with the body and integrator used to simulate it.

![A ball dropping and bouncing, simulated with the engine](GIFs/bounce.gif)

*A bouncing ball, stepped with semi-implicit Euler and drawn with raylib.*

## 1D motion

Header: `physicsengine/kinematics/motion1d.hpp`

| Function | Calculates |
|----------|------------|
| `displacement(initial_pos, final_pos)` | `final_pos - initial_pos` |
| `final_velocity_time(v_init, acceleration, time)` | `v = u + at` |
| `displacement_constant_acceleration(v_init, acceleration, time)` | `s = ut + ½at²` |
| `final_velocity_displacement(v_init, acceleration, disp)` | `v² = u² + 2as` |
| `displacement_average_velocity(v_init, v_final, time)` | `s = ½(u + v)t` |
| `displacement_final_velocity(v_final, acceleration, time)` | `s = vt - ½at²` |

All but the first assume constant acceleration. `final_velocity_displacement` returns the non-negative root (a speed), or NaN if the displacement is never reached.

## Object

Header: `physicsengine/kinematics/object.hpp`

A body with a mass, position, velocity and acceleration. It can report its kinetic, potential and mechanical energy. A stationary object is skipped by the integrator.

```cpp
// stationary, mass, position, velocity, acceleration
object ball(false, 1.0, {0.0, 100.0}, {0.0, 0.0}, {0.0, -9.81});
```

## Semi-implicit Euler

Header: `physicsengine/kinematics/semi_implicit_euler.hpp`

Advances an object by one time step, `dt`:

1. Update the velocity using the acceleration.
2. Update the position using the **new** velocity.

```cpp
constexpr double dt = 1.0 / 60.0;
semi_implicit_euler(ball, dt);
```

It is as cheap as ordinary (explicit) Euler, but behaves much better for oscillating and orbital motion, where its energy error stays bounded instead of steadily growing. It is still an approximation: a smaller `dt` gives a more accurate result.

## Running the bouncing ball

This example needs raylib and `pkg-config`. On macOS:

```bash
brew install raylib pkg-config
```

Then, from the `PhysicsEngine` folder:

```bash
make -C ../MathematicsEngine lib
clang++ -std=c++20 -Iinclude -I../MathematicsEngine/include examples/bounce.cpp \
    ../MathematicsEngine/build/libmathengine.a $(pkg-config --cflags --libs raylib) -o bounce
./bounce
```