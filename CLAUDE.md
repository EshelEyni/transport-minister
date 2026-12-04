# Transport Minister: rulebook for agents

Transport Minister is an original traffic and transit strategy game.
The player is Israel's Minister of Transport. They build roads, bus lanes and train lines on the real map of Israel to fix real traffic problems.
Their resources are money, time and public favorability. If favorability falls too low, they are voted out.

The first region is Gush Dan. The first playable version has one tool: the bus lane.
The full design is in [`docs/concept.md`](docs/concept.md). Read it before you plan or build game features.

Every agent in this repo follows this file. Read it fully before you start work.

## Who works here

- The user is the only human. They do **not** review PRs.
- Agents plan, write code, review, and merge.
- The user is learning C++ and C through this project. Write code a learner can read.
  Every PR ends with a short "C++ lesson" (see [PR rules](#pr-rules)).
- The project is also a portfolio piece and a source of LinkedIn posts. Clean history, clear PRs and good tests matter.

## Working rules (hard rules)

- **Writing.** Short, simple, clear English. One idea per sentence. Active voice. This holds for docs, issues, PRs, commits and chat.
- **Small steps.** One issue, one branch, one PR. Aim for under 400 changed lines. Use a git worktree per issue.
- **The merge gate.** Never push to `main`. Merge only when CI is green and the newest review comment is `REVIEW: APPROVED <head-sha>`. A hook enforces this. Never work around it. See [Merging](#merging).
- **Credit budget.** The user is on the Pro plan. Paid extra usage is off, and it must stay unused.
  - During agent work, check the 5-hour usage limit between steps.
  - At about 90% used, stop all agents. Report what is done and what is left. Resume after the limit resets.
  - Give agents a tight scope. Stop any agent as soon as its job is done.
- **Ask first.** Ask the user before anything outward-facing, such as posting anything outside this repo.
- **Privacy.** Never put the user's name or email in requests to outside services. The Overpass User-Agent uses a generic client name.
- **Assets and credits.** List every asset with its source and license in `assets/CREDITS.md`. Keep "Map data © OpenStreetMap contributors, ODbL" in the README and in the game.
- **Data licenses.** No data enters the repo before its license is checked in `docs/data-sources.md` (milestone 2). OpenStreetMap data (ODbL) is already cleared.
- **Attribution.** Commits end with `Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>`. PR bodies end with `🤖 Generated with [Claude Code](https://claude.com/claude-code)`.
- **Open questions.** If work needs a choice listed under "Still open" in `docs/concept.md`, ask the user. Do not guess.

## Originality and tone (hard rules)

- Mini Motorways and NIMBY Rails inspire the genre only. Never copy their names, art, rules, sounds, UI or look.
- Never use assets you did not make or that lack a clear free license.
- Family-friendly. No violence. Protests are about traffic only, with funny signs. No real parties or politicians.
- Simple flat graphics, close to the look of Haganav's milestone 2. The traffic simulation is the core of the game.

## Stack

- C++20, compiled with MSVC on Windows.
- [raylib](https://www.raylib.com/) 6.2 for the window, input and 2D drawing.
- CMake + Ninja. Dependencies come from `FetchContent`, pinned to release tags in `cmake/Dependencies.cmake`.
- doctest v2.5.3 for unit tests.
- clang-format and clang-tidy for style and static checks.
- Python 3.12 for tools in `tools/`, including the OpenStreetMap map pipeline.

There is no physics engine. Traffic moves on a graph, not as physical bodies.
The map is flat. raylib's `Camera2D` handles pan and zoom.

## Layout

| Folder | What goes there |
| --- | --- |
| `src/core/` | Pure game logic. **No raylib.** Everything here is unit-testable. |
| `src/game/` | The raylib layer: window, input, drawing. Keep it thin. |
| `src/main.cpp` | Entry point. Parses options, then runs windowed or headless. |
| `tests/` | doctest unit tests for `src/core/`. Sample files go in `tests/data/`. |
| `tools/` | Python tools: map pipeline, lint scripts, screenshot compare, hooks. |
| `assets/` | Fonts, art, sounds. Each file is listed in `assets/CREDITS.md`. |
| `data/` | Generated game data, such as map files. |
| `docs/` | The concept, the map format, data research. |
| `.claude/agents/` | Agent role definitions: planner, implementer, reviewer, playtester. |

Rule of thumb: if logic can live in `src/core/`, put it there and test it.
The raylib layer should only read input and draw.

What exists now:

| File | What it does |
| --- | --- |
| `core/fixed_timestep` | Turns real frame times into fixed 60 Hz simulation steps. |
| `core/frame_stats` | Median, p95 and max frame times for `--bench`. |
| `core/headless` | Runs N steps with scripted input and checks invariants. |
| `core/map_camera` | Zoom limits, pixels per meter, the ground in view, grid spacing. |
| `core/options` | Command-line options. |
| `core/text/bidi` | Puts Hebrew text in visual order for drawing. |
| `core/world` | The game state. For now: the camera and a step counter. |
| `game/window_app` | The window, the 2D camera, a background grid, the HUD, screenshots. |
| `game/gpu_resources.hpp` | RAII owners for raylib textures and render targets. |
| `game/asset_finder.hpp` | Finds files in `assets/`. |

## Build and test commands

The MSVC tools are only on PATH inside the Visual Studio developer shell.
From PowerShell, run each command through `vcvars64.bat`:

```powershell
cmd /c '"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul && cmake --preset debug && cmake --build --preset debug && ctest --preset debug'
```

A harmless "'vswhere.exe' is not recognized" line appears when `vcvars64.bat` runs. Ignore it.

The same steps one at a time (inside a VS dev shell):

```
cmake --preset debug                         # configure (first run downloads raylib and doctest)
cmake --build --preset debug                 # build the game and the tests
ctest --preset debug                         # run unit tests
build\debug\transport_minister.exe           # open the game window
build\debug\transport_minister.exe --headless --frames 600   # run 600 sim steps, no window
```

Agents take screenshots and measure frame times with these options:

- `--screenshot PATH` opens a hidden, unfocused window, saves one frame as a PNG, and quits.
  Never open a visible window for a test. It flashes on the user's desktop.
- `--look-at X,Y` starts the camera over a ground point, in map meters (x east, y north).
- `--view-height M` starts with M meters of ground from the top of the screen to the bottom.
  The zoom limits (200 to 500000 m) clamp it.
- `--bench N` needs `--screenshot`. It turns vsync off and times N frames before the shot.
  Each timed frame waits for the GPU, so the time covers CPU and GPU work.
  It prints one line: `BENCH_RESULT`, then JSON with `frames`, `median_ms`, `p95_ms` and `max_ms`.
  Use a `release` build for frame times. Debug builds are much slower.

```
build\release\transport_minister.exe --look-at 0,0 --view-height 5000 --screenshot shot.png --bench 600
```

Presets (see `CMakePresets.json`):

- `debug`: normal development build. Also writes `compile_commands.json` for clang-tidy.
- `release`: optimized build. CI uses it.
- `asan`: tests only, built with AddressSanitizer (`/fsanitize=address`).

Lint and tool tests:

```
python tools/check_format.py                              # check formatting (CI runs this)
python tools/check_format.py --fix                        # fix formatting
python tools/run_clang_tidy.py --build-dir build/debug    # clang-tidy on src/ (CI runs this)
python -m pytest tools -q                                 # Python tests (CI runs this)
```

The system Python may refuse `pip install`. Use a git-ignored venv:
`python -m venv .venv`, then `.venv\Scripts\python -m pip install pytest`.

A Claude Code hook (`.claude/settings.json`) runs clang-format on every C/C++ file an agent edits.
CI still checks format, so run the check before you push.

## Code conventions

### Safety first

- Modern, safe C++. Use RAII for every resource: windows, files, GPU data.
- No raw owning pointers. No `new` or `delete`. Use values, `std::unique_ptr`, or standard containers.
- Raw pointers and references are fine for *non-owning* access.
- Wrap C library handles (raylib) in small RAII classes. Delete copy operations when copying would double-free.
- Use `std::span`, `std::string_view`, and `std::optional` where they make intent clear.
- Use `std::array` or `std::vector`, not C arrays.
- No exceptions across module boundaries for normal control flow. Return `std::optional` or a result struct for errors you expect.
- No global mutable state.
- All `src/` code must pass clang-tidy with zero warnings. The build uses `/W4 /WX` on our targets.

### Naming

| Thing | Style | Example |
| --- | --- | --- |
| Types (class, struct, enum) | `CamelCase` | `FixedTimestep` |
| Functions and methods | `camelBack` | `advance()` |
| Variables and parameters | `camelBack` | `frameSeconds` |
| Private members | `camelBack_` | `accumulator_` |
| Constants (`constexpr`, global `const`) | `kCamelCase` | `kSimHz` |
| Namespaces | `lower_case` | `transport::core` |
| Files | `snake_case` | `fixed_timestep.cpp` |

- All code lives in `namespace transport` (logic in `transport::core`, raylib layer in `transport::game`).
  The namespace is not `tm`, because that name clashes with the C library's `struct tm`.
- Headers use `#pragma once` and the `.hpp` extension.
- Include our headers with quotes, relative to `src/`: `#include "core/world.hpp"`.

### World units and axes

- Distances are in meters. Time is in seconds.
- The map is flat: `x` points east, `y` points north.
- raylib's 2D y axis points down the screen. `core::groundToDraw()` flips y, so north is up.

### Simulation

- The simulation runs at a fixed 60 Hz (`kSimHz`). It is separate from rendering.
- Simulation code must be deterministic: no wall-clock time, no unseeded randomness.
  Then any game can be replayed exactly.
- The renderer may interpolate between the previous and current sim state.
- Headless mode (`--headless --frames N`) runs N sim steps with no window. It must not call raylib.
  It checks world invariants and exits non-zero if any break.
  It prints one line: `HEADLESS_RESULT`, then JSON. CI checks for `"ok":true`.

### Performance (lessons from Haganav)

- Split the map into tiles. Draw only the tiles on screen. One mesh for a whole city cost Haganav 31 ms a frame.
- Put only what the game uses in map files: main roads, rail, towns, land use, the sea.
  Haganav's city file was 18 MB of JSON and took 8 to 9 s to load.
- The playtester records the map file size, load time and frame time in every report.

### Tests

- Every new piece of `src/core/` logic gets doctest tests in `tests/`.
- Tests must be fast (the whole suite under a few seconds) and need no window or GPU.
- Name test files after the code they test: `tests/test_fixed_timestep.cpp`.

### Comments

- Write comments for the reader who is learning C++. Explain *why*, not *what*.
- Short, plain English sentences.

## Workflow

### Agents

| Agent | Job |
| --- | --- |
| `planner` | Splits a milestone into small, ordered GitHub Issues. Writes no code. |
| `implementer` | Builds one issue in its own worktree and opens one PR. |
| `reviewer` | Reviews one PR and posts `REVIEW: APPROVED <sha>` or `REVIEW: CHANGES REQUESTED`. |
| `playtester` | Runs the game headless, measures map size, load time and frame time, and reports. |

Then the implementer merges. The user does not review.

### Issues

- Work is tracked in GitHub Issues, grouped by GitHub Milestones M1 to M8.
- Every issue has a short goal, **acceptance criteria** as a checklist, and labels.

### Labels

| Label | Meaning |
| --- | --- |
| `type:feature` | New game behavior |
| `type:bug` | Something is broken |
| `type:infra` | Build, CI, tooling, agents |
| `type:tools` | Python tools and the map pipeline |
| `type:docs` | Docs and research |
| `area:core` | `src/core/` logic |
| `area:render` | Drawing, camera and HUD |
| `area:map` | Map import and map data |
| `area:sim` | Traffic model and game rules |
| `area:ui` | Menus, panels, languages |
| `area:data` | Open data sources and licenses |
| `status:ready` | Planned and ready to pick up |
| `status:in-progress` | An implementer is on it |
| `status:blocked` | Waiting on another issue |
| `agent:planner`, `agent:implementer`, `agent:reviewer`, `agent:playtester` | Which agent made or owns it |

### Branches and PRs

- Never push directly to `main`. A hook and GitHub branch protection block it.
- One issue → one branch → one PR.
- Branch name: `<issue-number>-<short-slug>`, for example `12-map-tiles`.
- Use a git worktree per issue so agents can work in parallel:
  `git worktree add ../transport-minister-12 -b 12-map-tiles origin/main`.
- Keep PRs small. Under about 400 changed lines is a good target.
- Commit messages: imperative mood, short subject line ("Add map tiles").

### PR rules

Every PR description has these sections (the template is in `.github/pull_request_template.md`):

1. **What**: what the PR changes, in a few sentences.
2. **Why**: `Closes #N`.
3. **How it was tested**: commands run and their results.
4. **C++ lesson**: a short section. It explains *one* C++ (or C) concept this PR uses, in plain language, with a tiny example from the PR. The user is learning C++. Make it clear and friendly.

Write "Closes #N" only for the issues the PR really closes.
GitHub closes every issue named that way on merge, even inside another sentence.

### Merging

A PR is merged when **both** hold:

1. CI is green: `build-test`, `asan`, `lint` and `python` all pass.
2. The `reviewer` agent approved it.

All agents share one GitHub account, so GitHub's own "Approve" button does not work.
The reviewer posts a PR comment instead. Its first line is one of:

- `REVIEW: APPROVED <head-sha>`. The SHA is the PR's head commit when the reviewer approved it.
  Get it with `gh pr view <N> --json headRefOid --jq .headRefOid`. The full SHA or a prefix of at least 7 characters works.
- `REVIEW: CHANGES REQUESTED`

A plain `REVIEW: APPROVED` with no SHA does not count.
A new push changes the head SHA, so it needs a new approval.

A Claude Code `PreToolUse` hook (`tools/hooks/guard_git.py`) enforces the rules for every agent:

- It blocks `git push` to `main`. For a bare `git push` or `git push origin HEAD`, it finds the
  current branch in the folder the command runs in. It follows `cd` and `git -C` on the same line.
- It blocks `gh pr merge` unless the four checks passed and the newest `REVIEW:` comment is
  `REVIEW: APPROVED <sha>` for the PR's current head commit.
- It blocks `gh pr merge --admin` and `gh pr merge -R/--repo`. Run the merge inside the repo's folder.
- It is fail-closed. If it cannot tell whether a command is safe, it blocks it.

Its tests are in `tools/tests/test_guard_git.py`. Never work around this hook.
GitHub branch protection on `main` also requires the four checks. It does not require GitHub reviews,
because all agents share one account.

Before you merge, test-merge the branch with the newest `main`, then build and run the tests.
A PR approved on an old `main` can break the new one.

Merge with a squash merge and delete the branch:

```
gh pr merge <N> --squash --delete-branch
```

If the reviewer requests changes, the implementer fixes them and asks for a new review.

### Definition of done for a milestone

- All issues in the GitHub Milestone are closed.
- `main` is green in CI.
- The `playtester` ran the game headless with no crashes or invariant failures, and reported the map size, load time and frame time.

## Milestones

- **M1. Skeleton and map.** Gush Dan's main roads on screen, drawn flat. Gush Dan in the map pipeline (main roads, rail, towns, land use, the sea). Map tiles, drawn only when on screen. Pan and zoom. Town and street names in Hebrew and English, with a language switch. A playtest that records the map file size, load time and frame time.
- **M2. Data research.** Check every data source in `docs/concept.md`: what it holds, its format, how to download it, how often it updates, its license, and whether it may go into a public repo. Write `docs/data-sources.md`. No code.
- **M3. Traffic model.** Demand, routing and congestion on the road graph. Congestion colors on the map. Tests that the model is deterministic.
- **M4. First playable.** Budget, clock, favorability and one tool: the bus lane. Roadworks pain and a simple election.
- **M5. Public transport.** Bus and train lines from GTFS. Mode choice. Train and light rail projects.
- **M6. Calibration.** Tune the model until it roughly matches real counts and ridership.
- **M7. The whole country.** Main roads of all of Israel, the periphery, regional moods and protests.
- **M8. Polish.** Scenarios, the cab ending, news headlines and sound.

## Reusing Haganav code (milestone 1)

This repo started from Haganav (`C:\dev\haganav`, branch `main`), the user's earlier game.
Copy files, not git history. Rename the `haganav` namespace to `transport`.
These Haganav parts are not copied yet. Milestone 1 adapts them when it needs them:

| Haganav files | Use |
| --- | --- |
| `src/core/map/city_map.*` | Map loading. Needs nlohmann/json (the pin is noted in `cmake/Dependencies.cmake`). |
| `src/core/map/street_index.*` | Street lookup. |
| `src/game/street_names.*`, `src/game/hud.*` | Labels and the HUD. |
| `src/game/city_renderer.cpp` at commit `cb92b35` | Reference only: the flat milestone 2 look. Later commits add textures and props this game does not need. |

Leave these out: physics, art textures, color grade, shadows, plants, props, building shapes, and Haganav's `docs/art-direction.md`.

## Map pipeline

- Lives in `tools/mapgen`. Written in Python 3.12.
- Region-agnostic. A region is a config entry in `tools/mapgen/cities.toml` (name, bounding box), not code.
- Steps: download OSM data from Overpass → project lat/lon to local meters → write a game map file to `data/`.
- It still writes buildings, from Haganav. Milestone 1 trims it to what this game uses: main roads, rail, towns, land use, and the sea.
- OpenStreetMap has no sea area. Join the coastline lines into a sea area in the pipeline. Gush Dan has a coast.
- The map format is described in `docs/map-format.md`. Update it in the same PR as any format change.
- Cache raw downloads in `tools/.cache/` (git-ignored). Be polite to Overpass: one request per region, with a timeout.

## Debugging tips (lessons from Haganav)

- MSVC `/O2` once miscompiled a move in a constructor. Textures vanished only in release builds.
  When something breaks in one build only, compare release and debug screenshots with `tools/compare_shots.py`.
- Keep the hidden, unfocused `--screenshot` mode. Test windows must never flash on the user's desktop.
