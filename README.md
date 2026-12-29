# Nuremberg Style Solar Clock

This modern location-aware reconstruction adopts the Nuremberg-style day/night counting scheme but derives the daily allocation from local solar geometry instead of the city's fixed historical turning days.

A calculated daylight length of 13 hours 40 minutes gives a 14-hour day allocation. Day starts at 05:00 and ends at 19:00 apparent solar time. At apparent noon the display is 07:00 NUR-LD. At midnight it is 05:00 NUR-LN.

## Version 1.0.14

Apparent noon establishes a single whole-hour allocation for each local date. Before dawn the reading counts from the previous date’s scheduled dusk. This removes half-hour jumps within a period. Short output buffers remain intact and polar recovery wakes at the first available millisecond.

This freestanding C++20 module implements the existing version 1 clock interface. It has no dynamic imports, startup constructors or runtime library dependencies. The pinned Common checkout supplies the public interface, test loader and packaging helpers. Neither build requires ICU.

## Build and test

Use a Linux checkout with Git, GNU Make, GCC and G++ with C++20 support, binutils, Bash and dpkg.

```sh
git submodule update --init --recursive
make -j4 check
make -j4 audit-authorities
make -j4 sanitise
```

Use `make deb` for portable amd64 and `make native-deb` for a trained native package. The release workflow tests rewrite branches. Publication runs only on main.

[Illustrated guide](docs/GUIDE.pdf) · [Clock model](docs/MODEL.md) · [Benchmarks](docs/COMPARISON.md) · [Verification](docs/VALIDATION.md) · [Packaging](docs/PACKAGING.md) · [Source history](SOURCE.md)
