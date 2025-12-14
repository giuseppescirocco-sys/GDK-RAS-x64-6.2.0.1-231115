// g2time_span.hpp : header implementation file
//

#ifndef _G2_CLIENT_DLL_FOUNDATION_TIME_SPAN_HPP
#define _G2_CLIENT_DLL_FOUNDATION_TIME_SPAN_HPP
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#ifndef _G2_CLIENT_DLL_FOUNDATION_TIME_SPAN_H
#error g2time_span.hpp requires g2time_span.h to be included first
#endif

#include <assert.h>

///////////////////////////////////////////////////////////////////////////////

namespace client {

inline void g2time_span::set(int32_t days, int32_t hours, int32_t minutes, int32_t seconds)
{
    assert((-24 < hours && hours < 24)     && L"invalid value");
    assert((-60 < minutes && minutes < 60) && L"invalid value");
    assert((-60 < seconds && seconds < 60) && L"invalid value");

    _days    = days;
    _hours   = hours;
    _minutes = minutes;
    _seconds = seconds;
}

inline void g2time_span::set(int32_t total_seconds)
{
    _days    = total_seconds / (60 * 60 * 24);
    _hours   = (total_seconds / (60 * 60)) % 24;
    _minutes = (total_seconds / 60) % 60;
    _seconds = total_seconds % 60;
}

inline void g2time_span::set(const g2time_span& ts)
{
    _days    = ts._days;
    _hours   = ts._hours;
    _minutes = ts._minutes;
    _seconds = ts._seconds;
}

///////////////////////////////////////////////////////////////////////////////

inline g2time_span& g2time_span::operator+=(const g2time_span& ts)
{
    set(total_seconds() + ts.total_seconds());
    return *this;
}

inline g2time_span& g2time_span::operator-=(const g2time_span& ts)
{
    set(total_seconds() - ts.total_seconds());
    return *this;
}

inline bool g2time_span::operator==(const g2time_span& right) const
{
    return (right._days == _days)
        && (right._hours == _hours)
        && (right._minutes == _minutes)
        && (right._seconds == _seconds);
}

///////////////////////////////////////////////////////////////////////////////

inline g2time_span operator-(const g2time& left, const g2time& right)
{
    return g2_time_subtract_time(&left, &right);
}

inline g2time& operator+=(g2time& left, const g2time_span& ts)
{
    left = g2_time_plus_span(&left, &ts);
    return left;
}

inline g2time& operator-=(g2time& left, const g2time_span& ts)
{
    left = g2_time_subtract_span(&left, &ts);
    return left;
}

inline g2time operator+(const g2time& time, const g2time_span& ts)
{
    g2time t(time);
    return t += ts;
}

inline g2time operator-(const g2time& time, const g2time_span& ts)
{
    g2time t(time);
    return t -= ts;
}

inline g2time operator+(const g2time_span& ts, const g2time& time)
{
    return time + ts;
}

}   // end of client

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_FOUNDATION_TIME_SPAN_H


// <EOF>

