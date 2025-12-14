// g2spot.hpp : header implementation file
//

#ifndef _G2_CLIENT_DLL_FOUNDATION_SPOT_HPP
#define _G2_CLIENT_DLL_FOUNDATION_SPOT_HPP
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#ifndef _G2_CLIENT_DLL_FOUNDATION_SPOT_H
#error g2spot.hpp requires g2spot.h to be included first
#endif

///////////////////////////////////////////////////////////////////////////////

namespace client {

inline g2spot::g2spot()
{
    _segment = INVALID_SEGMENT_ID;
    _time = g2time();
    _tick = 0;
}

inline g2spot::g2spot(uint32_t segment_id, const g2time& time, uint32_t tick)
{
    _segment = segment_id;
    _time = time;
    _tick = tick;
}

inline g2spot::g2spot(const g2spot& spot)
{
    _segment = spot._segment;
    _time = spot._time;
    _tick = spot._tick;
}

inline g2spot::g2spot(const G2SPOT& spot)
    : G2SPOT(spot)
{
}

inline void g2spot::set(uint32_t segment_id, const g2time& time, uint32_t tick)
{
    _segment = segment_id;
    _time = time;
    _tick = tick;
}

inline g2spot& g2spot::operator=(const g2spot& r)
{
    set(r._segment, r._time, r._tick);
    return *this;
}

inline bool g2spot::is_valid() const
{
    return g2_spot_is_valid(this);
}

inline void g2spot::make_invalid()
{
    g2_spot_make_invalid(this);
}

///////////////////////////////////////////////////////////////////////////////

inline int32_t g2spot::compare(const g2spot& a, const g2spot& b)
{
    return g2_spot_compare(&a, &b);
}

///////////////////////////////////////////////////////////////////////////////

inline g2spot g2spot::prev_hour(const g2spot& spot)
{
    return spot - g2time_span(0, 1, 0, 0);
}

inline g2spot g2spot::prev_day(const g2spot& spot)
{
    return spot - g2time_span(1, 0, 0, 0);
}

inline bool g2spot::is_same_second(const g2spot& a, const g2spot& b)
{
    return a.segment_id() == b.segment_id() && a.time() == b.time();
}

inline bool g2spot::is_same_minute(const g2spot& a, const g2spot& b)
{
    return a.segment_id() == b.segment_id() && g2time::is_same_minute(a.time(), b.time());
}

inline bool g2spot::is_same_hour(const g2spot& a, const g2spot& b)
{
    return a.segment_id() == b.segment_id() && g2time::is_same_hour(a.time(), b.time());
}

inline bool g2spot::is_same_day(const g2spot& a, const g2spot& b)
{
    return a.segment_id() == b.segment_id() && g2time::is_same_date(a.time(), b.time());
}

///////////////////////////////////////////////////////////////////////////////

inline uint32_t g2spot::current_tick()
{
    return g2_tick_current();
}

inline uint32_t g2spot::diff_tick(uint32_t t1, uint32_t t2)
{
    return g2_tick_difference(t1, t2);
}

}   // end of client

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_FOUNDATION_SPOT_HPP


// <EOF>

