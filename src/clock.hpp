// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#pragma once
#include "format.hpp"
#include "solar.hpp"

namespace dial {

constexpr bool valid(Input x) noexcept
{
    return x.lat>=-90 && x.lat<=90 && x.lon>=-180 && x.lon<=180;
}
struct Reading {
    int value;
    bool daylight, fine;
    friend constexpr bool operator==(Reading,Reading) = default;
};
inline constexpr Reading missing{-1,false,false};

// The apparent day owns one fixed allocation. Estimate apparent noon
// by two corrections from mean noon, on the appropriate UTC date.
// Before dawn the night belongs to yesterday's actual scheduled dusk.
inline int day_hours(Time local, double lon, const sky::Horizon &site) noexcept
{
    const double mean = .5 - lon/360;
    double fraction = mean;
    auto at_noon = [local](double f) {
        const int shift = f<0 ? -1 : f>=1 ? 1 : 0;
        return sky::sun(local+shift,f-shift);
    };
    for (int i=0;i<2;++i) fraction=mean-at_noon(fraction).equation/1440;
    const auto h=site.cosine(at_noon(fraction).declination);
    if (h<=-.5) return 16;
    if (h>=.5) return 8;
    return static_cast<int>(24/sky::pi*sky::hour_angle(h)+.5);
}

// Compare numerical periods directly. Translation and layout cannot
// move an astronomical boundary or affect the next timer.
[[gnu::noinline]] inline Reading sample(Input x, const sky::Horizon &site) noexcept
{
    const auto utc = sky::split(x.us);
    const auto model = sky::sun(utc.days,static_cast<double>(utc.phase)/day);
    const auto h = site.cosine(model.declination);
    if (h < -1 || h > 1) return missing;
    const auto raw = utc.phase/static_cast<long double>(second)
        + static_cast<long double>(x.lon)*240 + model.equation*60.0L;
    const auto apparent = raw<0 ? raw+86400 : raw>=86400 ? raw-86400 : raw;
    const Time local = utc.days + (raw>=86400) - (raw<0);
    const int dawn = (24-day_hours(local,x.lon,site))*1800;
    const int dusk = 86400-dawn;
    const bool daytime = apparent>=dawn && apparent<dusk;
    const int start = apparent<dawn ? -(24-day_hours(local-1,x.lon,site))*1800
                                  : daytime ? dawn : dusk;
    const int elapsed = static_cast<int>(apparent-start);
    return {x.fine ? elapsed : elapsed-elapsed%60,daytime,x.fine};
}
inline Reading read(Input x) noexcept { return sample(x,sky::Horizon{x.lat}); }

inline std::uint32_t next(Input x) noexcept
{
    const sky::Horizon site{x.lat};
    const auto initial = sample(x,site);
    const bool polar = initial==missing;
    const unsigned horizon = polar ? 60000U : 61000U;
    const auto limit = x.us > INT64_MAX-Time{1000}*horizon
        ? static_cast<unsigned>((INT64_MAX-x.us)/1000) : horizon;
    if (!limit) return 0;
    auto changed = [&](unsigned ms) {
        auto probe=x;
        probe.us+=ms*Time{1000};
        return sample(probe,site)!=initial;
    };
    // While unavailable, check the whole retry interval for a return.
    // On a transition bracket, find the first visible millisecond.
    unsigned lo=0;
    unsigned hi=polar ? 60000U : 1000U;
    for (;;) {
        if (hi>limit) hi=limit;
        if (changed(hi)) break;
        if (hi==limit) return polar && limit==60000U ? limit : 0;
        lo=hi;
        hi += hi<30000 ? hi : 60000;
    }
    while (hi-lo>1) {
        const auto mid=lo+(hi-lo)/2;
        if (changed(mid)) hi=mid;
        else lo=mid;
    }
    return hi;
}

inline void write(Text &out, Reading r, bool vertical, const char *) noexcept
{
    using namespace std::literals;
    if (r==missing) { out.append("N/A"); out.suffix("NUR",vertical); return; }
    out.hms(static_cast<unsigned>(r.value),r.fine,vertical);
    out.suffix(r.daylight ? "NUR-LD"sv : "NUR-LN"sv,vertical);
}
} // namespace dial
