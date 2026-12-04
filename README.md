# Transport Minister

You are Israel's Minister of Transport. You build roads, bus lanes and train lines on the real map of Israel.
Your goal is to fix real traffic problems. Your resources are money, time and public favorability.
Every project makes traffic worse while it is built, and better once it opens.
If favorability falls too low, you are voted out, and a cab drives you to the employment office.

The first region is Gush Dan. The first tool is the bus lane.
See [`docs/concept.md`](docs/concept.md) for the full design.

The game is written in C++20 with [raylib](https://www.raylib.com/).
A team of AI agents builds it. See [`CLAUDE.md`](CLAUDE.md) for the rules they follow.

## Status

The repo is set up. The game opens an empty map view with pan and zoom.
Milestone 1 (Gush Dan's main roads on screen) is next. See the
[GitHub milestones](https://github.com/EshelEyni/transport-minister/milestones) for the plan.

## Build on Windows

You need:

- Visual Studio 2022 or newer with the "Desktop development with C++" workload.
  It includes MSVC, CMake, Ninja, and the Clang tools.
- Python 3.12 (for the lint scripts and the map tools).
- Git.

Open a **Developer PowerShell for VS** (or run `vcvars64.bat`). Then, from the repo folder:

```powershell
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
```

The first configure downloads raylib and doctest. It takes a few minutes.

Run the game:

```powershell
build\debug\transport_minister.exe
```

Controls: `WASD` or arrow keys pan the map. The mouse wheel zooms. `Esc` quits.

Run without a window (used by tests and CI):

```powershell
build\debug\transport_minister.exe --headless --frames 600
```

## Lint and tool tests

```powershell
python tools/check_format.py                              # check formatting
python tools/check_format.py --fix                        # fix formatting
python tools/run_clang_tidy.py --build-dir build/debug    # static checks
python -m pytest tools -q                                 # Python tool tests
```

## Map data and attribution

Maps are made from [OpenStreetMap](https://www.openstreetmap.org/) data.

**Map data © OpenStreetMap contributors.** The data is available under the
[Open Database License (ODbL)](https://opendatacommons.org/licenses/odbl/).
See <https://www.openstreetmap.org/copyright>.

The game shows this attribution too.

## Third-party code

| Library | License |
| --- | --- |
| [raylib](https://github.com/raysan5/raylib) | zlib |
| [doctest](https://github.com/doctest/doctest) (tests only) | MIT |

Fonts and other assets are listed in [`assets/CREDITS.md`](assets/CREDITS.md).

## Originality

Transport Minister is a traffic and transit strategy game.
Games like Mini Motorways and NIMBY Rails inspired the genre only.
It copies none of them. All names, art, rules and look are its own.
It is family-friendly. It shows no real parties or politicians.

## License

The code is under the [MIT license](LICENSE). Map data keeps its own license (ODbL).
