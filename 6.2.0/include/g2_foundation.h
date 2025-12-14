// g2_foundation.h : header file
//

#ifndef _G2_CLIENT_DLL_FOUNDATION_H
#define _G2_CLIENT_DLL_FOUNDATION_H
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include "g2_define.h"

#ifdef __cplusplus
extern "C" {
#endif

///////////////////////////////////////////////////////////////////////////////

G2_DLLFUNC void G2API g2_time_make_invalid(G2TIME* time);
G2_DLLFUNC void G2API g2_time_get_current(G2TIME* time);
G2_DLLFUNC bool G2API g2_time_is_valid(const G2TIME* time);
G2_DLLFUNC bool G2API g2_time_is_same_date(const G2TIME* left, const G2TIME* right);
G2_DLLFUNC bool G2API g2_time_is_same_hour(const G2TIME* left, const G2TIME* right);
G2_DLLFUNC bool G2API g2_time_is_same_minute(const G2TIME* left, const G2TIME* right);
G2_DLLFUNC bool G2API g2_time_is_same_second(const G2TIME* left, const G2TIME* right);
G2_DLLFUNC bool G2API g2_time_is_less(const G2TIME* left, const G2TIME* right);
G2_DLLFUNC bool G2API g2_time_is_leap_year(int32_t year);
G2_DLLFUNC int32_t G2API g2_time_days_in_month(int32_t year, int32_t month);
G2_DLLFUNC int32_t G2API g2_time_compare(const G2TIME* left, const G2TIME* right);
G2_DLLFUNC time_t64 G2API g2_time_to_utc(const G2TIME* time);
G2_DLLFUNC time_t64 G2API g2_time_to_time_t(const G2TIME* time);
G2_DLLFUNC uint64_t G2API g2_time_to_ordered_uint64(const G2TIME* time);
G2_DLLFUNC int32_t G2API g2_time_get_year(const G2TIME* time);
G2_DLLFUNC int32_t G2API g2_time_get_month(const G2TIME* time);
G2_DLLFUNC int32_t G2API g2_time_get_day(const G2TIME* time);
G2_DLLFUNC int32_t G2API g2_time_get_hour(const G2TIME* time);
G2_DLLFUNC int32_t G2API g2_time_get_minute(const G2TIME* time);
G2_DLLFUNC int32_t G2API g2_time_get_second(const G2TIME* time);
G2_DLLFUNC int32_t G2API g2_time_get_millisecond(const G2TIME* time);
G2_DLLFUNC int32_t G2API g2_time_get_day_of_week(const G2TIME* time);
G2_DLLFUNC bool G2API g2_time_to_elements(const G2TIME* time, int32_t* year, int32_t* month, int32_t* day, int32_t* hour, int32_t* minute, int32_t* second, int32_t* millisecond);
G2_DLLFUNC bool G2API g2_time_from_utc(G2TIME* time, int64_t utc);
G2_DLLFUNC bool G2API g2_time_from_utc_time_t64(G2TIME* time, time_t64 utc, int32_t millisecond);
G2_DLLFUNC bool G2API g2_time_from_uint64(G2TIME* time, uint64_t val);
G2_DLLFUNC bool G2API g2_time_from_ordered_uint64(G2TIME* time, uint64_t val);
G2_DLLFUNC bool G2API g2_time_from_time_t(G2TIME* time, int64_t val);
G2_DLLFUNC bool G2API g2_time_from_time_t64(G2TIME* time, time_t64 val, int32_t millisecond);
G2_DLLFUNC bool G2API g2_time_from_elements(G2TIME* time, int32_t year, int32_t month, int32_t day, int32_t hour, int32_t minute, int32_t second, int32_t millisecond);
G2_DLLFUNC void G2API g2_time_set_millisecond(G2TIME* time, int32_t millisecond);
G2_DLLFUNC int32_t G2API g2_time_span_total_hours(const G2TIME_SPAN* ts);
G2_DLLFUNC int64_t G2API g2_time_span_total_minutes(const G2TIME_SPAN* ts);
G2_DLLFUNC int64_t G2API g2_time_span_total_seconds(const G2TIME_SPAN* ts);
G2_DLLFUNC void G2API g2_time_span_set_total_seconds(G2TIME_SPAN* ts, int64_t seconds);
G2_DLLFUNC G2TIME_SPAN G2API g2_time_subtract_time(const G2TIME* left, const G2TIME* right);
G2_DLLFUNC G2TIME G2API g2_time_plus_span(const G2TIME* left, const G2TIME_SPAN* ts);
G2_DLLFUNC G2TIME G2API g2_time_subtract_span(const G2TIME* left, const G2TIME_SPAN* ts);
G2_DLLFUNC int32_t G2API g2_time_span_compare(const G2TIME_SPAN* left, const G2TIME_SPAN* right);
G2_DLLFUNC void G2API g2_spot_make_invalid(G2SPOT* spot);
G2_DLLFUNC bool G2API g2_spot_is_valid(const G2SPOT* spot);
G2_DLLFUNC int32_t  G2API g2_spot_compare(const G2SPOT* left, const G2SPOT* right);
G2_DLLFUNC uint32_t G2API g2_tick_current();
G2_DLLFUNC uint32_t G2API g2_tick_difference(uint32_t t1, uint32_t t2);
G2_DLLFUNC void G2API g2_scope_make_invalid(G2SCOPE* scope);
G2_DLLFUNC void G2API g2_scope_clear(G2SCOPE* scope);
G2_DLLFUNC bool G2API g2_scope_is_overlap(const G2SCOPE* left, const G2SCOPE* right);
G2_DLLFUNC bool G2API g2_scope_contains_spot(const G2SCOPE* scope, const G2SPOT* spot);
G2_DLLFUNC bool G2API g2_scope_contains_day(const G2SCOPE* scope, const G2TIME* time);
G2_DLLFUNC bool G2API g2_scope_contains_hour(const G2SCOPE* scope, const G2TIME* time);
G2_DLLFUNC bool G2API g2_scope_contains_min(const G2SCOPE* scope, const G2TIME* time);
G2_DLLFUNC G2SCOPE G2API g2_scope_get_overlapped_scope(const G2SCOPE* left, const G2SCOPE* right);
G2_DLLFUNC G2SCOPE G2API g2_scope_get_merged_scope(const G2SCOPE* left, const G2SCOPE* right);
G2_DLLFUNC void G2API g2_channelset_from_array(G2CHANNEL_SET* channelset, int32_t channels[], uint32_t size);
G2_DLLFUNC void G2API g2_get_string_disconnect_reason(int32_t reason, G2STRING_128* string);
G2_DLLFUNC void G2API g2_get_string_disconnect_reason_service(int32_t reason, int32_t reason_user, G2STRING_128* string);
G2_DLLFUNC void G2API g2_get_string_dvrns_error(int32_t error, G2STRING_128* string);
G2_DLLFUNC void G2API g2_get_string_service_log(const G2GUID* service, const G2SYSTEM_LOG* log, G2STRING_128* string);
G2_DLLFUNC void G2API g2_get_string_event_type(int32_t level1, int32_t level2, G2STRING_64* string);
G2_DLLFUNC void G2API g2_get_string_event_type_network(int32_t type, G2STRING_64* string);
G2_DLLFUNC void G2API g2_get_string_event_type_g2(int32_t type, G2STRING_64* string);
G2_DLLFUNC bool G2API g2_get_event_info_type_from_network_event(int32_t evt, int32_t* level1, int32_t* level2);
G2_DLLFUNC bool G2API g2_get_event_info_type_from_g2event(int32_t evt, int32_t* level1, int32_t* level2);
G2_DLLFUNC bool G2API g2_event_info_is_camera(int32_t level2);
G2_DLLFUNC bool G2API g2_event_info_is_alarm(int32_t level2);
G2_DLLFUNC bool G2API g2_event_info_is_alarm_network(int32_t level2);
G2_DLLFUNC bool G2API g2_event_info_is_audio(int32_t level2);
G2_DLLFUNC bool G2API g2_event_info_is_text_in(int32_t level2);
G2_DLLFUNC bool G2API g2_event_info_is_anpr(int32_t level2);
G2_DLLFUNC bool G2API g2_event_info_is_dvr_system(int32_t level2);
G2_DLLFUNC bool G2API g2_event_info_is_ignored(int32_t level2);
G2_DLLFUNC bool G2API g2_event_info_is_off(int32_t level2);
G2_DLLFUNC bool G2API g2_event_is_disk(int32_t type);
G2_DLLFUNC bool G2API g2_event_is_gps(int32_t type);
G2_DLLFUNC bool G2API g2_event_is_text_in(int32_t type);
G2_DLLFUNC bool G2API g2_event_is_anpr(int32_t type);
G2_DLLFUNC bool G2API g2_event_is_secom(int32_t type);
G2_DLLFUNC bool G2API g2_event_is_network_alarm(int32_t type);
G2_DLLFUNC bool G2API g2_event_is_user_defined(int32_t type);
G2_DLLFUNC void G2API g2_string_encrypt_by_sha256(const wchar_t* text, G2STRING_256* out);
G2_DLLFUNC bool G2API g2_disk_get_free_space(const wchar_t* dir, uint64_t* free_bytes_available, uint64_t* total_number_of_bytes, uint64_t* total_number_of_free_bytes);
G2_DLLFUNC bool G2API g2_rest_string_code_to_number_code(const wchar_t* str, uint16_t* code);
G2_DLLFUNC bool G2API g2_quick_find_signature_save(const wchar_t* filepath, const G2QUICK_FIND_SIGNATURE* sig);
G2_DLLFUNC uint16_t G2API g2_ivobject_rgb_color_to_enum_color(const G2COLOR::G2RGB_COLOR* color);
G2_DLLFUNC void G2API g2_ivobject_enum_color_to_rgb_color(G2COLOR::G2RGB_COLOR* left, uint16_t color);

///////////////////////////////////////////////////////////////////////////////

#ifdef __cplusplus
}
#endif

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_FOUNDATION_H


// <EOF>

