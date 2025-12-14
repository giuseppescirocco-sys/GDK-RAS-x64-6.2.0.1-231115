// g2color.hpp : header implementation file
//

#ifndef _G2_CLIENT_DLL_FOUNDATION_COLOR_HPP
#define _G2_CLIENT_DLL_FOUNDATION_COLOR_HPP
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#ifndef _G2_CLIENT_DLL_FOUNDATION_COLOR_H
#error g2color.hpp requires g2color.h to be included first
#endif

///////////////////////////////////////////////////////////////////////////////

namespace client {

inline g2color::g2color(const G2COLOR::BASE& r) {}
inline g2color::g2color() {}
inline void g2color::from(const G2COLOR::BASE& r) {}
inline void g2color::to(G2COLOR::BASE& l) const {}

///////////////////////////////////////////////////////////////////////////////

inline g2rgb_color::g2rgb_color(const G2COLOR::G2RGB_COLOR& r)
    : g2color(r._base)
    , _red(r._red)
    , _green(r._green)
    , _blue(r._blue)
    , _alpha(r._alpha)
{
}

inline void g2rgb_color::from(const G2COLOR::G2RGB_COLOR& r)
{
    g2color::from(r._base);
    _red = r._red;
    _green = r._green;
    _blue = r._blue;
    _alpha = r._alpha;
}

inline void g2rgb_color::to(G2COLOR::G2RGB_COLOR& l) const
{
    g2color::to(l._base);
    l._red = _red;
    l._green = _green;
    l._blue = _blue;
    l._alpha = _alpha;
}

inline void g2rgb_color::set(uint8_t r, uint8_t g, uint8_t b, uint8_t a /*= 255*/)
{
    _red = r;
    _green = g;
    _blue = b;
    _alpha = a;
}

inline bool g2rgb_color::operator==(const g2rgb_color& right) const
{
    return (right._red == _red)
        && (right._green == _green)
        && (right._blue == _blue)
        && (right._alpha == _alpha);
}

}   // end of client

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_FOUNDATION_COLOR_HPP


// <EOF>

