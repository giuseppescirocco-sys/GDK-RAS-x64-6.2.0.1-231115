// g2time.hpp : header implementation file
//

#ifndef _G2_CLIENT_DLL_FOUNDATION_TIME_HPP
#define _G2_CLIENT_DLL_FOUNDATION_TIME_HPP
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#ifndef _G2_CLIENT_DLL_FOUNDATION_TIME_H
#error g2time.hpp requires g2time.h to be included first
#endif

#include <include/g2_foundation.h>

///////////////////////////////////////////////////////////////////////////////

namespace client {

inline g2time::g2time(int32_t year, int32_t month, int32_t day, int32_t hour /*= 0*/, int32_t minute /*= 0*/, int32_t second /*= 0*/, int32_t millisecond /*= 0*/)
{
    set(year, month, day, hour, minute, second, millisecond);
}

inline g2time::g2time(const g2time& right)
{
    _time = right._time;
}

inline g2time::g2time(const G2TIME& right)
    : G2TIME(right)
{
}

inline g2time::g2time()
{
    make_invalid();
}

inline g2time::g2time(time_t64 t, int32_t millisecond /*= 0*/)
{
    g2_time_from_time_t64(this, t, millisecond);
}

///////////////////////////////////////////////////////////////////////////////

inline bool g2time::is_valid() const
{
    return g2_time_is_valid(this);
}

inline int32_t g2time::year() const
{
    return g2_time_get_year(this);
}

inline int32_t g2time::month() const
{
    return g2_time_get_month(this);
}

inline int32_t g2time::day() const
{
    return g2_time_get_day(this);
}

inline int32_t g2time::hour() const
{
    return g2_time_get_hour(this);
}

inline int32_t g2time::minute() const
{
    return g2_time_get_minute(this);
}

inline int32_t g2time::second() const
{
    return g2_time_get_second(this);
}

inline int32_t g2time::millisecond() const
{
    return g2_time_get_millisecond(this);
}

inline g2time::DAY_OF_WEEK g2time::day_of_week() const
{
    return (DAY_OF_WEEK)g2_time_get_day_of_week(this);
}

///////////////////////////////////////////////////////////////////////////////

inline void g2time::make_invalid()
{
    g2_time_make_invalid(this);
}

inline void g2time::set(int32_t year, int32_t month, int32_t day, int32_t hour /*= 0*/, int32_t minute /*= 0*/, int32_t second /*= 0*/, int32_t millisecond /*= 0*/)
{
    g2_time_from_elements(this, year, month, day, hour, minute, second, millisecond);
}

inline void g2time::set(const g2time& right)
{
    _time = right._time;
}

inline void g2time::set_millisecond(int32_t millisecond)
{
    g2_time_set_millisecond(this, millisecond);
}

///////////////////////////////////////////////////////////////////////////////

inline time_t64 g2time::to_time_t() const
{
    return g2_time_to_time_t(this);
}

inline void g2time::from_time_t(time_t64 t, int32_t millisecond /*= 0*/)
{
    g2_time_from_time_t64(this, t, millisecond);
}

inline time_t64 g2time::utc_time() const
{
    return g2_time_to_utc(this);
}

inline void g2time::from_utc_time(time_t64 t, int32_t millisecond /*= 0*/)
{
    g2_time_from_utc_time_t64(this, t, millisecond);
}

inline uint64_t g2time::to_ordered_uint64() const
{
    return g2_time_to_ordered_uint64(this);
}

inline void g2time::from_ordered_uint64(uint64_t i)
{
    g2_time_from_ordered_uint64(this, i);
}

///////////////////////////////////////////////////////////////////////////////

inline bool g2time::is_leap_year(int32_t year)
{
    return g2_time_is_leap_year(year);
}

inline int32_t g2time::days_in_month(int32_t year, int32_t month)
{
    return g2_time_days_in_month(year, month);
}

inline g2time g2time::current_time()
{
    g2time time;
    g2_time_get_current(&time);
    return time;
}

inline bool g2time::is_same_date(const g2time& a, const g2time& b)
{
    return g2_time_is_same_date(&a, &b);
}

inline bool g2time::is_same_hour(const g2time& a, const g2time& b)
{
    return g2_time_is_same_hour(&a, &b);
}

inline bool g2time::is_same_minute(const g2time& a, const g2time& b)
{
    return g2_time_is_same_minute(&a, &b);
}

inline bool g2time::is_same_second(const g2time& a, const g2time& b)
{
    return g2_time_is_same_second(&a, &b);
}

}   // end of client

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_FOUNDATION_TIME_HPP


// <EOF>

