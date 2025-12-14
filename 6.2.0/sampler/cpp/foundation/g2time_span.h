// g2time_span.h : header file
//

#ifndef _G2_CLIENT_DLL_FOUNDATION_TIME_SPAN_H
#define _G2_CLIENT_DLL_FOUNDATION_TIME_SPAN_H
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <foundation/g2time.h>

///////////////////////////////////////////////////////////////////////////////

namespace client {

    class g2time_span : public G2TIME_SPAN {
    public:
        g2time_span() { set(0, 0, 0, 0); }
        g2time_span(int32_t days, int32_t hours, int32_t minutes, int32_t seconds) { set(days, hours, minutes, seconds); }
        g2time_span(const g2time_span& ts) { set(ts); }
        g2time_span(const G2TIME_SPAN& ts) : G2TIME_SPAN(ts) {}
        explicit g2time_span(int32_t total_seconds) { set(total_seconds); }
    public:
        int32_t days()          const { return _days;     }
        int32_t hours()         const { return _hours;    }
        int32_t minutes()       const { return _minutes;  }
        int32_t seconds()       const { return _seconds;  }
        int32_t total_hours()   const { return _days * 24 + _hours; }
        int32_t total_minutes() const { return total_hours() * 60 + _minutes;   }
        int32_t total_seconds() const { return total_minutes() * 60 + _seconds; }
    public:
        void set(int32_t days, int32_t hours, int32_t minutes, int32_t seconds);
        void set(int32_t total_seconds);
        void set(const g2time_span& ts);
    public:
        g2time_span& operator= (const g2time_span& ts) { set(ts); return *this; }
        g2time_span& operator+=(const g2time_span& ts);
        g2time_span& operator-=(const g2time_span& ts);
        g2time_span  operator+ (const g2time_span& ts) const { return g2time_span(*this) += ts; }
        g2time_span  operator- (const g2time_span& ts) const { return g2time_span(*this) -= ts; }
    public:
        bool operator==(const g2time_span& ts) const;
        bool operator!=(const g2time_span& ts) const { return !operator==(ts); }
        bool operator< (const g2time_span& ts) const { return total_seconds() <  ts.total_seconds(); }
        bool operator<=(const g2time_span& ts) const { return total_seconds() <= ts.total_seconds(); }
        bool operator> (const g2time_span& ts) const { return total_seconds() >  ts.total_seconds(); }
        bool operator>=(const g2time_span& ts) const { return total_seconds() >= ts.total_seconds(); }
    };

    g2time_span operator-(const g2time& left, const g2time& right);
    g2time& operator+=(g2time& left, const g2time_span& ts);
    g2time& operator-=(g2time& left, const g2time_span& ts);
    g2time  operator+ (const g2time& time, const g2time_span& ts);
    g2time  operator- (const g2time& time, const g2time_span& ts);
    g2time  operator+ (const g2time_span& ts, const g2time& time);

}   // end of client

#include <foundation/g2time_span.hpp>

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_FOUNDATION_TIME_SPAN_H


// <EOF>

