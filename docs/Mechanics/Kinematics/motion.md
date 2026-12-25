# MOTION
### CONVENTIONS AND OTHER INFORMATION
1. **THE CARTESIAN COORDINATE SYSTEM**: I used the cartesian coordinate system. In `2-Dimensions`, the `positive x-axis` points `right` and and the `positive y-axis` points `up`.
    In `3-Dimensions`, the `positive x-axis` points `right at you`, the `positive y-axis` points `right` and and the `positive z-axis` points `straight up`.
2. **THE TIME STEP METHOD**: For calculations that depend on `time`, i used a timestep constant `dt` which is written as `1/a`, which is essentially "fraction of a second," and `higher values of a` lead to a `slower`, but `more precise` process.
3. **THE VELOCITY AND POSITION UPDATES**: I used [Semi-Implicit Euler Method](https://math.libretexts.org/Bookshelves/Differential_Equations/Numerically_Solving_Ordinary_Differential_Equations_(Brorson)/07%3A_Symplectic_integrators) for time-stepping(or updating first the `velocity` and then, `position` of the `object`). This method, `conserves energy` (there are *discrepancies*, though it hovers around the true value). This consevation of energy can be seen in the `3-Dimensional Demo`.
4. **METHODS, CLASSES AND DIMENSIONS**: As this handles motion `from 1-3 Dimensions` and motion along the vairous axes is `independent` from each other, the `object class` is `universal` and set the `z coordinate` to `0` for 2 dimensions for `position`, `velocity` and `acceleration`. The `Semi-Implicit-Euler Method` is also `universal` and uses `3D vector mathematics` (from my custom mathematics engine) with a `z coordinate` set to `zero` for `2D Motion`. All functions of the `obeject class` are compatible with `1,2 and 3D objects`. For `1D Motion`, with the exeption of the `desired axis` set the `axes` to `0`. for `2D Motion` set the `z axis` to `zero` and use the `camera perspective` to `rotate the xy-plane` to the `conventional look`.
5. **SCALE AND UNITS**: The simualtion uses `SI Units` (`meters`, `seconds`, `Joules`, etc.) and these are `scaled down to pixels`, thus relatively large values were used to show motion.

## Demos: 1D, 2D and 3D Motion Simulation Animations


![A ball dropping and bouncing in 1D, simulated with the engine](GIFs/MOTION1D.gif)
![A ball dropping and bouncing in 2D, simulated with the engine](GIFs/MOTION2D.gif)
![A ball dropping and bouncing in 3D, simulated with the engine](GIFs/MOTION3D.gif)
