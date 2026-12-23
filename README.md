# Physics Engine

A growing physics library written in C++, built from scratch for my own projects. It expands with my knowledge and my time.

> **Status:** early development

![A ball dropping and bouncing, simulated with the engine](docs/Kinematics/GIFs/bounce.gif)

## Why I made it

Physics is one of my favourite subjects, and I would rather build my own engine than rely on a third party's. It reinforces what I learn and gives me a foundation I can build other projects on, read from end to end, and change whenever I need to.

## Modules

The library is organised by area of physics. Each module has its own page in [`docs/`](docs/) as it is built.

| Module | Contents so far | Status |
|--------|-----------------|--------|
| [Kinematics](docs/Kinematics/motion1d.md) | 1D motion | In progress |
| Dynamics | None yet | Next up |
| Thermodynamics | None yet | Planned |

More modules will follow.

## Getting started

You will need:

- A C++20 compiler (the Makefile uses `clang++`) and `make`
- My Mathematics Engine, which lives in its own repository

Clone both repositories into the same parent folder, using these folder names so the build can find the maths library:

```
parent-folder/
├── MathematicsEngine/
└── PhysicsEngine/
```

Then run the tests from the `PhysicsEngine` folder:

```bash
make test
```

## How it's made

- **Written by me.** I do my own research and write the library myself, using no third-party physics libraries.
- **AI assistance.** I use Claude (Anthropic's AI assistant) to explain concepts, review my code, help with documentation and generate the tests.
- **Learning as I go.** I pick up new tools on the fly.
- **Always changing.** New pieces arrive as I learn more physics and as my projects call for them.

## Background

I'm a Bachelor of Science (Computer Science) student at Mount Royal University. Relevant coursework:

- PHYS 1201: Classical Physics I
- PHYS 1202: Classical Physics II (*in progress*)

## Licence

This is a personal, private project, so expect it to change without notice and to include only what I've needed so far. All rights reserved. See [LICENCE](LICENCE), and please contact me if you'd like permission to use it.