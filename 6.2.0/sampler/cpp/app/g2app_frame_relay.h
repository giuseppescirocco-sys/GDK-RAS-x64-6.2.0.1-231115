// g2app_frame_relay.h : header file
//

#ifndef _G2_CLIENT_DLL_SAMPLER_APP_FRAME_RELAY_H
#define _G2_CLIENT_DLL_SAMPLER_APP_FRAME_RELAY_H
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <include/app/g2_app_frame_relay.h>
#include <string>

///////////////////////////////////////////////////////////////////////////////

namespace client {

    class g2app_frame_relay_listener;

    class g2app_frame_relay {
    public:
        g2app_frame_relay();
        virtual ~g2app_frame_relay();
    private:
        G2HANDLE _handle;
        g2app_frame_relay_listener* _listener;
    public:
        void startup(int32_t connections, uint32_t send_queue_size_limit = 0);
        void cleanup();
        void set_listener(g2app_frame_relay_listener* listener);

        G2HANDLE safe_handle() const { return this != NULL ? _handle : G2HNULL; }
    public:
        int32_t connect(const G2NETWORK_INFO& ni, const G2CONNECT_OPTIONS* options = NULL, G2CONNECT_RES* res = NULL);
        void disconnect(int32_t channel);
        bool is_connecting(int32_t channel) const;
        bool is_connected(int32_t channel) const;
        bool is_disconnecting(int32_t channel) const;
        bool is_disconnected(int32_t channel) const;
        bool is_disconnectable(int32_t channel) const;
    public:
        bool request_alive_check(int32_t channel, int32_t val);
        bool send_site_connected(int32_t channel, const G2STRING_64& site);
        bool send_site_disconnected(int32_t channel, const G2STRING_64& site, int32_t reason);
        bool send_site_product_info(int32_t channel, const G2STRING_64& site, bool(G2API *get_adaptor)(G2HANDLE, void*), G2HANDLE from_handle, int32_t from_channel);
        bool send_site_frame_data(int32_t channel, const G2STRING_64& site, const G2FRAME& frame);
    public:
        bool is_able_to_send(int32_t channel, uint32_t size) const;
    public:
        static bool search_controller_option_read_file(const std::wstring& path, G2APP_FRAME_RELAY_SEARCH_CONTROLLER_OPTION& option);
    protected:
        static G2RESULT G2CALLBACK on_connected(G2HANDLE handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_disconnected(G2HANDLE handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
        static G2RESULT G2CALLBACK on_receive_request_site_product_info(G2HANDLE handle, G2WPARAM wParam, G2LPARAM lParam, G2UPARAM uParam);
    };

}   // end of client

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_SAMPLER_APP_FRAME_RELAY_H


// <EOF>

