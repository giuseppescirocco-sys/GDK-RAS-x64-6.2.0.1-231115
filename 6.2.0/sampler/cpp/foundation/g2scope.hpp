// g2scope.hpp : header implementation file
//

#ifndef _G2_CLIENT_DLL_FOUNDATION_SCOPE_HPP
#define _G2_CLIENT_DLL_FOUNDATION_SCOPE_HPP
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#ifndef _G2_CLIENT_DLL_FOUNDATION_SCOPE_H
#error g2scope.hpp requires g2scope.h to be included first
#endif

#include <include/g2_foundation.h>

///////////////////////////////////////////////////////////////////////////////

namespace client {

inline g2scope::g2scope()
{
    _begin = g2spot();
    _end = g2spot();
}

inline g2scope::g2scope(const g2spot& begin, const g2spot& end)
{
    _begin = begin;
    _end = end;
}

inline g2scope::g2scope(const G2SCOPE& scope)
    : G2SCOPE(scope)
{
}

inline void g2scope::clear()
{
    g2_scope_clear(this);
}

inline bool g2scope::contains(const g2spot& spot) const
{
    return g2_scope_contains_spot(this, &spot);
}

inline bool g2scope::contains_day(const g2time& time) const
{
    return g2_scope_contains_day(this, &time);
}

inline bool g2scope::contains_hour(const g2time& time) const
{
    return g2_scope_contains_hour(this, &time);
}

inline bool g2scope::contains_min(const g2time& time) const
{
    return g2_scope_contains_min(this, &time);
}

inline bool g2scope::is_overlap(const g2scope& scope) const
{
    return g2_scope_is_overlap(this, &scope);
}

inline g2scope g2scope::overlapped_scope(const g2scope& scope) const
{
    return g2_scope_get_overlapped_scope(this, &scope);
}

inline g2scope g2scope::merged_scope(const g2scope& scope) const
{
    return g2_scope_get_merged_scope(this, &scope);
}

inline g2scope& g2scope::operator=(const g2scope& r)
{
    _begin = r._begin;
    _end = r._end;

    return (*this);
}

inline bool g2scope::operator==(const g2scope& r) const
{
    return begin() == r._begin && end() == r._end;
}

}   // end of client

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_FOUNDATION_SCOPE_HPP


// <EOF>

