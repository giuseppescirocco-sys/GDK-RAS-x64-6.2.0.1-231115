// g2color.h : header file
//

#ifndef _G2_CLIENT_DLL_FOUNDATION_COLOR_H
#define _G2_CLIENT_DLL_FOUNDATION_COLOR_H
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <include/g2_define.h>

///////////////////////////////////////////////////////////////////////////////

namespace client {

    class g2color {
    protected:
        explicit g2color(const G2COLOR::BASE& r);
        g2color();
    public:
        virtual ~g2color() {}
        void from(const G2COLOR::BASE& r);
        void to(G2COLOR::BASE& l) const;
    };

    class g2rgb_color : public g2color {
    public:
        explicit g2rgb_color(const G2COLOR::G2RGB_COLOR& r);
        g2rgb_color()
            : _red(0)
            , _green(0)
            , _blue(0)
            , _alpha(255) {}
        g2rgb_color(uint8_t r, uint8_t g, uint8_t b, uint8_t alpha = 255)
            : _red(r)
            , _green(g)
            , _blue(b)
            , _alpha(alpha) {}
        void from(const G2COLOR::G2RGB_COLOR& r);
        void to(G2COLOR::G2RGB_COLOR& l) const;
    public:
        uint8_t red()   const { return _red; }
        uint8_t green() const { return _green; }
        uint8_t blue()  const { return _blue; }
        uint8_t alpha() const { return _alpha; }

        void set(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255);
        void set_red(uint8_t red) { _red = red; }
        void set_green(uint8_t green) { _green = green; }
        void set_blue(uint8_t blue) { _blue = blue; }
        void set_alpha(uint8_t alpha) { _alpha = alpha; }

        bool operator==(const g2rgb_color& right) const;
        bool operator!=(const g2rgb_color& right) const { return !operator==(right); }
    private:
        uint8_t _red;
        uint8_t _green;
        uint8_t _blue;
        uint8_t _alpha;
    };

}   // end of client

#include <foundation/g2color.hpp>

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_FOUNDATION_COLOR_H


// <EOF>

