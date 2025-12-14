// g2time.h : header file
//

#ifndef _G2_CLIENT_DLL_FOUNDATION_TIME_H
#define _G2_CLIENT_DLL_FOUNDATION_TIME_H
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <include/g2_define.h>

///////////////////////////////////////////////////////////////////////////////

namespace client {

    class g2time : public G2TIME {
    public:
        using DAY_OF_WEEK = G2TIME::DAY_OF_WEEK;
    public:
        g2time(int32_t year, int32_t month, int32_t day, int32_t hour = 0, int32_t minute = 0, int32_t second = 0, int32_t millisecond = 0);
        g2time(const g2time& right);
        g2time(const G2TIME& right);
        g2time();
        explicit g2time(time_t64 t, int32_t millisecond = 0);
    public:
        bool is_valid() const;
        int32_t year() const;
        int32_t month() const;
        int32_t day() const;
        int32_t hour() const;
        int32_t minute() const;
        int32_t second() const;
        int32_t millisecond() const;
        DAY_OF_WEEK day_of_week() const;
    public:
        void make_invalid();
        void set(int32_t year, int32_t month, int32_t day, int32_t hour = 0, int32_t minute = 0, int32_t second = 0, int32_t millisecond = 0);
        void set(const g2time& right);
        void set_millisecond(int32_t millisecond);
        g2time& operator=(const g2time& t) { set(t); return *this; }
    public:
        bool operator==(const g2time& t) const { return _time == t._time; }
        bool operator!=(const g2time& t) const { return _time != t._time; }
        bool operator<=(const g2time& t) const { return to_ordered_uint64() <= t.to_ordered_uint64(); }
        bool operator< (const g2time& t) const { return to_ordered_uint64() <  t.to_ordered_uint64(); }
        bool operator>=(const g2time& t) const { return to_ordered_uint64() >= t.to_ordered_uint64(); }
        bool operator> (const g2time& t) const { return to_ordered_uint64() >  t.to_ordered_uint64(); }
    public:
        time_t64 to_time_t() const;
        void from_time_t(time_t64 t, int32_t millisecond = 0);
        time_t64 utc_time() const;
        void from_utc_time(time_t64 t, int32_t millisecond = 0);
        uint64_t to_uint64() const { return _time; }
        void from_uint64(uint64_t i) { _time = i; }
        uint64_t to_ordered_uint64() const;
        void from_ordered_uint64(uint64_t i);
    public:
        static bool is_leap_year(int32_t year);
        static int32_t days_in_month(int32_t year, int32_t month);
        static g2time current_time();
        static bool is_same_date(const g2time& a, const g2time& b);
        static bool is_same_hour(const g2time& a, const g2time& b);
        static bool is_same_minute(const g2time& a, const g2time& b);
        static bool is_same_second(const g2time& a, const g2time& b);
    };

}   // end of client

#include <foundation/g2time.hpp>

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_FOUNDATION_TIME_H


// <EOF>

