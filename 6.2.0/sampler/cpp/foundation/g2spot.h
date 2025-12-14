// g2spot.h : header file
//

#ifndef _G2_CLIENT_DLL_FOUNDATION_SPOT_H
#define _G2_CLIENT_DLL_FOUNDATION_SPOT_H
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <include/g2_define.h>
#include <foundation/g2time.h>
#include <foundation/g2time_span.h>

///////////////////////////////////////////////////////////////////////////////

namespace client {

    class g2spot : public G2SPOT {
    public:
        static constexpr uint32_t INVALID_SEGMENT_ID = G2SPOT::INVALID_SEGMENT_ID;
        static constexpr uint32_t INVALID_SPOT_TICK  = G2SPOT::INVALID_SPOT_TICK;
    public:
        g2spot();
        g2spot(uint32_t segmentId, const g2time& time, uint32_t tick = 0);
        g2spot(const g2spot& spot);
        g2spot(const G2SPOT& spot);
    public:
        uint32_t segment_id() const { return _segment; }
        g2time time() const { return _time; }
        uint32_t tick() const { return _tick; }
    public:
        void set(uint32_t segment_id, const g2time& time, uint32_t tick = 0);
        void set_segment_id(uint32_t segment_id) { _segment = segment_id; }
        void set_time(const g2time& time) { _time = time;}
        void set_tick(uint32_t tick) { _tick = tick; }
    public:
        bool is_valid() const;
        void make_invalid();
    public:
        static int32_t compare(const g2spot& a, const g2spot& b);
    public:
        bool operator==(const g2spot& r) const { return (0 == g2spot::compare(*this, r)); }
        bool operator!=(const g2spot& r) const { return !operator==(r); }
        bool operator< (const g2spot& r) const { return (0 <  g2spot::compare(*this, r)); }
        bool operator<=(const g2spot& r) const { return (0 <= g2spot::compare(*this, r)); }
        bool operator> (const g2spot& r) const { return (0 >  g2spot::compare(*this, r)); }
        bool operator>=(const g2spot& r) const { return (0 >= g2spot::compare(*this, r)); }
    public:
        g2spot& operator= (const g2spot& r);
        g2spot  operator+ (const g2time_span& dt) const { return g2spot(*this) += dt; }
        g2spot& operator+=(const g2time_span& dt) { set(_segment, _time + dt, _tick); return *this; }
        g2spot  operator- (const g2time_span& dt) const { return g2spot(*this) -= dt; }
        g2spot& operator-=(const g2time_span& dt) { set(_segment, _time - dt, _tick); return *this; }
    public:
        static g2spot prev_hour(const g2spot& spot);
        static g2spot prev_day(const g2spot& spot);
        static bool is_same_second(const g2spot& a, const g2spot& b);
        static bool is_same_minute(const g2spot& a, const g2spot& b);
        static bool is_same_hour(const g2spot& a, const g2spot& b);
        static bool is_same_day(const g2spot& a, const g2spot& b);
    public:
        static uint32_t current_tick();
        static uint32_t diff_tick(uint32_t t1, uint32_t t2);
    };

}   // end of client

#include <foundation/g2spot.hpp>

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_FOUNDATION_SPOT_H


// <EOF>

