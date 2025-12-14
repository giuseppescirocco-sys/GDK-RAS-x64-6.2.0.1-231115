// g2monitoring_device_status.hpp : header implementation file
//

#ifndef _G2_CLIENT_DLL_FOUNDATION_MONITORING_DEVICE_STATUS_HPP
#define _G2_CLIENT_DLL_FOUNDATION_MONITORING_DEVICE_STATUS_HPP
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#ifndef _G2_CLIENT_DLL_FOUNDATION_MONITORING_DEVICE_STATUS_H
#error g2monitoring_device_status.hpp requires g2monitoring_device_status.h to be included first
#endif

///////////////////////////////////////////////////////////////////////////////

namespace client {

inline g2monitoring_device_status::g2monitoring_device_status(const G2MONITORING_DEVICE_STATUS& r)
    : _site(r._site)
    , _admin(r._admin)
    , _version(r._version._string)
    , _connection(r._connection)
    , _reason_disconnect(r._reason_disconnect)
    , _authority(r._authority)
    , _support_remote_panic_recording(r._support_remote_panic_recording)
    , _valid(r._valid)
    , _mac(r._mac)
    , _record(r._record)
    , _health(r._health)
{
    std::vector<uint8_t>(&r._motion[0], &r._motion[0] + sizeof(r._motion)).swap(_motion);
    std::vector<uint8_t>(&r._alarm_in[0], &r._alarm_in[0] + sizeof(r._alarm_in)).swap(_alarm_in);
    std::vector<uint8_t>(&r._alarm_out[0], &r._alarm_out[0] + sizeof(r._alarm_out)).swap(_alarm_out);
    std::vector<uint8_t>(&r._alarm_in_network[0], &r._alarm_in_network[0] + sizeof(r._alarm_in_network)).swap(_alarm_in_network);
    std::vector<uint8_t>(&r._text_in[0], &r._text_in[0] + sizeof(r._text_in)).swap(_text_in);
    std::vector<uint8_t>(&r._object[0], &r._object[0] + sizeof(r._object)).swap(_object);
    std::vector<uint8_t>(&r._video_blind[0], &r._video_blind[0] + sizeof(r._video_blind)).swap(_video_blind);
    std::vector<uint8_t>(&r._video_analysis[0], &r._video_analysis[0] + sizeof(r._video_analysis)).swap(_video_analysis);
    std::vector<uint8_t>(&r._audio_detect[0], &r._audio_detect[0] + sizeof(r._audio_detect)).swap(_audio_detect);
    std::vector<uint8_t>(&r._trip_zone[0], &r._trip_zone[0] + sizeof(r._trip_zone)).swap(_trip_zone);
    std::vector<uint8_t>(&r._tamper[0], &r._tamper[0] + sizeof(r._tamper)).swap(_tamper);
    std::vector<uint8_t>(&r._face_detect[0], &r._face_detect[0] + sizeof(r._face_detect)).swap(_face_detect);
    std::vector<uint8_t>(&r._instant_record[0], &r._instant_record[0] + sizeof(r._instant_record)).swap(_instant_record);
}

inline g2monitoring_device_status::g2monitoring_device_status()
    : _site()
    , _admin()
    , _version()
    , _connection(SESSION_STARTING)
    , _reason_disconnect()
    , _authority(INT_MAX)
    , _support_remote_panic_recording(true)
    , _valid(false)
    , _mac()
    , _record()
    , _health()
{
}

inline g2monitoring_device_status::record_status::record_status(const G2MONITORING_DEVICE_STATUS::RECORD_TYPE& r)
    : _mode(r._mode)
    , _begin(r._begin)
    , _end(r._end)
{
    memcpy(&_on, &r._on, sizeof(_on));
}

inline g2monitoring_device_status::record_status::record_status()
    : _mode(RECORD_MODE_NONE)
    , _begin()
    , _end()
{
    _on.reset();
}

inline g2monitoring_device_status::disk_status::smart_info::smart_info(const G2MONITORING_DEVICE_STORAGE_STATUS::SMART_TYPE& r)
    : _status(r._status)
{
}

inline g2monitoring_device_status::disk_status::smart_info::smart_info()
    : _status(STATUS_UNSUPPORTED)
{
}

inline g2monitoring_device_status::disk_status::temperature_info::temperature_info(const G2MONITORING_DEVICE_STORAGE_STATUS::TEMPERATURE_TYPE& r)
    : _status(r._status)
    , _unit(r._unit)
    , _value(r._temperature)
{
}

inline g2monitoring_device_status::disk_status::temperature_info::temperature_info()
    : _status(STATUS_DISABLED)
    , _unit(UNIT_CELSIUS)
    , _value(0.0F)
{
}

inline g2monitoring_device_status::disk_status::disk_status(const G2MONITORING_DEVICE_STORAGE_STATUS& r)
    : _id(r._id)
    , _type(r._type)
    , _status(r._status)
    , _usage(r._usage)
    , _raidLevel(r._raid_level)
    , _raidStatus(r._raid_status)
    , _desc(r._description._string)
    , _smart(r._smart)
    , _temperature(r._temperature)
{
}

inline g2monitoring_device_status::disk_status::disk_status()
    : _id(-1)
    , _type(DISK_TYPE_UNKNOWN)
    , _status(STATUS_UNSUPPORTED)
    , _usage(HDD_USAGE_NONE)
    , _raidLevel(RAID_LEVEL_NONE)
    , _raidStatus(RAID_STATUS_NORMAL)
{
}

inline g2monitoring_device_status::health::health(const G2MONITORING_DEVICE_STATUS::HEALTH_TYPE& r)
    : _record(r._record)
{
    std::vector<uint8_t>(&r._cameras[0], &r._cameras[0] + sizeof(r._cameras)).swap(_cameras);
    std::vector<uint8_t>(&r._cameras_record[0], &r._cameras_record[0] + sizeof(r._cameras_record)).swap(_cameras_record);
    std::vector<uint8_t>(&r._sensors[0], &r._sensors[0] + sizeof(r._sensors)).swap(_sensors);
    std::vector<uint8_t>(&r._textins[0], &r._textins[0] + sizeof(r._textins)).swap(_textins);
    std::vector<uint8_t>(&r._fans[0], &r._fans[0] + sizeof(r._fans)).swap(_fans);
    G2MONITORING_DEVICE_STORAGE_STATUS* bunch = (G2MONITORING_DEVICE_STORAGE_STATUS*)r._storage._ptr;
    std::vector<disk_status>(bunch, bunch + r._storage._len).swap(_storage);
}

inline g2monitoring_device_status::health::health()
    : _record(NOT_SUPPORT)
{
}

inline void g2monitoring_device_status::param_listener::impl(const G2MONITORING_DEVICE_STATUS* r, void* opaque)
{
    if (r) {
        if (param_listener* me = reinterpret_cast<param_listener*>(opaque)) {
            me->_ref->operator=(g2monitoring_device_status(*r));
        }
    }
}

}   // end of client

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_FOUNDATION_MONITORING_DEVICE_STATUS_HPP


// <EOF>

