// g2shape.h : header file
//

#ifndef _G2_CLIENT_DLL_FOUNDATION_SHAPE_H
#define _G2_CLIENT_DLL_FOUNDATION_SHAPE_H
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <include/g2_define.h>
#include <float.h>
#include <vector>

///////////////////////////////////////////////////////////////////////////////

namespace client {

    class g2shape {
    public:
        static constexpr int8_t SHAPE_INVALID       = G2SHAPE::SHAPE_INVALID;
        static constexpr int8_t SHAPE_POINT         = G2SHAPE::SHAPE_POINT;
        static constexpr int8_t SHAPE_LINE          = G2SHAPE::SHAPE_LINE;
        static constexpr int8_t SHAPE_RECTANGLE     = G2SHAPE::SHAPE_RECTANGLE;
        static constexpr int8_t SHAPE_POLYGON       = G2SHAPE::SHAPE_POLYGON;
        static constexpr int8_t SHAPE_POINTF32      = G2SHAPE::SHAPE_POINTF32;
        static constexpr int8_t SHAPE_LINEF32       = G2SHAPE::SHAPE_LINEF32;
        static constexpr int8_t SHAPE_RECTANGLEF32  = G2SHAPE::SHAPE_RECTANGLEF32;
        static constexpr int8_t SHAPE_POLYGONF32    = G2SHAPE::SHAPE_POLYGONF32;
    protected:
        explicit g2shape(const G2SHAPE::BASE& r);
        explicit g2shape(int8_t type) :_type(type) {}
    public:
        virtual ~g2shape() {}
        void from(const G2SHAPE::BASE& r);
        void to(G2SHAPE::BASE& l) const;
    public:
        int8_t type() const { return _type; }
        bool operator==(const g2shape& right) const;
        bool operator!=(const g2shape& right) const { return !operator==(right); }
    protected:
        int8_t _version;
        int8_t _type;
    };

    ///////////////////////////////////////////////////////////////////////////

    class g2point : public g2shape {
    public:
        explicit g2point(const G2SHAPE::G2POINT& r);
        g2point();
        g2point(int32_t x, int32_t y);
        void from(const G2SHAPE::G2POINT& r);
        void to(G2SHAPE::G2POINT& l) const;
    public:
        void set(int32_t x, int32_t y) { _x = x, _y = y; }
        void set_x(int32_t x) { _x = x; }
        void set_y(int32_t y) { _y = y; }
        void offset_by(int32_t x, int32_t y) { _x += x; _y += y; }
        void offset_by(const g2point& point) { offset_by(point.x(), point.y()); }
        int32_t x() const { return _x; }
        int32_t y() const { return _y; }
    public:
        bool operator==(const g2point& right) const;
        bool operator!=(const g2point& right) const { return !operator==(right); }
    private:
        int32_t _x;
        int32_t _y;
    };

    ///////////////////////////////////////////////////////////////////////////

    class g2point_f32 : public g2shape {
    public:
        explicit g2point_f32(const G2SHAPE::G2POINTF32& r);
        g2point_f32();
        g2point_f32(float x, float y);
        void from(const G2SHAPE::G2POINTF32& r);
        void to(G2SHAPE::G2POINTF32& l) const;
    public:
        void set(float x, float y) { _x = x, _y = y; }
        void offset_by(float x, float y) { _x += x; _y += y; }
        void offset_by(const g2point_f32& point) { offset_by(point.x(), point.y()); }
        float x() const { return _x; }
        float y() const { return _y; }
    public:
        bool operator==(const g2point_f32& right) const;
        bool operator!=(const g2point_f32& right) const { return !operator==(right); }
    private:
        float _x;
        float _y;
    };

    ///////////////////////////////////////////////////////////////////////////

    class g2rectangle;
    class g2line : public g2shape {
    public:
        explicit g2line(const G2SHAPE::G2LINE& r);
        g2line();
        g2line(int32_t x1, int32_t y1, int32_t x2, int32_t y2);
        g2line(const g2point& start, const g2point& end);
        void from(const G2SHAPE::G2LINE& r);
        void to(G2SHAPE::G2LINE& l) const;
    public:
        void set(const g2point& start, const g2point& end) { _start = start; _end = end; }
        void offset_by(const g2point& point) { _start.offset_by(point); _end.offset_by(point); }
        bool make_rectangle(g2rectangle* rectangle) const;
        const g2point& start() const { return _start; }
        const g2point& end() const { return _end; }
        int32_t length() const;
    public:
        bool operator==(const g2line& right) const;
        bool operator!=(const g2line& right) const { return !operator==(right); }
    private:
        g2point _start;
        g2point _end;
    };

    ///////////////////////////////////////////////////////////////////////////

    class g2rectangle_f32;
    class g2line_f32 : public g2shape {
    public:
        explicit g2line_f32(const G2SHAPE::G2LINEF32& r);
        g2line_f32();
        g2line_f32(float x1, float y1, float x2, float y2);
        g2line_f32(const g2point_f32& start, const g2point_f32& end);
        void from(const G2SHAPE::G2LINEF32& r);
        void to(G2SHAPE::G2LINEF32& l) const;
    public:
        void set(const g2point_f32& start, const g2point_f32& end) { _start = start; _end = end; }
        void offset_by(const g2point_f32& point) { _start.offset_by(point); _end.offset_by(point); }
        bool make_rectangle(g2rectangle_f32* rectangle) const;
        const g2point_f32& start() const { return _start; }
        const g2point_f32& end() const { return _end; }
        float length() const;
    public:
        bool operator==(const g2line_f32& right) const;
        bool operator!=(const g2line_f32& right) const { return !operator==(right); }
    private:
        g2point_f32 _start;
        g2point_f32 _end;
    };

    ///////////////////////////////////////////////////////////////////////////

    class g2polygon;
    class g2rectangle : public g2shape {
    public:
        explicit g2rectangle(const G2SHAPE::G2RECTANGLE& r);
        g2rectangle();
        g2rectangle(int32_t x1, int32_t y1, int32_t x2, int32_t y2);
        g2rectangle(const g2point& lt, const g2point& br);
        void from(const G2SHAPE::G2RECTANGLE& r);
        void to(G2SHAPE::G2RECTANGLE& l) const;
    public:
        void set(const g2point& lt, const g2point& br) { _left_top = lt, _bottom_right = br; }
        void offset_by(const g2point& point) { _left_top.offset_by(point); _bottom_right.offset_by(point); }
        bool make_polygon(g2polygon* polygon) const;
        const g2point& left_top() const { return _left_top; }
        const g2point& bottom_right() const { return _bottom_right; }
    public:
        bool operator==(const g2rectangle& right) const;
        bool operator!=(const g2rectangle& right) const { return !operator==(right); }
    private:
        g2point _left_top;
        g2point _bottom_right;
    };

    //////////////////////////////////////////////////////////////////////

    class g2polygon_f32;
    class g2rectangle_f32 : public g2shape {
    public:
        explicit g2rectangle_f32(const G2SHAPE::G2RECTANGLEF32& r);
        g2rectangle_f32();
        g2rectangle_f32(float x1, float y1, float x2, float y2);
        g2rectangle_f32(const g2point_f32& lt, const g2point_f32& br);
        void from(const G2SHAPE::G2RECTANGLEF32& r);
        void to(G2SHAPE::G2RECTANGLEF32& l) const;
    public:
        void set(const g2point_f32& lt, const g2point_f32& br) { _left_top = lt, _bottom_right = br; }
        void offset_by(const g2point_f32& point) { _left_top.offset_by(point); _bottom_right.offset_by(point); }
        bool make_polygon(g2polygon_f32* polygon) const;
        const g2point_f32& left_top() const { return _left_top; }
        const g2point_f32& bottom_right() const { return _bottom_right; }
    public:
        bool operator==(const g2rectangle_f32& right) const;
        bool operator!=(const g2rectangle_f32& right) const { return !operator==(right); }
    private:
        g2point_f32 _left_top;
        g2point_f32 _bottom_right;
    };

    //////////////////////////////////////////////////////////////////////

    class g2polygon : public g2shape {
    public:
        explicit g2polygon(const G2SHAPE::G2POLYGON& r);
        g2polygon();
        void from(const G2SHAPE::G2POLYGON& r);
        void to(G2SHAPE::G2POLYGON& l, std::vector<G2SHAPE::G2POINT>& buf) const;
    public:
        void set_points(const std::vector<g2point>& points) { _points = points; }
        void add_point(const g2point& point) { _points.push_back(point); }
        void add_point(int32_t x, int32_t y) { _points.push_back(g2point(x, y)); }
        void clear_points() { _points.clear(); }
        void remove_last_point();
        const std::vector<g2point>& points() const { return _points; }
              std::vector<g2point>& points() { return _points; }
        g2point centroid_point() const;
    public:
        bool operator==(const g2polygon& right) const;
        bool operator!=(const g2polygon& right) const { return !operator==(right); }
    private:
        std::vector<g2point> _points;
    };

    //////////////////////////////////////////////////////////////////////

    class g2polygon_f32 : public g2shape {
    public:
        explicit g2polygon_f32(const G2SHAPE::G2POLYGONF32& r);
        g2polygon_f32();
        void from(const G2SHAPE::G2POLYGONF32& r);
        void to(G2SHAPE::G2POLYGONF32& l, std::vector<G2SHAPE::G2POINTF32>& buf) const;
    public:
        void set_points(const std::vector<g2point_f32>& points) { _points = points; }
        void add_point(const g2point_f32& point) { _points.push_back(point); }
        void add_point(float x, float y) { _points.push_back(g2point_f32(x, y)); }
        void clear_points() { _points.clear(); }
        void remove_last_point();
        const std::vector<g2point_f32>& points() const { return _points; }
              std::vector<g2point_f32>& points() { return _points; }
        g2point_f32 centroid_point() const;
    public:
        bool operator==(const g2polygon_f32& right) const;
        bool operator!=(const g2polygon_f32& right) const { return !operator ==(right); }
    private:
        std::vector<g2point_f32> _points;
    };

}   // end of client

#include <foundation/g2shape.hpp>

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_FOUNDATION_SHAPE_H


// <EOF>

