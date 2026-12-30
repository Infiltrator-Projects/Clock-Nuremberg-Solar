> These timings describe a prior release. For the current workload see the [benchmark procedure](reference/REBUILD.md).

# Nuremberg Style Solar Clock on Linux x86-64

The released C 1.0.13 module occupied 18,568 bytes. The stripped C++20 1.0.14 portable module occupies 17,600 bytes, a reduction of 5.2%. The trained native module occupies 17,600 bytes on this host. Both builds have zero dynamic imports and zero required libraries.

## Portable benchmark

| Operation | Original ns | C++20 ns | Old / new |
| --- | ---: | ---: | ---: |
| Format, default | 3184.20 | 3154.26 | 1.01× |
| Format, fine request | 4141.92 | 567.45 | 7.30× |
| Next tick, default | 73412.46 | 38015.61 | 1.93× |
| Next tick, fine request | 57604.41 | 27704.42 | 2.08× |

Each value is the median thread CPU time per call over 15 alternating batches of 1,600 calls. Both modules used the same Common loader, instants and coordinates. Formatting used Australian English and alternated horizontal and vertical layouts. The fine request sets the host precision flag. A clock with fixed units can return the same result for both requests. Ratios greater than one favour the rewrite. Batch times varied on this shared build host. Small differences can be noise. [The raw data](../VALIDATION-RESULTS.json) includes the measured ranges.

## Reproduction

Extract the original module from the [1.0.13 release](https://github.com/Infiltrator-Projects/Clock-Nuremberg-Solar/releases/tag/v1.0.13) and check its digest against the [review](FORENSIC-AUDIT.md). Run `make -s benchmark BASELINE="/absolute/path/to/Nuremberg Style Solar Clock.so"` in this checkout. The [correctness tests](VALIDATION.md) run separately from the benchmark.
