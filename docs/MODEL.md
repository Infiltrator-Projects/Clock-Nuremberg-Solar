# Reading the Nuremberg Style Solar Clock

Round the computed daylight length to the nearest whole hour and restrict the day allocation to 8–16 hours. The rest belongs to night. Both intervals use equal ordinary hours. NUR-LD counts from day start. NUR-LN counts from night start. Scheduled boundaries are centred on apparent noon, not necessarily the exact sunrise and sunset.

A calculated daylight length of 13 hours 40 minutes gives a 14-hour day allocation. Day starts at 05:00 and ends at 19:00 apparent solar time. At apparent noon the display is 07:00 NUR-LD. At midnight it is 05:00 NUR-LN.

## Calculation

For each apparent date, estimate local solar noon with two equation-of-time corrections. Round daylight at that instant to the nearest whole hour and limit it to 8–16 hours. Centre the interval on noon. Before dawn, count from the previous date’s scheduled dusk. Search for the first visible change at millisecond resolution.

## Limits

Requires valid coordinates. Missing solar crossings produce N/A. Invalid location fails. This is a compact modern solar approximation, not a historical Nuremberg clock record. Time zones and daylight saving do not determine the boundaries. The solar model assumes an idealised sea-level horizon and standard depression. Local terrain and weather are not modelled.

## Background

This profile adapts the historical principle of separate day and night counts to the selected location. It deliberately does not reproduce the 1488 civic Wendetag schedule.

The model is implemented in [clock.hpp](../src/clock.hpp) and checked separately in [reference.hpp](../tests/reference.hpp).
