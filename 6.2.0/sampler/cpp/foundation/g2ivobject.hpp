// g2ivobject.hpp : header implementation file
//

#ifndef _G2_CLIENT_DLL_FOUNDATION_IVOBJECT_HPP
#define _G2_CLIENT_DLL_FOUNDATION_IVOBJECT_HPP
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#ifndef _G2_CLIENT_DLL_FOUNDATION_IVOBJECT_H
#error g2ivobject.hpp requires g2ivobject.h to be included first
#endif

#include <include/g2_foundation.h>

///////////////////////////////////////////////////////////////////////////////

namespace client {

inline g2ivobject::g2ivobject(const G2IVOBJECT& r)
{
    from(r);
}

inline g2ivobject::g2ivobject()
    : _id(INVALID_ID)
    , _tracking_id(INVALID_ID)
    , _type(UNKNOWN_TYPE)
    , _direction(UNKNOWN_DIRECTION)
    , _confidence(0.0f)
    , _bounding_box()
    , _bounding_box_color(0, 0, 0, 0)
    , _rgb_colors()
    , _status(UNKNOWN_STATUS)
    , _events()
    , _colors()
    , _color_probabilities()
    , _face_info()
{
}

inline g2ivobject::g2ivobject(g2ivobject&& right) noexcept
    : _id(std::move(right._id))
    , _tracking_id(std::move(right._tracking_id))
    , _type(std::move(right._type))
    , _direction(std::move(right._direction))
    , _confidence(std::move(right._confidence))
    , _bounding_box(std::move(right._bounding_box))
    , _bounding_box_color(std::move(right._bounding_box_color))
    , _rgb_colors(std::move(right._rgb_colors))
    , _status(std::move(right._status))
    , _events(std::move(right._events))
    , _colors(std::move(right._colors))
    , _color_probabilities(std::move(right._color_probabilities))
    , _face_info(std::move(right._face_info))
{
}

inline g2ivobject& g2ivobject::operator=(g2ivobject&& right) noexcept
{
    _id = std::move(right._id);
    _tracking_id = std::move(right._tracking_id);
    _type = std::move(right._type);
    _direction = std::move(right._direction);
    _confidence = std::move(right._confidence);
    _bounding_box = std::move(right._bounding_box);
    _bounding_box_color = std::move(right._bounding_box_color);
    _rgb_colors = std::move(right._rgb_colors);
    _status = std::move(right._status);
    _events = std::move(right._events);
    _colors = std::move(right._colors);
    _color_probabilities = std::move(right._color_probabilities);
    _face_info = std::move(right._face_info);

    return *this;
}

inline void g2ivobject::from(const G2IVOBJECT& r)
{
    _id = r._id;
    _tracking_id = r._tracking_id;
    _type = r._type;
    _direction = r._direction;
    _confidence = r._confidence;
    _bounding_box.from(r._bounding_box);
    _bounding_box_color.from(r._bounding_box_color);

    if (!!r._rgb_colors_ptr && r._rgb_colors_len) {
        _rgb_colors.resize(r._rgb_colors_len);
        for (uint32_t i = 0; i < r._rgb_colors_len; ++i) {
            _rgb_colors[i].from(r._rgb_colors_ptr[i]);
        }
    }
    else {
        _rgb_colors.clear();
    }

    _status = r._status;
    _events.clear();

    if (!!r._events_ptr && r._events_len) {
        for (uint32_t i = 0; i < r._events_len; ++i) {
            _events.insert(r._events_ptr[i]);
        }
    }
    if (!!r._colors_ptr && r._colors_len) {
        _colors.resize(r._colors_len);
        for (uint32_t i = 0; i < r._colors_len; ++i) {
            _colors[i] = r._colors_ptr[i];
        }
    }
    else {
        _colors.clear();
    }

    if (!!r._color_probabilities_ptr && r._color_probabilities_len) {
        _color_probabilities.resize(r._color_probabilities_len);
        for (uint32_t i = 0; i < r._color_probabilities_len; ++i) {
            _color_probabilities[i] = r._color_probabilities_ptr[i];
        }
    }
    else {
        _color_probabilities.clear();
    }

    _face_info.from(r._face_info);
}

inline void g2ivobject::to(G2IVOBJECT& l, to_buf& buf) const
{
    l._id = _id;
    l._tracking_id = _tracking_id;
    l._type = _type;
    l._direction = _direction;
    l._confidence = _confidence;
    _bounding_box.to(l._bounding_box);
    _bounding_box_color.to(l._bounding_box_color);

    if (_rgb_colors.empty()) {
        l._rgb_colors_ptr = nullptr;
        l._rgb_colors_len = 0;
    }
    else {
        buf.rgb_colors.resize(_rgb_colors.size());
        int32_t i = 0;
        for (const auto& rgb_color : _rgb_colors) {
            rgb_color.to(buf.rgb_colors[i]);
            i += 1;
        }

        l._rgb_colors_ptr = &buf.rgb_colors[0];
        l._rgb_colors_len = (uint32_t)buf.rgb_colors.size();
    }

    l._status = _status;

    if (_events.empty()) {
        l._events_ptr = nullptr;
        l._events_len = 0;
    }
    else {
        buf.events.assign(_events.begin(), _events.end());
        l._events_ptr = &buf.events[0];
        l._events_len = (uint32_t)buf.events.size();
    }

    if (_colors.empty()) {
        l._colors_ptr = nullptr;
        l._colors_len = 0;
    }
    else {
        l._colors_ptr = &_colors[0];
        l._colors_len = (uint32_t)_colors.size();
    }

    if (_color_probabilities.empty()) {
        l._color_probabilities_ptr = nullptr;
        l._color_probabilities_len = 0;
    }
    else {
        l._color_probabilities_ptr = &_color_probabilities[0];
        l._color_probabilities_len = (uint32_t)_color_probabilities.size();
    }

    _face_info.to(l._face_info);
}

inline bool g2ivobject::color_info_type::operator==(const color_info_type& right) const
{
    return (right._color == _color)
        && (right._rgb_color == _rgb_color)
        && (right._probability == _probability);
}

inline void g2ivobject::face_info_type::from(const G2IVOBJECT::G2FACEINFO& r)
{
    _mask_on = r._mask_on;
}

inline void g2ivobject::face_info_type::to(G2IVOBJECT::G2FACEINFO& l) const
{
    l._mask_on = _mask_on;
}

inline g2ivobject::face_info_type* g2ivobject::face_info_type::clone() const
{
    return new face_info_type(*this);
}

inline bool g2ivobject::face_info_type::operator==(const g2ivobject::face_info_type& right) const
{
    return (right._mask_on == _mask_on);
}

inline void g2ivobject::set_id(int32_t id, bool use_tracking /*= true*/)
{
    _id = id;
    if (use_tracking) {
        _tracking_id = id;
    }
}

inline bool g2ivobject::has_event(int32_t event) const
{
    return _events.contains(event);
}

inline void g2ivobject::add_rgb_color(const g2rgb_color& color)
{
    _rgb_colors.push_back(color);
    _colors.push_back(rgb_color_to_enum_color(color));
    _color_probabilities.push_back(1.0F);
}

inline void g2ivobject::add_color(uint16_t color, float probability /*= 1.0F*/)
{
    if (g2ivobject::MAX_COLOR <= color) {
        color = g2ivobject::BLACK;
    }

    _colors.push_back(color);
    _rgb_colors.push_back(enum_color_to_rgb_color(color));
    _color_probabilities.push_back(probability);
}

inline void g2ivobject::clear_color_infos()
{
    _rgb_colors.clear();
    _colors.clear();
    _color_probabilities.clear();
}

inline g2ivobject::color_infos_type g2ivobject::color_infos() const
{
    uint32_t rgbColorSize = static_cast<uint32_t>(_rgb_colors.size());
    uint32_t colorSize = static_cast<uint32_t>(_colors.size());
    uint32_t probabilitySize = static_cast<uint32_t>(_color_probabilities.size());

    color_infos_type infos;
    for (uint32_t i = 0; i < colorSize; ++i) {
        if (i < rgbColorSize) {
            infos.emplace_back(color_info_type(_colors[i], _rgb_colors[i], i < probabilitySize ? _color_probabilities[i] : 1.0F));
        }
        else {
            infos.emplace_back(color_info_type(_colors[i], i < probabilitySize ? _color_probabilities[i] : 1.0F));
        }
    }
    return infos;
}

inline void g2ivobject::set_color_infos(const color_infos_type& infos)
{
    clear_color_infos();
    for (const color_info_type& color_info : infos) {
        _colors.push_back(color_info._color);
        _rgb_colors.push_back(color_info._rgb_color);
        _color_probabilities.push_back(color_info._probability);
    }
}

inline void g2ivobject::copy_color_infos(const g2ivobject& r)
{
    _rgb_colors = r._rgb_colors;
    _colors = r._colors;
    _color_probabilities = r._color_probabilities;
}

inline bool g2ivobject::operator==(const g2ivobject& right) const
{
    return (right._id == _id)
        && (right._tracking_id == _tracking_id)
        && (right._type == _type)
        && (right._direction == _direction)
        && (right._confidence == _confidence)
        && (right._bounding_box == _bounding_box)
        && (right._bounding_box_color == _bounding_box_color)
        && (right._status == _status)
        && (right._rgb_colors == _rgb_colors)
        && (right._events == _events)
        && (right._colors == _colors)
        && (right._color_probabilities == _color_probabilities)
        && (right._face_info == _face_info);
}

inline uint16_t g2ivobject::rgb_color_to_enum_color(const g2rgb_color& color)
{
    G2COLOR::G2RGB_COLOR r;
    color.to(r);
    return g2_ivobject_rgb_color_to_enum_color(&r);
}

inline g2rgb_color g2ivobject::enum_color_to_rgb_color(uint16_t color)
{
    G2COLOR::G2RGB_COLOR r;
    g2_ivobject_enum_color_to_rgb_color(&r, color);
    return g2rgb_color(r);
}

}   // end of client

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_FOUNDATION_SHAPE_HPP


// <EOF>

