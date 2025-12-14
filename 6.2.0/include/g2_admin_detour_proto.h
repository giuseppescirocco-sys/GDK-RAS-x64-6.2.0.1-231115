// g2_admin_detour_proto.h : header file
//

#ifndef _G2_CLIENT_DLL_ADMIN_DETOUR_PROTO_H
#define _G2_CLIENT_DLL_ADMIN_DETOUR_PROTO_H
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include "g2_define_admin_detour_proto.h"
#include "g2_define_rest.h"

#ifdef __cplusplus
extern "C" {
#endif

///////////////////////////////////////////////////////////////////////////////

G2_DLLFUNC void G2API g2_admin_detour_proto_register_callback(G2HADMIN_DP handle, unsigned int type, G2FUN_LISTENER func);

///////////////////////////////////////////////////////////////////////////////

G2_DLLFUNC G2HADMIN_DP G2API g2_admin_detour_proto_initialize(G2UPARAM param);
G2_DLLFUNC void G2API g2_admin_detour_proto_finalize(G2HADMIN_DP handle);
G2_DLLFUNC bool G2API g2_admin_detour_proto_options_dispatcher_iocp_use(G2HADMIN_DP handle, bool use, int threads);
G2_DLLFUNC bool G2API g2_admin_detour_proto_options_session_timeout(G2HADMIN_DP handle, unsigned int timeout);
G2_DLLFUNC void G2API g2_admin_detour_proto_startup(G2HADMIN_DP handle);
G2_DLLFUNC void G2API g2_admin_detour_proto_cleanup(G2HADMIN_DP handle);

///////////////////////////////////////////////////////////////////////////////

G2_DLLFUNC int  G2API g2_admin_detour_proto_connect(G2HADMIN_DP handle, const G2NETWORK_INFO* ni, const G2CONNECT_OPTIONS* options, G2CONNECT_RES* res);
G2_DLLFUNC int  G2API g2_admin_detour_proto_connect_on_active_directory(G2HADMIN_DP handle, const G2NETWORK_INFO* ni, const G2CONNECT_OPTIONS* options, G2CONNECT_RES* res);
G2_DLLFUNC bool G2API g2_admin_detour_proto_disconnect(G2HADMIN_DP handle, int channel, bool graceful);
G2_DLLFUNC bool G2API g2_admin_detour_proto_is_connecting(G2HADMIN_DP handle, int channel);
G2_DLLFUNC bool G2API g2_admin_detour_proto_is_connected(G2HADMIN_DP handle, int channel);
G2_DLLFUNC bool G2API g2_admin_detour_proto_is_disconnecting(G2HADMIN_DP handle, int channel);
G2_DLLFUNC bool G2API g2_admin_detour_proto_is_disconnected(G2HADMIN_DP handle, int channel);
G2_DLLFUNC bool G2API g2_admin_detour_proto_is_disconnectable(G2HADMIN_DP handle, int channel);

///////////////////////////////////////////////////////////////////////////////

G2_DLLFUNC bool G2API g2_admin_detour_proto_request_alive_check(G2HADMIN_DP handle, int channel, int check);
G2_DLLFUNC bool G2API g2_admin_detour_proto_request_rest_api(G2HADMIN_DP handle, int channel, const G2REST_API_REQUEST* req);

///////////////////////////////////////////////////////////////////////////////

#ifdef __cplusplus
}
#endif

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_ADMIN_DETOUR_PROTO_H


// <EOF>

