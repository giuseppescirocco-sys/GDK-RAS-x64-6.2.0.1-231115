// g2client_admin_detour_proto.cpp : implementation file
//

#include "stdafx.h"
#include "g2client_admin_detour_proto.h"
#include "g2client_admin_detour_proto_listener.h"

#include <assert.h>

#if defined(_WIN32)
#if defined(_WIN64)
#pragma comment(lib, "G2ClientGDKx64.lib")
#else
#pragma comment(lib, "G2ClientGDK.lib")
#endif
#pragma warning(disable : 4244 4267 4312 4800)
#endif

using namespace client;

//////////////////////////////////////////////////////////////////////////

#define REGISTER_CALLBACK(function) \
    g2_admin_detour_proto_register_callback(_handle, G2ADMIN_DETOUR_PROTO_CALLBACK::function, function);

#define CALL_LISTENER(param) {  \
    g2admin_detour_proto_listener* ptr = ((g2admin_detour_proto*)(uparam))->_listener; \
    if (ptr) ptr->param;        \
}

//////////////////////////////////////////////////////////////////////////

g2admin_detour_proto::g2admin_detour_proto(void)
    : _handle(G2HNULL)
    , _listener(NULL)
{
    _handle = g2_admin_detour_proto_initialize((G2UPARAM)(this));

    REGISTER_CALLBACK(on_connected);
    REGISTER_CALLBACK(on_disconnected);
    REGISTER_CALLBACK(on_receive_alive_check);
    REGISTER_CALLBACK(on_receive_rest_api);
}

g2admin_detour_proto::~g2admin_detour_proto(void)
{
    g2_admin_detour_proto_finalize(_handle);
    _handle = G2HNULL;
}

g2admin_detour_proto& g2admin_detour_proto::get(void)
{
    static g2admin_detour_proto s_singleton;
    return s_singleton;
}

g2admin_detour_proto* g2admin_detour_proto::from_handle(G2HADMIN_DP handle)
{
    return &get();
}

//////////////////////////////////////////////////////////////////////////

void g2admin_detour_proto::startup(void)
{
    assert(_handle != G2HNULL && "g2client_admin_detour_proto is not initialized");
    g2_admin_detour_proto_startup(_handle);
}

void g2admin_detour_proto::cleanup(void)
{
    assert(_handle != G2HNULL && "g2client_admin_detour_proto is not initialized");
    g2_admin_detour_proto_cleanup(_handle);
}

void g2admin_detour_proto::set_listener(g2admin_detour_proto_listener* listener)
{
    _listener = listener;
}

bool g2admin_detour_proto::set_options_dispatcher_iocp_use(bool use, int threads)
{
    assert(_handle != G2HNULL && "g2client_admin_detour_proto is not initialized");
    return g2_admin_detour_proto_options_dispatcher_iocp_use(_handle, use, threads);
}

bool g2admin_detour_proto::set_options_session_timeout(unsigned int timeout)
{
    assert(_handle != G2HNULL && "g2client_admin_detour_proto is not initialized");
    return g2_admin_detour_proto_options_session_timeout(_handle, timeout);
}

//////////////////////////////////////////////////////////////////////////

bool g2admin_detour_proto::connect(const G2NETWORK_INFO& ni, const G2CONNECT_OPTIONS* options /*= NULL*/, G2CONNECT_RES* res /*= NULL*/)
{
    assert(_handle != G2HNULL && "g2client_admin_detour_proto is not initialized");
    return g2_admin_detour_proto_connect(_handle, &ni, options, res);
}

bool g2admin_detour_proto::connect_on_active_directory(const G2NETWORK_INFO& ni, const G2CONNECT_OPTIONS* options /*= NULL*/, G2CONNECT_RES* res /*= NULL*/)
{
    assert(_handle != G2HNULL && "g2client_admin_detour_proto is not initialized");
    return g2_admin_detour_proto_connect_on_active_directory(_handle, &ni, options, res);
}

void g2admin_detour_proto::disconnect(int channel, bool graceful)
{
    assert(_handle != G2HNULL && "g2client_admin_detour_proto is not initialized");
    g2_admin_detour_proto_disconnect(_handle, channel, graceful);
}

bool g2admin_detour_proto::is_connecting(int channel) const
{
    assert(_handle != G2HNULL && "g2client_admin_detour_proto is not initialized");
    return g2_admin_detour_proto_is_connecting(_handle, channel);
}

bool g2admin_detour_proto::is_connected(int channel) const
{
    assert(_handle != G2HNULL && "g2client_admin_detour_proto is not initialized");
    return g2_admin_detour_proto_is_connected(_handle, channel);
}

bool g2admin_detour_proto::is_disconnecting(int channel) const
{
    assert(_handle != G2HNULL && "g2client_admin_detour_proto is not initialized");
    return g2_admin_detour_proto_is_disconnecting(_handle, channel);
}

bool g2admin_detour_proto::is_disconnected(int channel) const
{
    assert(_handle != G2HNULL && "g2client_admin_detour_proto is not initialized");
    return g2_admin_detour_proto_is_disconnected(_handle, channel);
}

bool g2admin_detour_proto::is_disconnectable(int channel) const
{
    assert(_handle != G2HNULL && "g2client_admin_detour_proto is not initialized");
    return g2_admin_detour_proto_is_disconnectable(_handle, channel);
}

//////////////////////////////////////////////////////////////////////////

bool g2admin_detour_proto::request_alive_check(int channel, int check)
{
    return g2_admin_detour_proto_request_alive_check(_handle, channel, check);
}

bool g2admin_detour_proto::request_rest_api(int channel, const G2REST_API_REQUEST& req)
{
    return g2_admin_detour_proto_request_rest_api(_handle, channel, &req);
}

//////////////////////////////////////////////////////////////////////////

G2RESULT g2admin_detour_proto::on_connected(G2HADMIN_DP handle, G2WPARAM wparam, G2LPARAM lparam, G2UPARAM uparam)
{
    CALL_LISTENER(on_g2admin_detour_proto_connected(handle, wparam));
    return 1L;
}

G2RESULT g2admin_detour_proto::on_disconnected(G2HADMIN_DP handle, G2WPARAM wparam, G2LPARAM lparam, G2UPARAM uparam)
{
    G2ADMIN_DETOUR_PROTO_PARAM_DISCONNECT* param = (G2ADMIN_DETOUR_PROTO_PARAM_DISCONNECT*)lparam;
    CALL_LISTENER(on_g2admin_detour_proto_disconnected(handle, wparam, (G2DISCONNECT_REASON::TYPE)param->reason, (G2SERVICE_LOGIN_FAIL_REASON::TYPE)param->reason_user));
    return 1L;
}

G2RESULT g2admin_detour_proto::on_receive_alive_check(G2HADMIN_DP handle, G2WPARAM wparam, G2LPARAM lparam, G2UPARAM uparam)
{
    CALL_LISTENER(on_g2admin_detour_proto_receive_response_alive_check(handle, wparam, lparam));
    return 1L;
}

G2RESULT g2admin_detour_proto::on_receive_rest_api(G2HADMIN_DP handle, G2WPARAM wparam, G2LPARAM lparam, G2UPARAM uparam)
{
    G2REST_API_RESPONSE* resp = (G2REST_API_RESPONSE*)lparam;
    CALL_LISTENER(on_g2admin_detour_proto_receive_rest_api(handle, wparam, *resp));
    return 1L;
}