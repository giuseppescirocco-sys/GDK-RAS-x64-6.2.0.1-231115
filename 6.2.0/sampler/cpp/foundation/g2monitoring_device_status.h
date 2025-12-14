// g2monitoring_device_status.h : header file
//

#ifndef _G2_CLIENT_DLL_FOUNDATION_MONITORING_DEVICE_STATUS_H
#define _G2_CLIENT_DLL_FOUNDATION_MONITORING_DEVICE_STATUS_H
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <include/g2_define_monitor.h>
#include <vector>
#include <string>

///////////////////////////////////////////////////////////////////////////////

namespace client {

    class g2monitoring_device_status {
    public:
        explicit g2monitoring_device_status(const G2MONITORING_DEVICE_STATUS& r);
        g2monitoring_device_status(const g2monitoring_device_status&) = default;
        g2monitoring_device_status(g2monitoring_device_status&&) noexcept = default;
        g2monitoring_device_status();
    public:
        g2monitoring_device_status& operator=(const g2monitoring_device_status&) = default;
        g2monitoring_device_status& operator=(g2monitoring_device_status&&) noexcept = default;
    public:
        enum CONST_DATA {
            NOT_SUPPORT = 100,
            NOT_VALUE = 101
        };
        enum CONNECTION {
            SESSION_STARTING = 0,
            SESSION_DISCONNECTED = 1,
            SESSION_CONNECTING,
            SESSION_CONNECTED,
            SESSION_DISCONNECTING
        };
        enum ONOFF {
            OFF = 0,
            ON
        };
        enum CHECK_SYSTEM {
            ABNORMAL = 0,
            NORMAL = 1,
            NOT_USE_SYSTEM = 2
        };
        enum CHECK_EVENT {
            NO_EVENT = 0,
            EVENT = 1,
            NOT_USE_EVENT = 2
        };
        enum RECORD_MODE {
            RECORD_MODE_ALL = 0xFFFFFFFF,
            RECORD_MODE_NONE = 0x00000000,
            RECORD_MODE_RECORDING = 0x00000001,
            RECORD_MODE_PLAYBACK = 0x00000002,
            RECORD_MODE_ARCHIVE = 0x00000004,
            RECORD_MODE_CLIPCOPY = 0x00000008,
            RECORD_MODE_PANIC_RECORDING = 0x00000010,
        };
    public:
        class record_status {
        public:
            explicit record_status(const G2MONITORING_DEVICE_STATUS::RECORD_TYPE& r);
            record_status(const record_status&) = default;
            record_status(record_status&&) noexcept = default;
            record_status();
        public:
            record_status& operator=(const record_status&) = default;
            record_status& operator=(record_status&&) noexcept = default;
        public:
            struct FN_ON_TYPE {
                void reset()
                {
                    _record = NOT_SUPPORT;
                    _panic = NOT_SUPPORT;
                    _archive = NOT_SUPPORT;
                    _clip = NOT_SUPPORT;
                    _play = NOT_SUPPORT;
                }
                uint8_t _record;
                uint8_t _panic;
                uint8_t _archive;
                uint8_t _clip;
                uint8_t _play;
            };
            uint32_t _mode;
            G2TIME  _begin;
            G2TIME  _end;
            FN_ON_TYPE _on;
        };
        class disk_status {
        public:
            enum {  // disk-type for disk-related-event
                DISK_TYPE_UNKNOWN = 0,
                DISK_TYPE_IDE_HDD,
                DISK_TYPE_SCSI_HDD,
                DISK_TYPE_USB_HDD,
                DISK_TYPE_IDE_CDRW,
                DISK_TYPE_IDE_DVDRW,
                DISK_TYPE_SW_RAID_DISK,
                DISK_TYPE_FLASH_MEMORY,
                DISK_TYPE_ESATA_HDD,
                DISK_TYPE_ISCSI_HDD,
                DISK_TYPE_CAMERA_SD_CARD,
                DISK_TYPE_SMB_HDD,
            };
            enum Status {
                STATUS_DISABLED = -2,
                STATUS_UNSUPPORTED = -1,
                STATUS_BAD = 0,
                STATUS_GOOD
            };
            enum HddUsage {
                HDD_USAGE_NONE = 0,
                HDD_USAGE_NOT_FORMATTED,
                HDD_USAGE_NOT_USING,
                HDD_USAGE_RECORD,
                HDD_USAGE_ARCHIVE,
                HDD_USAGE_CLIP_COPY,
                HDD_USAGE_EXTERNAL,
                HDD_USAGE_OTHER
            };
            enum RaidLevel {
                RAID_LEVEL_NONE = 0,
                RAID_LEVEL_0,
                RAID_LEVEL_1,
                RAID_LEVEL_2,
                RAID_LEVEL_3,
                RAID_LEVEL_4,
                RAID_LEVEL_5,
                RAID_LEVEL_6,
                RAID_LEVEL_0_1,
                RAID_LEVEL_1_0
            };
            enum RaidStatus {
                RAID_STATUS_NORMAL = 0,
                RAID_STATUS_BROKEN,
                RAID_STATUS_DEGRADE,
                RAID_STATUS_BROKEN_DEGRADE,
                RAID_STATUS_PAIR_DEGRADE,
                RAID_STATUS_BROKEN_DOUBLE,
                RAID_STATUS_INIT_FAIL,
                RAID_STATUS_ABNORMAL,
                RAID_STATUS_REBUILDING,
                RAID_STATUS_WAIT_REBUILDING,
                RAID_STATUS_DEST_DEGRADE
            };

            class smart_info {
            public:
                explicit smart_info(const G2MONITORING_DEVICE_STORAGE_STATUS::SMART_TYPE& r);
                smart_info(const smart_info&) = default;
                smart_info(smart_info&&) noexcept = default;
                smart_info();
            public:
                smart_info& operator=(const smart_info&) = default;
                smart_info& operator=(smart_info&&) noexcept = default;
            public:
                int8_t status() const { return _status; }
                void setStatus(int8_t status) { _status = status; }
            private:
                int8_t _status;
            };

            class temperature_info {
            public:
                explicit temperature_info(const G2MONITORING_DEVICE_STORAGE_STATUS::TEMPERATURE_TYPE& r);
                temperature_info(const temperature_info&) = default;
                temperature_info(temperature_info&&) noexcept = default;
                temperature_info();
            public:
                temperature_info& operator=(const temperature_info&) = default;
                temperature_info& operator=(temperature_info&&) noexcept = default;
            public:
                enum TemperatureUnit {
                    UNIT_CELSIUS = 0,
                    UNIT_FAHRENHEIT
                };
            public:
                int8_t status()   const { return _status; }
                int8_t unit()     const { return _unit; }
                float value() const { return _value; }

                void setStatus(int8_t status) { _status = status; }
                void setUnit(int8_t unit) { _unit = unit; }
                void setValue(float value) { _value = value; }
            private:
                int8_t _status;
                int8_t _unit;
                float _value;
            };
        public:
            explicit disk_status(const G2MONITORING_DEVICE_STORAGE_STATUS& r);
            disk_status(const disk_status&) = default;
            disk_status(disk_status&&) noexcept = default;
            disk_status();
        public:
            disk_status& operator=(const disk_status&) = default;
            disk_status& operator=(disk_status&&) noexcept = default;
        public:
            short id()                         const { return _id; }
            int8_t type()                      const { return _type; }
            int8_t status()                    const { return _status; }
            int8_t usage()                     const { return _usage; }
            int8_t raidLevel()                 const { return _raidLevel; }
            int8_t raidStatus()                const { return _raidStatus; }

            const std::wstring& desc()         const { return _desc; }
            const smart_info& smart()          const { return _smart; }
            const temperature_info& temperature() const { return _temperature; }

            void setId(int8_t id) { _id = id; }
            void setType(int8_t type) { _type = type; }
            void setStatus(int8_t status) { _status = status; }
            void setUsage(int8_t usage) { _usage = usage; }
            void setRaidLevel(int8_t level) { _raidLevel = level; }
            void setRaidStatus(int8_t status) { _raidStatus = status; }
            void setDesc(const std::wstring& desc) { _desc = desc; }
            void setSmart(const smart_info& smart) { _smart = smart; }
            void setTemperature(const temperature_info& temp) { _temperature = temp; }
        private:
            short _id;
            int8_t _type;
            int8_t _status;
            int8_t _usage;
            int8_t _raidLevel;
            int8_t _raidStatus;
            std::wstring _desc;
            smart_info _smart;
            temperature_info _temperature;
        };

        class health {
        public:
            explicit health(const G2MONITORING_DEVICE_STATUS::HEALTH_TYPE& r);
            health(const health&) = default;
            health(health&&) noexcept = default;
            health();
        public:
            health& operator=(const health&) = default;
            health& operator=(health&&) noexcept = default;
        public:
            __int64 _record;
            std::vector<uint8_t> _cameras;
            std::vector<uint8_t> _cameras_record;
            std::vector<uint8_t> _sensors;
            std::vector<uint8_t> _textins;
            std::vector<uint8_t> _fans;
            std::vector<disk_status> _storage;
        };

        G2GUID        _site;
        G2GUID        _admin;   // for federation
        std::wstring  _version;
        int32_t       _connection;
        uint32_t      _reason_disconnect;
        int32_t       _authority;
        bool          _support_remote_panic_recording;
        bool          _valid;
        G2MAC_ADDRESS _mac;
        record_status _record;
        health       _health;
        std::vector<uint8_t> _motion;
        std::vector<uint8_t> _alarm_in;
        std::vector<uint8_t> _alarm_out;
        std::vector<uint8_t> _alarm_in_network;
        std::vector<uint8_t> _text_in;
        std::vector<uint8_t> _object;
        std::vector<uint8_t> _video_blind;
        std::vector<uint8_t> _video_analysis;
        std::vector<uint8_t> _audio_detect;
        std::vector<uint8_t> _trip_zone;
        std::vector<uint8_t> _tamper;
        std::vector<uint8_t> _face_detect;
        std::vector<uint8_t> _instant_record;
    public:
        struct param_listener : public G2MONITORING_DEVICE_STATUS::PARAM_LISTENER {
            param_listener() : _ref(NULL) { fn = impl; opaque = this; }
            explicit param_listener(g2monitoring_device_status* ref) : _ref(ref) { fn = impl; opaque = this; }
            static void G2CALLBACK impl(const G2MONITORING_DEVICE_STATUS* r, void* opaque);
            g2monitoring_device_status* _ref;
        };
    };

}   // end of client

#include <foundation/g2monitoring_device_status.hpp>

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_FOUNDATION_MONITORING_DEVICE_STATUS_H


// <EOF>
