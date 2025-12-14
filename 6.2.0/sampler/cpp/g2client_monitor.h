// g2client_monitor.h : header file
//

#ifndef _G2_CLIENT_DLL_SAMPLER_MONITOR_H
#define _G2_CLIENT_DLL_SAMPLER_MONITOR_H
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <include/g2_monitor.h>
#include <vector>

///////////////////////////////////////////////////////////////////////////////

namespace client {

    class g2monitor_listener;

    class g2monitor {
    protected:
        g2monitor();
    public:
        ~g2monitor();

        static g2monitor& get();
        static g2monitor* from_handle(G2HMONITOR handle);
    private:
        G2HMONITOR _handle;
        g2monitor_listener* _listener;
    public:
        void startup();
        void cleanup();
        void set_listener(g2monitor_listener* listener);

        G2HMONITOR safe_handle() const { return this != NULL ? _handle : G2HNULL; }
    public:
        bool connect(const G2GUID& service, const G2CONNECT_OPTIONS* options = NULL, G2CONNECT_RES* res = NULL);
        void disconnect();
        bool is_connecting() const;
        bool is_connected() const;
        bool is_disconnecting() const;
        bool is_disconnected() const;
        bool is_disconnectable() const;
    public:
        void set_activate(bool activate);
        void set_disconnect_by_me(bool me);
        bool set_device_list_interest_for_live(const std::vector<G2GUID>& GUIDs, bool invoke);
        bool set_device_list_interest_for_status(const std::vector<G2GUID>& GUIDs);
        bool set_device_list_interest_for_health(const std::vector<G2GUID>& GUIDs);
    public:
        bool request_alive_check();
        bool request_update_device_list_interest_for_status(bool force);
        bool request_update_device_list_interest_for_health(bool force);
        void request_delete_device_status_and_health();
        bool request_user_alarm_in_command(const G2MONITORING_USER_ALARM_IN_REQUEST& request);
        bool request_system_log_search(const G2SERVICE_SEARCH_OPTION_SYSTEM_LOG& option);
        bool request_system_log_search_stop();
    public:
        bool get_service_guid(G2GUID& service) const;
        G2GUID get_service_guid() const;
    public:
        bool is_activate() const;
        bool is_monitoring() const;
        bool is_disconnect_by_me() const;
    protected:
        static G2RESULT G2CALLBACK on_connected(G2HMONITOR handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_disconnected(G2HMONITOR handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_require_reconnect(G2HMONITOR handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_event(G2HMONITOR handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_service_log_load(G2HMONITOR handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_service_log_load_end(G2HMONITOR handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_service_log_load_fail(G2HMONITOR handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_service_log_load_stop(G2HMONITOR handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_status_connected(G2HMONITOR handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_status_disconnected(G2HMONITOR handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_status_receive_device_status(G2HMONITOR handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_status_receive_device_health(G2HMONITOR handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_status_receive_event(G2HMONITOR handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
    };

}   // end of client

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_SAMPLER_MONITOR_H


// <EOF>

