# Source history

The baseline was [1.0.13 at 7fd26e489ad7](https://github.com/Infiltrator-Projects/Clock-Nuremberg-Solar/tree/7fd26e489ad7f57c62ea151ff63567fd14613388). The provider has been reimplemented in C++20. It retains the package name, display name, public clock ABI, resource paths and original reference and accuracy fixtures.

Build and package tooling follows [Clock-Solar](https://github.com/Infiltrator-Projects/Clock-Solar). The unchanged [Common pin](https://github.com/Infiltrator-Projects/Libraries/tree/d86d4861c71677421f9e2ce2eb9899d02f3164ed) provides the interface headers and host-side verification tools.

The private annual solar primitives in `src/solar.hpp` originate from the project’s [Clock-Indian-Ghati](https://github.com/Infiltrator-Projects/Clock-Indian-Ghati) C++20 implementation. The clock-specific rules are in `src/clock.hpp`.
