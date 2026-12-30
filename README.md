# Nuremberg Style Solar Clock

This adaptation of the Great Clock transfers its two equal-hour counters to an arbitrary site. An idealised rounded solar day takes the place of fixed civic turning dates. The result depends on season and latitude.

The InfiltratorOS clock resource `nuremberg-solar` implements the [Nuremberg Style Solar Clock reference](docs/reference/README.md). The reference covers the selected historical convention, calculations, numerical limits, worked examples, vocabulary, public interface and sources.

- [Offline reconstruction and independent testing](docs/reference/REBUILD.md)
- [Feature and evidence register](docs/reference/COVERAGE.md)
- [Illustrated reading guide](docs/GUIDE.pdf)
- [Source history](SOURCE.md)

## Build and verify

Use a native GNU/Linux C++20 toolchain with Make, Bash and binutils. The public declarations are included. No Common source checkout or third-party development library is required for a normal build or test.

```sh
make -j2
make check
make audit-authorities
make sanitise
```

The portable resource is `build/Nuremberg Style Solar Clock.so`. Use `make deb` in a clean Git checkout for the portable Debian package or `make native-deb` for profile-guided compilation. The existing release workflow retains its source and Common revision identities.

## Model boundary

An unavailable horizon gives N/A NUR. Clipping the allocation alone would wrongly invent a reading during a polar interval. These synthetic turning dates have no claim to be a historical civic table.
