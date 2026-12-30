// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Compatibility observations from the release preceding this rewrite.
// Keep fixed evidence separate from the independent mathematical model.
#include <limits>
namespace observations {
struct Face {
    Input x;
    const char *language;
    size_t capacity;
    bool ok;
    const char *value;
    size_t length;
};
struct Tick { Input x; bool ok; uint32_t ms; };
inline uint32_t wait(const API *p,Input x) {
    context=x.time;
    uint32_t ms=0;
    REQUIRE(p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&ms) && ms);
    return ms;
}
inline void reject(const API *p,Input x) {
    context=x.time;
    std::array<char,512> b{};
    b.fill('@');
    const auto clean=b;
    size_t n=147;
    uint32_t ms=347;
    REQUIRE(!p->format(p,"en",x.time,x.offset,x.fine,x.vertical,x.north,x.east,b.data(),b.size(),&n));
    REQUIRE(!p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&ms));
    REQUIRE(n==147 && ms==347 && b==clean);
}
inline S guarded(const API *p,Input x,const char *tag) {
    context=x.time;
    return checked_text([&](char *b,size_t cap,size_t *len){
        return p->format(p,tag,x.time,x.offset,x.fine,x.vertical,x.north,x.east,b,cap,len);
    });
}
// The expected text comes from the independent model. A tick must be
// the first changing millisecond. An unavailable reading can retry at 60 s.
inline void transition(const API *p,Input x) {
    context=x.time;
    S mark=reading(x);
    REQUIRE(mark==show(p,x));
    auto stacked=x;
    stacked.vertical=true;
    expect(p,stacked);
    auto ms=wait(p,x);
    REQUIRE(ms<=86400000);
    if(x.time>INT64_MAX-I(ms)*1000) return;
    Input at=x; at.time+=I(ms)*1000;
    Input last=at;last.time-=1000;
    REQUIRE(show(p,last)==mark);
    if(mark.starts_with("N/A")) {
        REQUIRE(ms<=60000 && (ms==60000 || show(p,at)!=mark));
    } else REQUIRE(show(p,at)!=mark);
}
inline void repeat(const API *p) {
    std::array<Input,24> inputs{};
    std::array<S,24> values;
    std::array<uint32_t,24> timers{};
    for(int k=0;k<24;++k) {
        inputs[k]={k*7404013327LL-day,39600,-36.4,145.35,bool(k%2),bool(k&2)};
        values[k]=reading(inputs[k]);
        timers[k]=wait(p,inputs[k]);
    }
    concurrent([&](size_t i) {
        const auto k=i%inputs.size();
        REQUIRE(show(p,inputs[k])==values[k] && wait(p,inputs[k])==timers[k]);
    });
}
} // namespace observations
void regression(const API *p,bool extended) {
    using namespace observations;
    constexpr Time hour=3600*second;
    constexpr Time epoch=1704067200000000LL;
    (void)hour; (void)epoch;
    static constexpr Face faces[] = {
        {{INT64_MIN, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "01:12 NUR-LD", 12},
        {{INT64_MIN, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "01:12 NUR-LD", 12},
        {{INT64_MIN, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "01:12 NUR-LD", 12},
        {{INT64_MIN, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "01\n12\nNUR-LD", 12},
        {{INT64_MIN, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "01\n12\nNUR-LD", 12},
        {{INT64_MIN, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "01\n12\nNUR-LD", 12},
        {{INT64_MIN, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "01:12:41 NUR-LD", 15},
        {{INT64_MIN, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "01:12:41 NUR-LD", 15},
        {{INT64_MIN, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "01:12:41 NUR-LD", 15},
        {{INT64_MIN, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "01\n12\n41\nNUR-LD", 15},
        {{INT64_MIN, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "01\n12\n41\nNUR-LD", 15},
        {{INT64_MIN, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "01\n12\n41\nNUR-LD", 15},
        {{INT64_MAX, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "08:35 NUR-LD", 12},
        {{INT64_MAX, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "08:35 NUR-LD", 12},
        {{INT64_MAX, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "08:35 NUR-LD", 12},
        {{INT64_MAX, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "08\n35\nNUR-LD", 12},
        {{INT64_MAX, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "08\n35\nNUR-LD", 12},
        {{INT64_MAX, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "08\n35\nNUR-LD", 12},
        {{INT64_MAX, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "08:35:54 NUR-LD", 15},
        {{INT64_MAX, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "08:35:54 NUR-LD", 15},
        {{INT64_MAX, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "08:35:54 NUR-LD", 15},
        {{INT64_MAX, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "08\n35\n54\nNUR-LD", 15},
        {{INT64_MAX, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "08\n35\n54\nNUR-LD", 15},
        {{INT64_MAX, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "08\n35\n54\nNUR-LD", 15},
        {{-1, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "05:08 NUR-LD", 12},
        {{-1, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "05:08 NUR-LD", 12},
        {{-1, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "05:08 NUR-LD", 12},
        {{-1, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "05\n08\nNUR-LD", 12},
        {{-1, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "05\n08\nNUR-LD", 12},
        {{-1, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "05\n08\nNUR-LD", 12},
        {{-1, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "05:08:55 NUR-LD", 15},
        {{-1, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "05:08:55 NUR-LD", 15},
        {{-1, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "05:08:55 NUR-LD", 15},
        {{-1, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "05\n08\n55\nNUR-LD", 15},
        {{-1, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "05\n08\n55\nNUR-LD", 15},
        {{-1, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "05\n08\n55\nNUR-LD", 15},
        {{0, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "05:08 NUR-LD", 12},
        {{0, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "05:08 NUR-LD", 12},
        {{0, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "05:08 NUR-LD", 12},
        {{0, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "05\n08\nNUR-LD", 12},
        {{0, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "05\n08\nNUR-LD", 12},
        {{0, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "05\n08\nNUR-LD", 12},
        {{0, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "05:08:55 NUR-LD", 15},
        {{0, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "05:08:55 NUR-LD", 15},
        {{0, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "05:08:55 NUR-LD", 15},
        {{0, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "05\n08\n55\nNUR-LD", 15},
        {{0, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "05\n08\n55\nNUR-LD", 15},
        {{0, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "05\n08\n55\nNUR-LD", 15},
        {{946728000000000LL, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "02:08 NUR-LN", 12},
        {{946728000000000LL, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "02:08 NUR-LN", 12},
        {{946728000000000LL, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "02:08 NUR-LN", 12},
        {{946728000000000LL, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "02\n08\nNUR-LN", 12},
        {{946728000000000LL, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "02\n08\nNUR-LN", 12},
        {{946728000000000LL, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "02\n08\nNUR-LN", 12},
        {{946728000000000LL, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "02:08:41 NUR-LN", 15},
        {{946728000000000LL, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "02:08:41 NUR-LN", 15},
        {{946728000000000LL, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "02:08:41 NUR-LN", 15},
        {{946728000000000LL, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "02\n08\n41\nNUR-LN", 15},
        {{946728000000000LL, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "02\n08\n41\nNUR-LN", 15},
        {{946728000000000LL, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "02\n08\n41\nNUR-LN", 15},
        {{1793102400000000LL, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "03:27 NUR-LN", 12},
        {{1793102400000000LL, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "03:27 NUR-LN", 12},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "03:27 NUR-LN", 12},
        {{1793102400000000LL, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "03\n27\nNUR-LN", 12},
        {{1793102400000000LL, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "03\n27\nNUR-LN", 12},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "03\n27\nNUR-LN", 12},
        {{1793102400000000LL, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "03:27:46 NUR-LN", 15},
        {{1793102400000000LL, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "03:27:46 NUR-LN", 15},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "03:27:46 NUR-LN", 15},
        {{1793102400000000LL, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "03\n27\n46\nNUR-LN", 15},
        {{1793102400000000LL, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "03\n27\n46\nNUR-LN", 15},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "03\n27\n46\nNUR-LN", 15},
        {{-2208943503210877LL, INT32_MIN, 35, 135, false, false}, nullptr, 512, true, "04:32 NUR-LN", 12},
        {{-2208943503210877LL, INT32_MIN, 35, 135, false, true}, nullptr, 512, true, "04\n32\nNUR-LN", 12},
        {{-2208943503210877LL, INT32_MIN, 35, 135, true, false}, nullptr, 512, true, "04:32:01 NUR-LN", 15},
        {{-2208943503210877LL, INT32_MIN, 35, 135, true, true}, nullptr, 512, true, "04\n32\n01\nNUR-LN", 15},
        {{-2179154203483188LL, 3600, 51.5, -0.1, false, false}, nullptr, 512, true, "15:29 NUR-LN", 12},
        {{-2179154203483188LL, 3600, 51.5, -0.1, false, true}, nullptr, 512, true, "15\n29\nNUR-LN", 12},
        {{-2179154203483188LL, 3600, 51.5, -0.1, true, false}, nullptr, 512, true, "15:29:13 NUR-LN", 15},
        {{-2179154203483188LL, 3600, 51.5, -0.1, true, true}, nullptr, 512, true, "15\n29\n13\nNUR-LN", 15},
        {{-1404601749546339LL, 19800, 90, 180, false, false}, nullptr, 512, true, "N/A NUR", 7},
        {{-1404601749546339LL, 19800, 90, 180, false, true}, nullptr, 512, true, "N/A\nNUR", 7},
        {{-1404601749546339LL, 19800, 90, 180, true, false}, nullptr, 512, true, "N/A NUR", 7},
        {{-1404601749546339LL, 19800, 90, 180, true, true}, nullptr, 512, true, "N/A\nNUR", 7},
        {{-761759134940378LL, 19800, -37.8, 144.9, false, false}, nullptr, 512, true, "13:09 NUR-LD", 12},
        {{-761759134940378LL, 19800, -37.8, 144.9, false, true}, nullptr, 512, true, "13\n09\nNUR-LD", 12},
        {{-761759134940378LL, 19800, -37.8, 144.9, true, false}, nullptr, 512, true, "13:09:48 NUR-LD", 15},
        {{-761759134940378LL, 19800, -37.8, 144.9, true, true}, nullptr, 512, true, "13\n09\n48\nNUR-LD", 15},
        {{13348279834277LL, 50400, 65, 20, false, false}, nullptr, 512, true, "09:13 NUR-LD", 12},
        {{13348279834277LL, 50400, 65, 20, false, true}, nullptr, 512, true, "09\n13\nNUR-LD", 12},
        {{13348279834277LL, 50400, 65, 20, true, false}, nullptr, 512, true, "09:13:25 NUR-LD", 15},
        {{13348279834277LL, 50400, 65, 20, true, true}, nullptr, 512, true, "09\n13\n25\nNUR-LD", 15},
        {{806048594475515LL, 50400, -90, -180, false, false}, nullptr, 512, true, "N/A NUR", 7},
        {{806048594475515LL, 50400, -90, -180, false, true}, nullptr, 512, true, "N/A\nNUR", 7},
        {{806048594475515LL, 50400, -90, -180, true, false}, nullptr, 512, true, "N/A NUR", 7},
        {{806048594475515LL, 50400, -90, -180, true, true}, nullptr, 512, true, "N/A\nNUR", 7},
        {{938781296789123LL, INT32_MAX, 0, 0, false, false}, nullptr, 512, true, "06:45 NUR-LD", 12},
        {{938781296789123LL, INT32_MAX, 0, 0, false, true}, nullptr, 512, true, "06\n45\nNUR-LD", 12},
        {{938781296789123LL, INT32_MAX, 0, 0, true, false}, nullptr, 512, true, "06:45:25 NUR-LD", 15},
        {{938781296789123LL, INT32_MAX, 0, 0, true, true}, nullptr, 512, true, "06\n45\n25\nNUR-LD", 15},
        {{967811696789123LL, 0, -65, -20, false, false}, nullptr, 512, true, "04:14 NUR-LD", 12},
        {{967811696789123LL, 0, -65, -20, false, true}, nullptr, 512, true, "04\n14\nNUR-LD", 12},
        {{967811696789123LL, 0, -65, -20, true, false}, nullptr, 512, true, "04:14:41 NUR-LD", 15},
        {{967811696789123LL, 0, -65, -20, true, true}, nullptr, 512, true, "04\n14\n41\nNUR-LD", 15},
        {{999002096789123LL, INT32_MIN, 35, 135, false, false}, nullptr, 512, true, "03:03 NUR-LN", 12},
        {{999002096789123LL, INT32_MIN, 35, 135, false, true}, nullptr, 512, true, "03\n03\nNUR-LN", 12},
        {{999002096789123LL, INT32_MIN, 35, 135, true, false}, nullptr, 512, true, "03:03:18 NUR-LN", 15},
        {{999002096789123LL, INT32_MIN, 35, 135, true, true}, nullptr, 512, true, "03\n03\n18\nNUR-LN", 15},
        {{1264355547871228LL, 19800, 51.5, -0.1, false, false}, nullptr, 512, true, "01:10 NUR-LN", 12},
        {{1264355547871228LL, 19800, 51.5, -0.1, false, true}, nullptr, 512, true, "01\n10\nNUR-LN", 12},
        {{1264355547871228LL, 19800, 51.5, -0.1, true, false}, nullptr, 512, true, "01:10:33 NUR-LN", 15},
        {{1264355547871228LL, 19800, 51.5, -0.1, true, true}, nullptr, 512, true, "01\n10\n33\nNUR-LN", 15},
        {{1711974896789123LL, INT32_MAX, 90, 180, false, false}, nullptr, 512, true, "N/A NUR", 7},
        {{1711974896789123LL, INT32_MAX, 90, 180, false, true}, nullptr, 512, true, "N/A\nNUR", 7},
        {{1711974896789123LL, INT32_MAX, 90, 180, true, false}, nullptr, 512, true, "N/A NUR", 7},
        {{1711974896789123LL, INT32_MAX, 90, 180, true, true}, nullptr, 512, true, "N/A\nNUR", 7},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, false, false}, nullptr, 512, true, "04:08 NUR-LN", 12},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, false, true}, nullptr, 512, true, "04\n08\nNUR-LN", 12},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, true, false}, nullptr, 512, true, "04:08:54 NUR-LN", 15},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, true, true}, nullptr, 512, true, "04\n08\n54\nNUR-LN", 15},
        {{1772282096789123LL, INT32_MIN, 65, 20, false, false}, nullptr, 512, true, "06:41 NUR-LD", 12},
        {{1772282096789123LL, INT32_MIN, 65, 20, false, true}, nullptr, 512, true, "06\n41\nNUR-LD", 12},
        {{1772282096789123LL, INT32_MIN, 65, 20, true, false}, nullptr, 512, true, "06:41:52 NUR-LD", 15},
        {{1772282096789123LL, INT32_MIN, 65, 20, true, true}, nullptr, 512, true, "06\n41\n52\nNUR-LD", 15},
        {{1833021296789123LL, 0, -90, -180, false, false}, nullptr, 512, true, "N/A NUR", 7},
        {{1833021296789123LL, 0, -90, -180, false, true}, nullptr, 512, true, "N/A\nNUR", 7},
        {{1833021296789123LL, 0, -90, -180, true, false}, nullptr, 512, true, "N/A NUR", 7},
        {{1833021296789123LL, 0, -90, -180, true, true}, nullptr, 512, true, "N/A\nNUR", 7},
        {{1880832105153851LL, -43200, 0, 0, false, false}, nullptr, 512, true, "03:15 NUR-LN", 12},
        {{1880832105153851LL, -43200, 0, 0, false, true}, nullptr, 512, true, "03\n15\nNUR-LN", 12},
        {{1880832105153851LL, -43200, 0, 0, true, false}, nullptr, 512, true, "03:15:44 NUR-LN", 15},
        {{1880832105153851LL, -43200, 0, 0, true, true}, nullptr, 512, true, "03\n15\n44\nNUR-LN", 15},
        {{2532083696789123LL, 50400, -65, -20, false, false}, nullptr, 512, true, "04:39 NUR-LD", 12},
        {{2532083696789123LL, 50400, -65, -20, false, true}, nullptr, 512, true, "04\n39\nNUR-LD", 12},
        {{2532083696789123LL, 50400, -65, -20, true, false}, nullptr, 512, true, "04:39:18 NUR-LD", 15},
        {{2532083696789123LL, 50400, -65, -20, true, true}, nullptr, 512, true, "04\n39\n18\nNUR-LD", 15},
        {{2671611918726149LL, 3600, 35, 135, false, false}, nullptr, 512, true, "00:53 NUR-LN", 12},
        {{2671611918726149LL, 3600, 35, 135, false, true}, nullptr, 512, true, "00\n53\nNUR-LN", 12},
        {{2671611918726149LL, 3600, 35, 135, true, false}, nullptr, 512, true, "00:53:57 NUR-LN", 15},
        {{2671611918726149LL, 3600, 35, 135, true, true}, nullptr, 512, true, "00\n53\n57\nNUR-LN", 15},
        {{3401592725921722LL, 3600, 51.5, -0.1, false, false}, nullptr, 512, true, "00:36 NUR-LD", 12},
        {{3401592725921722LL, 3600, 51.5, -0.1, false, true}, nullptr, 512, true, "00\n36\nNUR-LD", 12},
        {{3401592725921722LL, 3600, 51.5, -0.1, true, false}, nullptr, 512, true, "00:36:16 NUR-LD", 15},
        {{3401592725921722LL, 3600, 51.5, -0.1, true, true}, nullptr, 512, true, "00\n36\n16\nNUR-LD", 15},
        {{4074714011293492LL, 0, 90, 180, false, false}, nullptr, 512, true, "N/A NUR", 7},
        {{4074714011293492LL, 0, 90, 180, false, true}, nullptr, 512, true, "N/A\nNUR", 7},
        {{4074714011293492LL, 0, 90, 180, true, false}, nullptr, 512, true, "N/A NUR", 7},
        {{4074714011293492LL, 0, 90, 180, true, true}, nullptr, 512, true, "N/A\nNUR", 7},
        {{4104822896789123LL, -43200, -37.8, 144.9, false, false}, nullptr, 512, true, "03:02 NUR-LN", 12},
        {{4104822896789123LL, -43200, -37.8, 144.9, false, true}, nullptr, 512, true, "03\n02\nNUR-LN", 12},
        {{4104822896789123LL, -43200, -37.8, 144.9, true, false}, nullptr, 512, true, "03:02:08 NUR-LN", 15},
        {{4104822896789123LL, -43200, -37.8, 144.9, true, true}, nullptr, 512, true, "03\n02\n08\nNUR-LN", 15},
    };
    static constexpr Tick ticks[] = {
        {{INT64_MIN, 39600, -36.4, 145.4, false, false}, true, 18650},
        {{INT64_MIN, 39600, -36.4, 145.4, true, false}, true, 644},
        {{INT64_MAX, 39600, -36.4, 145.4, false, false}, false, 123456789},
        {{INT64_MAX, 39600, -36.4, 145.4, true, false}, false, 123456789},
        {{-1, 39600, -36.4, 145.4, false, false}, true, 4758},
        {{-1, 39600, -36.4, 145.4, true, false}, true, 757},
        {{0, 39600, -36.4, 145.4, false, false}, true, 4758},
        {{0, 39600, -36.4, 145.4, true, false}, true, 757},
        {{946728000000000LL, 39600, -36.4, 145.4, false, false}, true, 18256},
        {{946728000000000LL, 39600, -36.4, 145.4, true, false}, true, 251},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, false}, true, 13307},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, false}, true, 307},
    };
    for (const auto &r : faces) {
        auto x=r.x;
        context=x.time;
        std::array<char,514> b;
        b.fill('!');
        const auto clean=b;
        size_t n=123456789;
        REQUIRE(r.capacity<=512);
        bool ok=p->format(p,r.language,x.time,x.offset,x.fine,x.vertical,x.north,x.east,
                          b.data()+1,r.capacity,&n);
        REQUIRE(ok==r.ok && n==r.length);
        if(ok) {
            REQUIRE(n<r.capacity && n==std::strlen(r.value));
            REQUIRE(std::memcmp(b.data()+1,r.value,n+1)==0);
            REQUIRE(b.front()=='!' && b[n+2]=='!');
        } else REQUIRE(b==clean);
    }
    for (const auto &r : ticks) {
        auto x=r.x;
        context=x.time;
        uint32_t delay=123456789;
        REQUIRE(p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&delay)==r.ok);
        REQUIRE(delay==r.ms);
    }
    const char *tags[]={nullptr,"","en_AU","ja_JP","zh_TW","zh-Hant-HK","ko_KR","ar_EG",
                        "ru_RU","it_IT","fr_FR","pt_BR","de_DE","es_ES","ZH-TW","jaunty"};
    for(auto tag:tags) for(bool fine:{false,true}) for(bool v:{false,true}) {
        Input x{1798540215111222LL,19800,-36.4,145.35,fine,v};
        REQUIRE(guarded(p,x,tag)==show(p,x,tag));
        REQUIRE(wait(p,x)>0);
    }
    for(double x : {std::numeric_limits<double>::infinity(),std::nan("")}) {
        if(latitude) reject(p,{0,0,x,0,false,false});
        if(longitude) reject(p,{0,0,0,x,true,false});
    }
    for (bool fine:{false,true}) for(bool v:{false,true}) {
        for (Input x : {Input{0,0,0,0,fine,v},Input{epoch,0,90,0,fine,v},Input{-1,0,-36.4,145.4,fine,v}})
            REQUIRE(guarded(p,x,"en")==reading(x));
    }
    std::printf("Matched %zu fixed cases and storage boundaries\n",std::size(faces)+std::size(ticks));
    repeat(p);
    // Two deterministic sweeps include the Gregorian century exceptions,
    // extreme offsets, both poles and fractionally displaced observations.
    for (int run=0;run<=(extended?1:0);++run) {
        uint64_t state=20261230;
        const int zone[]={0,19800,39600,-43200,50400,INT32_MIN,INT32_MAX,1234};
        for(int i=0;i<(run?146097:1827);++i) {
            state=state*6364136223846793005ULL+1442695040888963407ULL;
            Time u=(Time(i)+(run?-62091:18628))*day+Time(state%day);
            double y=i%13 ? (int(state%17801)-8900)*0.01 : 90.;
            double z=i%17 ? (int((state>>20)%36001)-18000)*0.01 : -180.;
            for(bool fine:{false,true}) transition(p,{u,zone[i%8],y,z,fine,false});
        }
    }
    for (Time j:{-25567,-1,0,10957,11016,19723,20089,47482})
        for(int d:{-60000001,-1000000,-1001,-1000,-1,0,1,1000,999999,60000000})
            for(bool fine:{false,true}) transition(p,{j*day+d,39600,-36.4,145.35,fine,false});
    Input before{1768521587954000LL,0,69.65,18.96,true,false};
    REQUIRE(show(p,before).starts_with("N/A"));
    REQUIRE(wait(p,before)==1);
    auto after=before; after.time+=1*1000;
    REQUIRE(!show(p,after).starts_with("N/A"));
    before.time=after.time-30000000;
    REQUIRE(wait(p,before)==30000);
    for(Input edge : {Input{1767923463322000LL,0,-36.4,145.35,true,false},
                     Input{1768231240894000LL,0,49.45,11.0767,true,false}}) {
        auto first=show(p,edge); transition(p,edge); edge.time+=1000;
        REQUIRE(first==show(p,edge)); transition(p,edge);
    }
    for(int d=0;d<365;++d) for(int h:{0,6,12,18}) {
        Time t=(20454+d)*day+h*hour;
        transition(p,{t,0,-36.4,145.35,true,false});
        transition(p,{t,0,49.45,11.0767,false,false});
    }
}
