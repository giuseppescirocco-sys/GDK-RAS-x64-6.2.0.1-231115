// g2shape.hpp : header implementation file
//

#ifndef _G2_CLIENT_DLL_FOUNDATION_SHAPE_HPP
#define _G2_CLIENT_DLL_FOUNDATION_SHAPE_HPP
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#ifndef _G2_CLIENT_DLL_FOUNDATION_SHAPE_H
#error g2shape.hpp requires g2shape.h to be included first
#endif

#include <cmath>

///////////////////////////////////////////////////////////////////////////////

namespace client {

inline g2shape::g2shape(const G2SHAPE::BASE& r)
    : _type(r._type)
{
}

inline void g2shape::from(const G2SHAPE::BASE& r)
{
    _type = r._type;
}

inline void g2shape::to(G2SHAPE::BASE& l) const
{
    l._type = _type;
}

inline bool g2shape::operator==(const g2shape& right) const
{
    return (right._type == _type);
}

///////////////////////////////////////////////////////////////////////////////

inline g2point::g2point(const G2SHAPE::G2POINT& r)
    : g2shape(r._base)
    , _x(r._x)
    , _y(r._y)
{
}

inline g2point::g2point()
    : g2shape(SHAPE_POINT)
    , _x(0)
    , _y(0)
{
}

inline g2point::g2point(int32_t x, int32_t y)
    : g2shape(SHAPE_POINT)
    , _x(x)
    , _y(y)
{
}

inline void g2point::from(const G2SHAPE::G2POINT& r)
{
    g2shape::from(r._base);
    _x = r._x;
    _y = r._y;
}

inline void g2point::to(G2SHAPE::G2POINT& l) const
{
    g2shape::to(l._base);
    l._x = _x;
    l._y = _y;
}

inline bool g2point::operator==(const g2point& right) const
{
    return (g2shape::operator==(right))
        && (right._x == _x)
        && (right._y == _y);
}

///////////////////////////////////////////////////////////////////////////////

inline g2point_f32::g2point_f32(const G2SHAPE::G2POINTF32& r)
    : g2shape(r._base)
    , _x(r._x)
    , _y(r._y)
{
}

inline g2point_f32::g2point_f32()
    : g2shape(SHAPE_POINTF32)
    , _x(0.0F)
    , _y(0.0F)
{
}

inline g2point_f32::g2point_f32(float x, float y)
    : g2shape(SHAPE_POINTF32)
    , _x(x)
    , _y(y)
{
}

inline void g2point_f32::from(const G2SHAPE::G2POINTF32& r)
{
    g2shape::from(r._base);
    _x = r._x;
    _y = r._y;
}

inline void g2point_f32::to(G2SHAPE::G2POINTF32& l) const
{
    g2shape::to(l._base);
    l._x = _x;
    l._y = _y;
}

inline bool g2point_f32::operator==(const g2point_f32& right) const
{
    return (g2shape::operator==(right))
        && (right._x == _x)
        && (right._y == _y);
}

///////////////////////////////////////////////////////////////////////////////

inline g2line::g2line(const G2SHAPE::G2LINE& r)
    : g2shape(r._base)
    , _start(r._start)
    , _end(r._end)
{
}

inline g2line::g2line()
    : g2shape(SHAPE_LINE)
{
}

inline g2line::g2line(int32_t x1, int32_t y1, int32_t x2, int32_t y2)
    : g2shape(SHAPE_LINE)
    , _start(x1, y1)
    , _end(x2, y2)
{
}

inline g2line::g2line(const g2point& start, const g2point& end)
    : g2shape(SHAPE_LINE)
    , _start(start)
    , _end(end)
{
}

inline void g2line::from(const G2SHAPE::G2LINE& r)
{
    g2shape::from(r._base);
    _start.from(r._start);
    _end.from(r._end);
}

inline void g2line::to(G2SHAPE::G2LINE& l) const
{
    g2shape::to(l._base);
    _start.to(l._start);
    _end.to(l._end);
}

inline bool g2line::make_rectangle(g2rectangle* rectangle) const
{
    if (_start.x() == _end.x() || _start.y() == _end.y()) {
        return false;
    }

    int32_t l = std::min<int32_t>(_start.x(), _end.x());
    int32_t r = std::max<int32_t>(_start.x(), _end.x());
    int32_t t = std::min<int32_t>(_start.y(), _end.y());
    int32_t b = std::max<int32_t>(_start.y(), _end.y());
    rectangle->set(g2point(l, t), g2point(r, b));
    return true;
}

inline int32_t g2line::length() const
{
    int32_t dx = std::abs(_start.x() - _end.x());
    int32_t dy = std::abs(_start.y() - _end.y());
    return static_cast<int32_t>(std::roundf(std::sqrtf(static_cast<float>(dx * dx + dy * dy))));
}

inline bool g2line::operator==(const g2line& right) const
{
    return (g2shape::operator==(right))
        && (right._start == _start)
        && (right._end == _end);
}

///////////////////////////////////////////////////////////////////////////////

inline g2line_f32::g2line_f32(const G2SHAPE::G2LINEF32& r)
    : g2shape(r._base)
    , _start(r._start)
    , _end(r._end)
{
}

inline g2line_f32::g2line_f32()
    : g2shape(SHAPE_LINEF32)
{
}

inline g2line_f32::g2line_f32(float x1, float y1, float x2, float y2)
    : g2shape(SHAPE_LINEF32)
    , _start(x1, y1)
    , _end(x2, y2)
{
}

inline g2line_f32::g2line_f32(const g2point_f32& start, const g2point_f32& end)
    : g2shape(SHAPE_LINEF32)
    , _start(start)
    , _end(end)
{
}

inline void g2line_f32::from(const G2SHAPE::G2LINEF32& r)
{
    g2shape::from(r._base);
    _start.from(r._start);
    _end.from(r._end);
}

inline void g2line_f32::to(G2SHAPE::G2LINEF32& l) const
{
    g2shape::to(l._base);
    _start.to(l._start);
    _end.to(l._end);
}

inline bool g2line_f32::make_rectangle(g2rectangle_f32* rectangle) const
{
    if (_start.x() == _end.x() || _start.y() == _end.y()) {
        return false;
    }

    float l = std::min<float>(_start.x(), _end.x());
    float r = std::max<float>(_start.x(), _end.x());
    float t = std::min<float>(_start.y(), _end.y());
    float b = std::max<float>(_start.y(), _end.y());
    rectangle->set(g2point_f32(l, t), g2point_f32(r, b));
    return true;
}

inline float g2line_f32::length() const
{
    float dx = std::abs(_start.x() - _end.x());
    float dy = std::abs(_start.y() - _end.y());
    return std::sqrtf(dx * dx + dy * dy);
}

inline bool g2line_f32::operator==(const g2line_f32& right) const
{
    return (g2shape::operator==(right))
        && (right._start == _start)
        && (right._end == _end);
}

///////////////////////////////////////////////////////////////////////////////

inline g2rectangle::g2rectangle(const G2SHAPE::G2RECTANGLE& r)
    : g2shape(r._base)
    , _left_top(r._left_top)
    , _bottom_right(r._bottom_right)
{
}

inline g2rectangle::g2rectangle()
    : g2shape(SHAPE_RECTANGLE)
{
}

inline g2rectangle::g2rectangle(int32_t x1, int32_t y1, int32_t x2, int32_t y2)
    : g2shape(SHAPE_RECTANGLE)
    , _left_top(x1, y1)
    , _bottom_right(x2, y2)
{
}

inline g2rectangle::g2rectangle(const g2point& lt, const g2point& br)
    : g2shape(SHAPE_RECTANGLE)
    , _left_top(lt)
    , _bottom_right(br)
{
}

inline void g2rectangle::from(const G2SHAPE::G2RECTANGLE& r)
{
    g2shape::from(r._base);
    _left_top.from(r._left_top);
    _bottom_right.from(r._bottom_right);
}

inline void g2rectangle::to(G2SHAPE::G2RECTANGLE& l) const
{
    g2shape::to(l._base);
    _left_top.to(l._left_top);
    _bottom_right.to(l._bottom_right);
}

inline bool g2rectangle::make_polygon(g2polygon* polygon) const
{
    polygon->add_point(_left_top);
    polygon->add_point(g2point(_left_top.x(), _bottom_right.y()));
    polygon->add_point(_bottom_right);
    polygon->add_point(g2point(_bottom_right.x(), _left_top.y()));

    return true;
}

inline bool g2rectangle::operator==(const g2rectangle& right) const
{
    return (g2shape::operator==(right))
        && (right._left_top == _left_top)
        && (right._bottom_right == _bottom_right);
}

///////////////////////////////////////////////////////////////////////////////

inline g2rectangle_f32::g2rectangle_f32(const G2SHAPE::G2RECTANGLEF32& r)
    : g2shape(r._base)
    , _left_top(r._left_top)
    , _bottom_right(r._bottom_right)
{
}

inline g2rectangle_f32::g2rectangle_f32()
    : g2shape(SHAPE_RECTANGLEF32)
{
}

inline g2rectangle_f32::g2rectangle_f32(float x1, float y1, float x2, float y2)
    : g2shape(SHAPE_RECTANGLEF32)
    , _left_top(x1, y1)
    , _bottom_right(x2, y2)
{
}

inline g2rectangle_f32::g2rectangle_f32(const g2point_f32& lt, const g2point_f32& br)
    : g2shape(SHAPE_RECTANGLEF32)
    , _left_top(lt)
    , _bottom_right(br)
{
}

inline void g2rectangle_f32::from(const G2SHAPE::G2RECTANGLEF32& r)
{
    g2shape::from(r._base);
    _left_top.from(r._left_top);
    _bottom_right.from(r._bottom_right);
}

inline void g2rectangle_f32::to(G2SHAPE::G2RECTANGLEF32& l) const
{
    g2shape::to(l._base);
    _left_top.to(l._left_top);
    _bottom_right.to(l._bottom_right);
}

inline bool g2rectangle_f32::make_polygon(g2polygon_f32* polygon) const
{
    polygon->add_point(_left_top);
    polygon->add_point(g2point_f32(_left_top.x(), _bottom_right.y()));
    polygon->add_point(_bottom_right);
    polygon->add_point(g2point_f32(_bottom_right.x(), _left_top.y()));
    return true;
}

inline bool g2rectangle_f32::operator==(const g2rectangle_f32& right) const
{
    return (g2shape::operator==(right))
        && (right._left_top == _left_top)
        && (right._bottom_right == _bottom_right);
}

///////////////////////////////////////////////////////////////////////////////

inline g2polygon::g2polygon(const G2SHAPE::G2POLYGON& r)
    : g2shape(r._base)
{
    if (!!r._ptr && r._len) {
        _points.resize(r._len);
        for (uint32_t i = 0; i < r._len; ++i) {
            _points[i].from(r._ptr[i]);
        }
    }
}

inline g2polygon::g2polygon()
    : g2shape(SHAPE_POLYGON)
{
}

inline void g2polygon::from(const G2SHAPE::G2POLYGON& r)
{
    if (!!r._ptr && r._len) {
        _points.resize(r._len);
        for (uint32_t i = 0; i < r._len; ++i) {
            _points[i].from(r._ptr[i]);
        }
    }
    else {
        _points.clear();
    }
}

inline void g2polygon::to(G2SHAPE::G2POLYGON& l, std::vector<G2SHAPE::G2POINT>& buf) const
{
    g2shape::to(l._base);
    if (_points.empty()) {
        l._ptr = nullptr;
        l._len = 0;
    }
    else {
        buf.resize(_points.size());
        uint32_t i = 0;
        for (const auto& point : _points) {
            point.to(buf[i]);
            i += 1;
        }
        l._ptr = &buf[0];
        l._len = (uint32_t)buf.size();
    }
}

inline void g2polygon::remove_last_point()
{
    if (!_points.empty()) {
        _points.pop_back();
    }
}

inline g2point g2polygon::centroid_point() const
{
    float centerX = 0.0F, centerY = 0.0F;
    float area = 0.0F;

    int32_t first_index = 0;
    int32_t count = static_cast<int32_t>(_points.size());

    for ( ; first_index < count; ++first_index) {
        int32_t second_index = (first_index + 1) % count;

        const g2point& first_point = _points[first_index];
        const g2point& second_point = _points[second_index];

        float factor = static_cast<float>(((first_point.x() * second_point.y()) - (second_point.x() * first_point.y())));
        area += factor;

        centerX += (first_point.x() + second_point.x()) * factor;
        centerY += (first_point.y() + second_point.y()) * factor;
    }

    area /= 2.0F;
    area *= 6.0F;

    float factor = 1.0F / area;
    centerX *= factor;
    centerY *= factor;

    return g2point((int32_t)centerX, (int32_t)centerY);
}

inline bool g2polygon::operator==(const g2polygon& right) const
{
    return (g2shape::operator==(right))
        && (right._points == _points);
}

///////////////////////////////////////////////////////////////////////////////

inline g2polygon_f32::g2polygon_f32(const G2SHAPE::G2POLYGONF32& r)
    : g2shape(r._base)
{
    if (!!r._ptr && r._len) {
        _points.resize(r._len);
        for (uint32_t i = 0; i < r._len; ++i) {
            _points[i].from(r._ptr[i]);
        }
    }
}

inline g2polygon_f32::g2polygon_f32()
    : g2shape(SHAPE_POLYGONF32)
{
}

inline void g2polygon_f32::from(const G2SHAPE::G2POLYGONF32& r)
{
    if (!!r._ptr && r._len) {
        _points.resize(r._len);
        for (uint32_t i = 0; i < r._len; ++i) {
            _points[i].from(r._ptr[i]);
        }
    }
    else {
        _points.clear();
    }
}

inline void g2polygon_f32::to(G2SHAPE::G2POLYGONF32& l, std::vector<G2SHAPE::G2POINTF32>& buf) const
{
    g2shape::to(l._base);
    if (_points.empty()) {
        l._ptr = nullptr;
        l._len = 0;
    }
    else {
        buf.resize(_points.size());
        uint32_t i = 0;
        for (const auto& point : _points) {
            point.to(buf[i]);
            i += 1;
        }
        l._ptr = &buf[0];
        l._len = (uint32_t)buf.size();
    }
}

inline void g2polygon_f32::remove_last_point()
{
    if (!_points.empty()) {
        _points.pop_back();
    }
}

inline g2point_f32 g2polygon_f32::centroid_point() const
{
    float centerX = 0.0F, centerY = 0.0F;
    float area = 0.0F;

    int32_t first_index = 0;
    int32_t count = static_cast<int32_t>(_points.size());

    for ( ; first_index < count; ++first_index) {
        int32_t second_index = (first_index + 1) % count;

        const g2point_f32& first_point = _points[first_index];
        const g2point_f32& second_point = _points[second_index];

        float factor = static_cast<float>(((first_point.x() * second_point.y()) - (second_point.x() * first_point.y())));
        area += factor;

        centerX += (first_point.x() + second_point.x()) * factor;
        centerY += (first_point.y() + second_point.y()) * factor;
    }

    area /= 2.0F;
    area *= 6.0F;

    float factor = 1.0F / area;
    centerX *= factor;
    centerY *= factor;

    return g2point_f32(centerX, centerY);
}

inline bool g2polygon_f32::operator==(const g2polygon_f32& right) const
{
    return (g2shape::operator==(right))
        && (right._points == _points);
}

}   // end of client

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_FOUNDATION_SHAPE_HPP


// <EOF>

