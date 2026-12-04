# Transport Minister: game concept

You are Israel's Minister of Transport. On a real map of Israel, you build roads, bus lanes and train lines to fix real traffic problems, from Tel Aviv jams to weak public transport in the periphery. Every project costs money and takes time. The roadworks make citizens angry before the relief arrives. Keep the public on your side until the next election, or a cab takes you to לשכת התעסוקה (the employment office).

## Core loop

The heart of the game is short-term pain for long-term gain. Tel Aviv's light rail is the real-life example: years of torn-up streets, then relief.

1. **Find a problem.** The map shows where traffic is jammed and where buses are late, empty or missing.
2. **Plan a fix.** Pick a tool (a bus lane, a new road link, a train line) and draw it on the map. The game shows its price and build time.
3. **Pay and build.** The money leaves your budget. Construction closes lanes, so traffic nearby gets worse for months or years.
4. **Feel the pain.** Citizens stuck in roadworks get angry. Protests may appear.
5. **Win the relief.** When the project opens, travel times drop. Anger fades slowly, and favorability rises.
6. **Face the voters.** Every 4 years there is an election. Then the loop starts again with a new budget.

The skill is timing: which project first, where to build, and how much pain the public can take before the next election.

## Resources

You manage three resources. Every decision trades one for another.

| Resource | What it is | How you gain it | How you lose it |
| --- | --- | --- | --- |
| Money (תקציב) | Your yearly budget from the treasury | A new budget each year; later, fares and tolls | Building projects; yearly upkeep of roads, buses and trains |
| Time | The game clock: days, months, years, with speed controls | It only moves forward | Projects take weeks (a bus lane) to years (a train line); the election comes every 4 years |
| Public favorability (אהדת הציבור) | How much citizens support you, per region and in total | Shorter travel times, reliable buses, fair service for the periphery | Traffic jams, roadworks delays, late or missing buses, regions that feel ignored |

Favorability has memory. Anger builds slowly and fades slowly, so people remember a bad year but forgive in time. Each region has its own mood: Tel Aviv drivers and Negev bus riders want different things.

## What you build

These are the minister's tools. The costs and times are first guesses, to be tuned in play testing.

| Tool | Rough cost | Build time | What it does | Pain while building |
| --- | --- | --- | --- | --- |
| Bus lane | Low | Weeks | Buses skip the jam; cars lose a lane | Low |
| New or changed bus line | Low per year | Days | Serves a neighborhood or links two towns | None |
| Extra road lane | Medium | Months | More car capacity on one road | Medium |
| Interchange | High | 1 to 2 years | Removes a bottleneck at a junction | High |
| New road link | High | 1 to 3 years | A new route between two places | Medium |
| Train line or station | Very high | 3 to 6 years | Fast, high-capacity trips between cities | Medium |
| Light rail or metro | Very high | 4 to 8 years | Carries many people inside a city | Very high (streets torn up) |
| Tunnel | Highest | Years | A route under a city with little surface pain | Low |

Built things cost upkeep every year. So a big network can eat the budget, even after it is finished.

## Winning and losing

You lose when public favorability falls below the limit. You win by staying in office and leaving the country moving better than you found it.

- **Protests.** As anger rises in a region, small crowds appear on the map with signs. They are about traffic only, with funny signs like "?איפה האוטובוס" ("Where's the bus?"). No real parties or politicians appear.
- **Elections.** Every 4 years, the public votes on your record. Very low favorability can also cause an early election.
- **Game over.** If you are voted out, a cab picks you up and drives you to לשכת התעסוקה. The screen shows your record: money spent, hours saved, projects finished.
- **Goals.** Optional scenarios give clear targets. For example: "Cut the average Tel Aviv rush-hour trip by 15 minutes in one term", or "Give every Negev town a bus to Be'er Sheva at least every 30 minutes."

## Map, data and simulation

The game uses the real map of Israel and real open data where it exists. Where data is missing, a model fills the gap. The model is tuned against a few known numbers, as real traffic planners do.

**Data sources.** Each one's content and license must be checked before use (milestone 2).

| Source | What it gives | Use in the game |
| --- | --- | --- |
| OpenStreetMap | Roads, rail, land use, towns, street names | The map and the road graph (`tools/mapgen` already does this) |
| Ministry of Transport GTFS | Every bus, train and light rail line, its stops and schedule | The starting public transport network |
| Real-time bus data (SIRI), kept by the Open Bus project of הסדנא לידע ציבורי | Where buses really were, late or missing | Calibrating reliability and periphery anger |
| Ridership data (Rav-Kav, Israel Railways) | Passengers by line or station | Calibrating demand |
| Traffic counts (Netivei Israel, Central Bureau of Statistics) | Vehicles per day at points on main roads | Calibrating car traffic |
| Census and travel habits survey (Central Bureau of Statistics) | Where people live and work, how they travel | Building the demand model |

**How the simulation works:**

1. **Demand.** Each area makes and attracts trips, by time of day, based on population, jobs and land use.
2. **Mode choice.** People choose car, bus or train by comparing travel time and cost.
3. **Routing.** Trips take the fastest path on the road and transit graphs (Dijkstra or A*).
4. **Congestion.** Each road's speed drops as it fills up, so routes shift until traffic settles.
5. **Favorability.** Each region compares real travel times with what people expect.

The country-wide view keeps only main roads (highways, trunk and main roads). Cities show more detail when you zoom in. The simulation is deterministic and runs headless, so any game can be replayed exactly.

## Look and tone

The look is a clean, flat map, close to Haganav's milestone 2. The systems carry the game, not the graphics.

- **Map.** Flat top-down roads, rail lines, towns and land use. No textures, shadows or props.
- **Traffic.** Roads are colored by congestion: green, yellow, orange, red. Buses and trains move as small markers.
- **Overlays.** Toggle layers for travel time, bus reliability, favorability by region, and projects under construction.
- **Tone.** Family-friendly and lightly funny: protest signs, news headlines about your projects, and the cab ending.
- **Originality.** Games like Mini Motorways and NIMBY Rails inspire the genre only. The game has its own name, look and rules, and never copies theirs.

## Scope and milestones

Start with one region and one tool, then grow. The first playable version is Gush Dan with bus lanes.

1. **M1. Skeleton and map.** New repo. Reuse the Haganav build, CI and map pipeline. Load Gush Dan's main roads and draw them flat.
2. **M2. Data research.** Check every data source above: what it holds, how good it is, and its license.
3. **M3. Traffic model.** Demand, routing and congestion on the road graph. Congestion colors on the map. Tests that the model is deterministic.
4. **M4. First playable.** Budget, clock, favorability and one tool: the bus lane. Roadworks pain and a simple election.
5. **M5. Public transport.** Bus and train lines from GTFS. Mode choice. Train and light rail projects.
6. **M6. Calibration.** Tune the model until it roughly matches real counts and ridership.
7. **M7. The whole country.** Main roads of all of Israel, the periphery, regional moods and protests.
8. **M8. Polish.** Scenarios, the cab ending, news headlines and sound.

## Why it fits the portfolio

Every system is a clean engineering story that anyone in Israel understands in one sentence.

| C++ topic | Where it shows up | LinkedIn post idea |
| --- | --- | --- |
| Graph algorithms (Dijkstra, A*) | Routing trips on roads and transit | "How my game finds the fastest way from Ra'anana to Rehovot" |
| Data structures and memory | Millions of trips, a country-sized graph | "Fitting Israel's road network in memory" |
| Numerical models and tuning | Congestion, mode choice, favorability | "Calibrating my traffic model against real Israeli data" |
| Determinism and testing | Replayable simulation, unit tests on the model | "How I replayed a bug frame by frame" |
| Performance and profiling | Simulating rush hour for a whole country | "Making rush hour 10x faster" |
| Data pipelines (Python) | OpenStreetMap and GTFS import | "Turning open government data into a game map" |

## Decisions

The user answered the open design questions on 2026-12-04.

| Question | Decision |
| --- | --- |
| Name | Transport Minister. A Hebrew name can come later. |
| Repo | A public GitHub repo under the MIT license. It copies the useful Haganav parts. Haganav stays on hold. |
| Real time or turns | A running clock with pause and speed controls. |
| First region | Gush Dan. |
| Data licenses | Checked source by source in milestone 2, before any data enters the repo. |
| Language | Both Hebrew and English in the interface. |

## Still open

These choices can wait. An agent asks the user when one comes up. It does not guess.

- [ ] **A Hebrew name** for the game.
- [ ] **Gush Dan's borders.** A first guess, to check on the map: about 31.93° to 32.20° north and 34.73° to 35.00° east. `tools/mapgen/cities.toml` uses this box for now.
- [ ] **How the two languages work.** Is it a switch in the settings, or a key? Which language shows first?
- [ ] **Clock speed.** How many real seconds is one game day at normal speed?
