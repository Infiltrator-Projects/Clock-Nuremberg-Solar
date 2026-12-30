> Historical record from an earlier revision. Its test paths, dependencies and results belong to that revision. See the [current reference and test scope](reference/COVERAGE.md).

# Review of 1.0.13

Apparent noon establishes a single whole-hour allocation for each local date. Before dawn the reading counts from the previous date’s scheduled dusk. This removes half-hour jumps within a period. Short output buffers remain intact and polar recovery wakes at the first available millisecond.

The [baseline](https://github.com/Infiltrator-Projects/Clock-Nuremberg-Solar/tree/7fd26e489ad7f57c62ea151ff63567fd14613388) module has SHA-256 `dcdd169942f3fc490b9d9b63bcb0f411961ad7d354e0d5378ea106b6d7e48be8`. Its portable Debian archive has SHA-256 `a71385c171bdc0ca144e3ea8308d85ba23ae1d9ceffb790c11ce603c7da1c854`.

The [regression suite](../tests/clock-contract.cpp) exercises the provider and the public loader. The reference implementation is separate from the production headers. These tests establish agreement with the stated clock model. They do not measure the accuracy of real-world observations.
