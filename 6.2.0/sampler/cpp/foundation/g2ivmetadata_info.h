// g2ivmetadata_info.h : header file
//

#ifndef _G2_CLIENT_DLL_FOUNDATION_IVMETADATA_INFO_H
#define _G2_CLIENT_DLL_FOUNDATION_IVMETADATA_INFO_H
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <foundation/g2ivobject.h>
#include <foundation/g2spot.h>
#include <map>

///////////////////////////////////////////////////////////////////////////////

namespace client {

    class g2ivmetadata_info {
    public:
        static constexpr uint32_t FRAME_KEY_UNDEFINED = G2IVMETADATA_INFO::FRAME_KEY_UNDEFINED;
    public:
        g2ivmetadata_info()
            : _channel(-1)
            , _spot()
            , _objects()
            , _frame_key(FRAME_KEY_UNDEFINED) {}
        explicit g2ivmetadata_info(const G2IVMETADATA_INFO& r) { from(r); }
        virtual ~g2ivmetadata_info() {}
        g2ivmetadata_info(const g2ivmetadata_info&) = default;
        g2ivmetadata_info(g2ivmetadata_info&& right) noexcept;
        g2ivmetadata_info& operator=(const g2ivmetadata_info&) = default;
        g2ivmetadata_info& operator=(g2ivmetadata_info&& right) noexcept;

        struct to_buf {
            std::vector<G2IVOBJECT> objects;
            std::vector<g2ivobject::to_buf> objects_buf;
        };
        void from(const G2IVMETADATA_INFO& r);
        void to(G2IVMETADATA_INFO& l, to_buf& buf) const;
    protected:
        int32_t _channel;
        g2spot _spot;
        std::vector<g2ivobject> _objects;
        uint32_t _frame_key;
    public:
        int32_t channel() const { return _channel; }
        const g2spot& spot() const { return _spot; }
        const g2ivobject& object(int32_t i) const { return _objects[i]; }
              g2ivobject& object(int32_t i) { return _objects[i]; }
        const std::vector<g2ivobject>& objects() const { return _objects; }
              std::vector<g2ivobject>& objects() { return _objects; }
        std::map<uint16_t, uint32_t> object_counts() const;
        uint32_t frame_key() const { return _frame_key; }

        bool operator==(const g2ivmetadata_info& right) const;
        bool operator!=(const g2ivmetadata_info& right) const { return !operator==(right); }
    public:
        void set_channel(int32_t channel) { _channel = channel; }
        void set_spot(const g2spot& spot) { _spot = spot; }
        void set_frame_key(uint32_t key) { _frame_key = key; }

        void add_object(const g2ivobject& object) { _objects.push_back(object); }
        void add_objects(const std::vector<g2ivobject>& objects) { _objects.insert(_objects.end(), objects.begin(), objects.end()); }
        void clear_objects() { _objects.clear(); }
        void clear();
    };

}   // end of client

#include <foundation/g2ivmetadata_info.hpp>

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_FOUNDATION_IVMETADATA_INFO_H


// <EOF>

