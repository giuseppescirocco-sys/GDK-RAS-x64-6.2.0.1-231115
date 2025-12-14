// g2client_play.h : header file
//

#ifndef _G2_CLIENT_DLL_SAMPLER_PLAY_H
#define _G2_CLIENT_DLL_SAMPLER_PLAY_H
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <include/g2_play.h>
#include <vector>
#include <set>
#include <map>

///////////////////////////////////////////////////////////////////////////////

namespace client {
    class g2play_listener;

    class g2play {
    public:
        g2play();
        virtual ~g2play();
    private:
        G2HPLAY _handle;
        g2play_listener* _listener;
    public:
        void startup(int32_t connections);
        void cleanup();
        void set_listener(g2play_listener* listener);

        G2HPLAY safe_handle() const { return this != NULL ? _handle : G2HNULL; }
    public:
        int32_t connect(const G2GUID& service, const G2CONNECT_OPTIONS* options = NULL, G2CONNECT_RES* res = NULL, G2PLAY_USAGE::TYPE usage = G2PLAY_USAGE::PLAYBACK);
        void disconnect(int32_t channel);
        bool is_connecting(int32_t channel) const;
        bool is_connected(int32_t channel) const;
        bool is_disconnecting(int32_t channel) const;
        bool is_disconnected(int32_t channel) const;
        bool is_disconnectable(int32_t channel) const;
    public:
        bool set_camera_list(int32_t channel, const std::set<int32_t>& channels, const G2ROLLBACK_INFO& rbi, bool prepare_rollback, bool* preparing);
        bool set_camera_list_interest(int32_t channel, const std::set<int32_t>& channels);
        void set_play_control_command(int32_t channel, int32_t command);
        void set_probe_session_profile(bool active);
    public:
        bool request_alive_check(int32_t channel, int32_t check);
        bool request_hard_disk_info(int32_t channel);
        bool request_record_channels(int32_t channel);
        bool request_record_channels_each(int32_t channel, const std::vector<G2GUID>& cameras);
        bool request_record_time_info(int32_t channel, int32_t resolution, int32_t direction, const G2SCOPE& scope, int32_t count, int32_t command);
        bool request_record_time_info_load_stop(int32_t channel);
        bool request_reload_current(int32_t channel);
        bool request_play(int32_t channel, const G2PLAYBACK_COMMAND& command);
        bool request_pause(int32_t channel, bool rollback, const G2ROLLBACK_INFO& rbi);
        bool request_move_to_first(int32_t channel);
        bool request_move_to_last(int32_t channel);
        bool request_move_to_spot(int32_t channel, const G2SPOT& spot, int32_t precision, bool forward);
        bool request_prev_step(int32_t channel);
        bool request_next_step(int32_t channel);
        bool request_notify_end_of_play(int32_t channel);
        bool request_scope_list(int32_t channel, const G2TIME& from, const G2TIME& to, const std::set<int32_t>& channels, int32_t type);
        bool request_spot_list(int32_t channel, const G2TIME& time, const std::set<int32_t>& channels);
        bool request_event_log_search(int32_t channel, const G2SERVICE_SEARCH_OPTION_EVENT_LOG& option);
        bool request_event_log_search_stop(int32_t channel);
        bool request_text_in_log_search(int32_t channel, const G2SERVICE_SEARCH_OPTION_TEXT_IN_LOG& option);
        bool request_text_in_log_search_next(int32_t channel);
        bool request_text_in_log_search_stop(int32_t channel);
        bool request_device_log_search(int32_t channel, const G2SERVICE_SEARCH_OPTION_SYSTEM_LOG& option);
        bool request_device_log_search_stop(int32_t channel);
        bool request_system_log_search(int32_t channel, const G2SERVICE_SEARCH_OPTION_SYSTEM_LOG& option);
        bool request_system_log_search_stop(int32_t channel);
    public:
        bool get_camera_list(int32_t channel, std::set<int32_t>& channels) const;
        bool get_camera_list_interest(int32_t channel, std::set<int32_t>& channels) const;
        int32_t get_play_speed(int32_t channel) const;
        int32_t get_play_control_command(int32_t channel) const;
        int32_t get_current_command(int32_t channel) const;
        bool is_stopped(int32_t channel) const;
    protected:
        static G2RESULT G2CALLBACK on_connected(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_disconnected(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_query_options_search_base(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_query_options_player(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_hard_disk_info(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_record_channels(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_record_time_info_load(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_record_time_info_load_end(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_frame_data(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_text_in(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_ivmetadata(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_notify_command_begin(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_notify_command_end(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_notify_play_speed_changed(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_notify_frame_not_found(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_notify_out_of_scope(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_notify_player_error(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_scope_list(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_spot_list(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_no_recorded_data(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_record_failover_scope(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_event_log_load(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_event_log_load_end(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_event_log_load_fail(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_event_log_load_stop(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_text_in_log_load(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_text_in_log_load_end(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_text_in_log_load_fail(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_text_in_log_load_stop(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_device_log_load(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_device_log_load_end(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_device_log_load_fail(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_device_log_load_stop(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_service_log_load(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_service_log_load_end(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_service_log_load_fail(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_service_log_load_stop(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_require_prepare_rollback(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_get_frame_buf_status(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_probe_session_profile(G2HPLAY handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
    };

}   // end of client

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_SAMPLER_PLAY_H


// <EOF>

