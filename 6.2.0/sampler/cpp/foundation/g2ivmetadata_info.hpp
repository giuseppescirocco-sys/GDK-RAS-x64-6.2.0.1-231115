// g2ivmetadata_info.hpp : header implementation file
//

#ifndef _G2_CLIENT_DLL_FOUNDATION_IVMETADATA_INFO_HPP
#define _G2_CLIENT_DLL_FOUNDATION_IVMETADATA_INFO_HPP
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#ifndef _G2_CLIENT_DLL_FOUNDATION_IVMETADATA_INFO_H
#error g2ivmetadata_info.hpp requires g2ivmetadata_info.h to be included first
#endif

///////////////////////////////////////////////////////////////////////////////

namespace client {

inline g2ivmetadata_info::g2ivmetadata_info(g2ivmetadata_info&& right) noexcept
    : _channel(std::move(right._channel))
    , _spot(std::move(right._spot))
    , _objects(std::move(right._objects))
    , _frame_key(std::move(right._frame_key))
{
}

inline g2ivmetadata_info& g2ivmetadata_info::operator=(g2ivmetadata_info&& right) noexcept
{
    _channel = std::move(right._channel);
    _spot = std::move(right._spot);
    _objects = std::move(right._objects);
    _frame_key = std::move(right._frame_key);
    return *this;
}

inline void g2ivmetadata_info::from(const G2IVMETADATA_INFO& r)
{
    _channel = r._channel;
    _spot = r._spot;

    if (!!r._objects_ptr && r._objects_len) {
        _objects.resize(r._objects_len);
        for (uint32_t i = 0; i < r._objects_len; ++i) {
            _objects[i].from(r._objects_ptr[i]);
        }
    }
    else {
        _objects.clear();
    }

    _frame_key = r._frame_key;
}

inline void g2ivmetadata_info::to(G2IVMETADATA_INFO& l, to_buf& buf) const
{
    l._channel = _channel;
    l._spot = _spot;

    if (_objects.empty()) {
        l._objects_ptr = nullptr;
        l._objects_len = 0;
    }
    else {
        buf.objects.resize(_objects.size());
        buf.objects_buf.resize(_objects.size());

        int32_t i = 0;
        for (const auto& object : _objects) {
            object.to(buf.objects[i], buf.objects_buf[i]);
            i += 1;
        }

        l._objects_ptr = &buf.objects[0];
        l._objects_len = (uint32_t)buf.objects.size();
    }

    l._frame_key = _frame_key;
}

inline std::map<uint16_t, uint32_t> g2ivmetadata_info::object_counts() const
{
    std::map<uint16_t, uint32_t> res;
    for (const auto& object : _objects) {
        ++res[object.type()];
    }
    return res;
}

inline bool g2ivmetadata_info::operator==(const g2ivmetadata_info& right) const
{
    return (right._channel == _channel)
        && (right._frame_key == _frame_key)
        && (right._spot == _spot)
        && (right._objects == _objects);
}

inline void g2ivmetadata_info::clear()
{
    _channel = -1;
    _spot.make_invalid();
    clear_objects();
    _frame_key = FRAME_KEY_UNDEFINED;
}

}   // end of client

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_FOUNDATION_IVMETADATA_INFO_HPP


// <EOF>

