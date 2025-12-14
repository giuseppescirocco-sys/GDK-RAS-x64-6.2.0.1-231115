// g2scope.h : header file
//

#ifndef _G2_CLIENT_DLL_FOUNDATION_SCOPE_H
#define _G2_CLIENT_DLL_FOUNDATION_SCOPE_H
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <foundation/g2spot.h>

///////////////////////////////////////////////////////////////////////////////

namespace client {

    class g2scope : public G2SCOPE {
    public:
        g2scope();
        g2scope(const g2spot& begin, const g2spot& end);
        g2scope(const G2SCOPE& scope);
    public:
        g2spot begin() const { return _begin; }
        g2spot end() const   { return _end; }

        void set_begin(const g2spot& spot) { _begin = spot; }
        void set_end(const g2spot& spot)   { _end = spot;   }
        void clear();
    public:
        bool contains(const g2spot& spot) const;
        bool contains_day(const g2time& time) const;
        bool contains_hour(const g2time& time) const;
        bool contains_min(const g2time& time) const;
        bool is_overlap(const g2scope& scope) const;
    public:
        g2scope overlapped_scope(const g2scope& scope) const;
        g2scope merged_scope(const g2scope& scope) const;
    public:
        g2scope& operator=(const g2scope& r);
        bool operator==(const g2scope& r) const;
        bool operator!=(const g2scope& r) const { return !operator==(r); }
    };

}   // end of client

#include <foundation/g2scope.hpp>

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_FOUNDATION_SCOPE_H


// <EOF>

