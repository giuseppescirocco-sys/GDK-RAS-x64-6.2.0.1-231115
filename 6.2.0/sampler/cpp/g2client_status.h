// g2client_status.h : header file
//

#ifndef _G2_CLIENT_DLL_SAMPLER_STATUS_H
#define _G2_CLIENT_DLL_SAMPLER_STATUS_H
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <include/g2_status.h>

///////////////////////////////////////////////////////////////////////////////

namespace client {

    class g2status_listener;
    class g2monitoring_device_status;

    class g2status {
    public:
        g2status();
        virtual ~g2status();
    private:
        G2HSTATUS _handle;
        g2status_listener* _listener;
    public:
        void startup(int32_t connections, int32_t callback_server_connections, int32_t callback_server_threads);
        void cleanup();
        void set_listener(g2status_listener* listener);

        bool callback_server_startup(uint16_t port);
        void callback_server_shutdown();
        bool callback_server_is_started() const;

        G2HSTATUS safe_handle() const { return this != NULL ? _handle : G2HNULL; }
    public:
        int32_t connect(const G2GUID& root, const G2CONNECT_OPTIONS* options = NULL, G2CONNECT_RES* res = NULL);
        int32_t connect_ras(const G2NETWORK_INFO& ni, bool idr, const G2CONNECT_OPTIONS* options = NULL, G2CONNECT_RES* res = NULL);
        void disconnect(int32_t channel);
        bool is_connecting(int32_t channel) const;
        bool is_connected(int32_t channel) const;
        bool is_disconnecting(int32_t channel) const;
        bool is_disconnected(int32_t channel) const;
        bool is_disconnectable(int32_t channel) const;
    public:
        bool request_alive_check(int32_t channel);
        bool request_panic_record(int32_t channel, bool on);
        bool request_status(int32_t channel);
        bool request_log(int32_t channel, const G2STATUS_LOG_SEARCH_OPTIONS& options, G2STATUS_LOG::RESULT& res);
    public:
        bool get_server_network_info(int32_t channel, G2SERVER_NETWORK_INFO& ni) const;
        bool get_product_info(int32_t channel, G2_PRODUCT_INFO& pi) const;
        bool get_remote_status_caps(int32_t channel, G2_PRODUCT_INFO_CAPS::REMOTE_STATUS& caps) const;
        bool get_authority(int32_t channel, G2RAS_AUTHORITY& auth) const;
        bool get_status(int32_t channel, g2monitoring_device_status& status) const;
    public:
        bool is_support(int32_t channel, G2STATUS_SUPPORT::QUERY query) const;
        bool is_authority(int32_t channel, G2RAS_AUTHORITY::TYPE authority) const;
        bool is_IDR(int32_t channel) const;
    protected:
        static G2RESULT G2CALLBACK on_connected(G2HSTATUS handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_disconnected(G2HSTATUS handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_status(G2HSTATUS handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_callback_event(G2HSTATUS handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_log_system(G2HSTATUS handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_log_event(G2HSTATUS handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_log_debug(G2HSTATUS handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
    };

}   // end of Idis

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_SAMPLER_STATUS_H


// <EOF>
