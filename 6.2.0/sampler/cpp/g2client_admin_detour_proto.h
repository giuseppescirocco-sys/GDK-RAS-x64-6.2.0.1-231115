// g2client_admin_detour_proto.h : header file
//

#ifndef _G2_CLIENT_DLL_SAMPLER_ADMIN_DETOUR_PROTO_H_
#define _G2_CLIENT_DLL_SAMPLER_ADMIN_DETOUR_PROTO_H_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <include/g2_define.h>
#include <include/g2_admin_detour_proto.h>

namespace client {
    class g2admin_detour_proto_listener;

//////////////////////////////////////////////////////////////////////////

class g2admin_detour_proto G2SEALED
{
protected:
    g2admin_detour_proto(void);

public:
    ~g2admin_detour_proto(void);

    static g2admin_detour_proto& get(void);
    static g2admin_detour_proto* from_handle(G2HADMIN_DP handle);

private:
    G2HADMIN_DP _handle;
    g2admin_detour_proto_listener* _listener;

public:
    void startup(void);
    void cleanup(void);
    void set_listener(g2admin_detour_proto_listener* listener);
    bool set_options_dispatcher_iocp_use(bool use, int threads);
    bool set_options_session_timeout(unsigned int timeout);

    G2HADMIN_DP safe_handle(void) const { return this != NULL ? _handle : G2HNULL; }

public:
    bool connect(const G2NETWORK_INFO& ni, const G2CONNECT_OPTIONS* options = NULL, G2CONNECT_RES* res = NULL);
    bool connect_on_active_directory(const G2NETWORK_INFO& ni, const G2CONNECT_OPTIONS* options = NULL, G2CONNECT_RES* res = NULL);
    void disconnect(int channel, bool graceful);
    bool is_connecting(int channel) const;
    bool is_connected(int channel) const;
    bool is_disconnecting(int channel) const;
    bool is_disconnected(int channel) const;
    bool is_disconnectable(int channel) const;

public:
    bool request_alive_check(int channel, int check);
    bool request_rest_api(int channel, const G2REST_API_REQUEST& req);

protected:
    static G2RESULT G2CALLBACK on_connected(G2HADMIN_DP handle, G2WPARAM wparam, G2LPARAM lparam, G2UPARAM uparam);
    static G2RESULT G2CALLBACK on_disconnected(G2HADMIN_DP handle, G2WPARAM wparam, G2LPARAM lparam, G2UPARAM uparam);
    static G2RESULT G2CALLBACK on_receive_alive_check(G2HADMIN_DP handle, G2WPARAM wparam, G2LPARAM lparam, G2UPARAM uparam);
    static G2RESULT G2CALLBACK on_receive_rest_api(G2HADMIN_DP handle, G2WPARAM wparam, G2LPARAM lparam, G2UPARAM uparam);

private:
    g2admin_detour_proto(const g2admin_detour_proto&) = delete;
    g2admin_detour_proto& operator=(const g2admin_detour_proto&) = delete;
};

//////////////////////////////////////////////////////////////////////////

} // !_namespace_client

#endif // !_G2_CLIENT_DLL_SAMPLER_ADMIN_DETOUR_PROTO_H_
