// g2shape.h : header file
//

#ifndef _G2_CLIENT_DLL_FOUNDATION_IVOBJECT_H
#define _G2_CLIENT_DLL_FOUNDATION_IVOBJECT_H
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <foundation/g2color.h>
#include <foundation/g2shape.h>
#include <set>

///////////////////////////////////////////////////////////////////////////////

namespace client {

    class g2ivobject {
    public:
        static const int32_t  INVALID_ID    = G2IVOBJECT::INVALID_ID;
        static const uint16_t ANY_VALUE     = G2IVOBJECT::ANY_VALUE;

        static const uint16_t UNKNOWN_TYPE  = G2IVOBJECT::UNKNOWN_TYPE;
        static const uint16_t HUMAN         = G2IVOBJECT::HUMAN;
        static const uint16_t VEHICLE       = G2IVOBJECT::VEHICLE;
        static const uint16_t BICYCLE       = G2IVOBJECT::BICYCLE;
        static const uint16_t TRAIN         = G2IVOBJECT::TRAIN;
        static const uint16_t PET           = G2IVOBJECT::PET;
        static const uint16_t SHIP          = G2IVOBJECT::SHIP;
        static const uint16_t MAX_TYPE      = G2IVOBJECT::MAX_TYPE;
        static const uint16_t SUPPORTED_MAX_TYPE = G2IVOBJECT::SUPPORTED_MAX_TYPE;
        static const uint16_t FACE          = G2IVOBJECT::FACE;
        static const uint16_t ANY_TYPE      = G2IVOBJECT::ANY_TYPE;

        static const uint16_t BLACK         = G2IVOBJECT::BLACK;
        static const uint16_t WHITE         = G2IVOBJECT::WHITE;
        static const uint16_t GRAY          = G2IVOBJECT::GRAY;
        static const uint16_t RED           = G2IVOBJECT::RED;
        static const uint16_t YELLOW        = G2IVOBJECT::YELLOW;
        static const uint16_t GREEN         = G2IVOBJECT::GREEN;
        static const uint16_t BLUE          = G2IVOBJECT::BLUE;
        static const uint16_t MAGENTA       = G2IVOBJECT::MAGENTA;
        static const uint16_t BROWN         = G2IVOBJECT::BROWN;
        static const uint16_t MAX_COLOR     = G2IVOBJECT::MAX_COLOR;
        static const uint16_t SUPPORTED_MAX_COLOR = G2IVOBJECT::SUPPORTED_MAX_COLOR;
        static const uint16_t ANY_COLOR     = G2IVOBJECT::ANY_COLOR;

        static const uint16_t UNKNOWN_STATUS = G2IVOBJECT::UNKNOWN_STATUS;
        static const uint16_t LEFT          = G2IVOBJECT::LEFT;
        static const uint16_t REMOVED       = G2IVOBJECT::REMOVED;
        static const uint16_t MAX_STATUS    = G2IVOBJECT::MAX_STATUS;

        static const uint16_t UNKNOWN_DIRECTION = G2IVOBJECT::UNKNOWN_DIRECTION;
        static const uint16_t NORTH         = G2IVOBJECT::NORTH;
        static const uint16_t NORTH_EAST    = G2IVOBJECT::NORTH_EAST;
        static const uint16_t EAST          = G2IVOBJECT::EAST;
        static const uint16_t SOUTH_EAST    = G2IVOBJECT::SOUTH_EAST;
        static const uint16_t SOUTH         = G2IVOBJECT::SOUTH;
        static const uint16_t SOUTH_WEST    = G2IVOBJECT::SOUTH_WEST;
        static const uint16_t WEST          = G2IVOBJECT::WEST;
        static const uint16_t NORTH_WEST    = G2IVOBJECT::NORTH_WEST;
        static const uint16_t MAX_DIRECTION = G2IVOBJECT::MAX_DIRECTION;
        static const uint16_t SUPPORTED_MAX_DIRECTION = G2IVOBJECT::SUPPORTED_MAX_DIRECTION;
        static const uint16_t ANY_DIRECTION = G2IVOBJECT::ANY_DIRECTION;
    public:
        explicit g2ivobject(const G2IVOBJECT& r);
        g2ivobject();
        g2ivobject(const g2ivobject&) = default;
        g2ivobject(g2ivobject&& right) noexcept;
        g2ivobject& operator=(const g2ivobject&) = default;
        g2ivobject& operator=(g2ivobject&& right) noexcept;

        struct to_buf {
            std::vector<G2COLOR::G2RGB_COLOR> rgb_colors;
            std::vector<int32_t> events;
        };
        void from(const G2IVOBJECT& r);
        void to(G2IVOBJECT& l, to_buf& buf) const;
    public:
        struct color_info_type {
        public:
            color_info_type() : _color(BLACK), _rgb_color(), _probability(1.0F) {}
            color_info_type(uint16_t color, const g2rgb_color& rgb, float probability = 1.0F)
                : _color(color)
                , _rgb_color(rgb)
                , _probability(probability) {}
            color_info_type(uint16_t color, float probability = 1.0F)
                : _color(color)
                , _rgb_color(enum_color_to_rgb_color(color))
                , _probability(probability) {}
            color_info_type(const g2rgb_color& rgb)
                : _color(rgb_color_to_enum_color(rgb))
                , _rgb_color(rgb)
                , _probability(1.0F) {}
        public:
            uint16_t _color;
            g2rgb_color _rgb_color;
            float _probability;
        public:
            bool operator==(const color_info_type& right) const;
            bool operator!=(const color_info_type& right) const { return !operator==(right); }
        };

        using color_infos_type = std::vector<color_info_type>;

        class face_info_type {
        public:
            static constexpr int8_t FACE_INFO_UNDEFINED = G2IVOBJECT::G2FACEINFO::FACE_INFO_UNDEFINED;
            static constexpr int8_t FACE_INFO_FALSE = G2IVOBJECT::G2FACEINFO::FACE_INFO_FALSE;
            static constexpr int8_t FACE_INFO_TRUE  = G2IVOBJECT::G2FACEINFO::FACE_INFO_TRUE;
        public:
            face_info_type() : _mask_on(FACE_INFO_UNDEFINED) {}
            face_info_type(const face_info_type&) = default;
            face_info_type(face_info_type&&) noexcept = default;
            face_info_type& operator=(const face_info_type&) = default;
            face_info_type& operator=(face_info_type&&) noexcept = default;
            void from(const G2IVOBJECT::G2FACEINFO& r);
            void to(G2IVOBJECT::G2FACEINFO& l) const;
        private:
            int8_t _mask_on;
        public:
            void clear() { _mask_on = FACE_INFO_UNDEFINED; }
            void set_mask_on(int8_t mask_on) { _mask_on = mask_on; }
            int8_t mask_on() const { return _mask_on; }
        public:
            face_info_type* clone() const;
            bool operator==(const face_info_type& r) const;
            bool operator!=(const face_info_type& right) const { return !operator==(right); }
        };
    protected:
        int32_t _id;
        int32_t _tracking_id;
        uint16_t _type;
        int16_t _direction;
        float _confidence;
        g2rectangle_f32 _bounding_box;
        g2rgb_color _bounding_box_color;
        std::vector<g2rgb_color> _rgb_colors;
        uint16_t _status;
        std::set<int32_t> _events;
        std::vector<uint16_t> _colors;
        std::vector<float> _color_probabilities;
        face_info_type _face_info;
    public:
        int32_t id() const { return _id; }
        int32_t tracking_id() const { return _tracking_id; }
        uint16_t type() const { return _type; }
        int16_t direction() const { return _direction; }
        float confidence() const { return _confidence; }
        uint16_t status() const { return _status; }
        const face_info_type& face_info() const { return _face_info; }
              face_info_type& face_info() { return _face_info; }

        void set_id(int32_t id, bool use_tracking = true);
        void set_tracking_id(int32_t id) { _tracking_id = id; }
        void set_type(uint16_t type) { _type = type; }
        void set_direction(int16_t direction) { _direction = direction; }
        void set_confidence(float confidence) { _confidence = confidence; }
        void set_status(uint16_t status) { _status = status; }
        void set_face_info(const face_info_type& face_info) { _face_info = face_info; }

        const std::set<int32_t>& events() const { return _events; }
        bool has_event(int32_t event) const;

        void add_event(int32_t event) { _events.insert(event); }
        void clear_events() { _events.clear(); }

        const g2rectangle_f32& bounding_box() const { return _bounding_box; }
              g2rectangle_f32& bounding_box() { return _bounding_box; }
        const g2rgb_color& bounding_box_color() const { return _bounding_box_color; }
              g2rgb_color& bounding_box_color() { return _bounding_box_color; }
        void set_bounding_box(const g2rectangle_f32& bb) { _bounding_box = bb; }
        void set_bounding_box_color(const g2rgb_color& color) { _bounding_box_color = color; }

        const g2rgb_color& rgb_Color(int32_t i) const { return _rgb_colors[i]; }
              g2rgb_color& rgb_color(int32_t i) { return _rgb_colors[i]; }
        const std::vector<g2rgb_color>& rgb_colors() const { return _rgb_colors; }
              std::vector<g2rgb_color>& rgb_colors() { return _rgb_colors; }

        void add_rgb_color(const g2rgb_color& color);
        uint16_t color(int32_t i) const { return _colors[i]; }
        const std::vector<uint16_t>& colors() const { return _colors; }

        void add_color(uint16_t color, float probability = 1.0F);
        void clear_color_infos();

        color_infos_type color_infos() const;
        void set_color_infos(const color_infos_type& colors);
        void copy_color_infos(const g2ivobject& right);

        bool operator==(const g2ivobject& right) const;
        bool operator!=(const g2ivobject& right) const { return !operator==(right); }
    public:
        static uint16_t rgb_color_to_enum_color(const g2rgb_color& color);
        static g2rgb_color enum_color_to_rgb_color(uint16_t color);
    };

}   // end of client

#include <foundation/g2ivobject.hpp>

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_FOUNDATION_IVOBJECT_H


// <EOF>

