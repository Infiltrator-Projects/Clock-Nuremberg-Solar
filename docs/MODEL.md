# Nuremberg Style Solar Clock · model

[Complete reference](reference/README.md) · [Rebuild and test](reference/REBUILD.md) · [Coverage register](reference/COVERAGE.md)

This adaptation of the Great Clock transfers its two equal-hour counters to an arbitrary site. An idealised rounded solar day takes the place of fixed civic turning dates. The result depends on season and latitude.

Compute apparent phase and local day number. For a local date j let mean noon fraction m=0.5−longitude/360. Starting at f=m, replace f by m−E(j+f)/1440 twice. Normalise date and fraction before evaluating each E. At the resulting noon use altitude −0.833°. Clamp the cosine to [−0.5,0.5] for the allocation and round 2acos(c) in degrees divided by 15 to the nearest whole hour, halves up. This yields L=8…16. At the actual instant separately reject a missing crossing. Define a=1800(24−L). Subtract a during daytime, subtract 86400−a after dusk and add yesterday’s a before dawn.
