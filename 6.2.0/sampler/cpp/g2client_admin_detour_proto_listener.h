// g2client_admin_detour_proto_listener.h : header file
//

#ifndef _G2_CLIENT_DLL_SAMPLER_ADMIN_DETOUR_PROTO_LISTENER_H_
#define _G2_CLIENT_DLL_SAMPLER_ADMIN_DETOUR_PROTO_LISTENER_H_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <include/g2_admin_detour_proto.h>

namespace client {

//////////////////////////////////////////////////////////////////////////

class g2admin_detour_proto_listener
{
public:
    virtual void on_g2admin_detour_proto_connected(G2HADMIN_DP handle, int channel) = 0;
    virtual void on_g2admin_detour_proto_disconnected(G2HADMIN_DP handle, int channel, G2DISCONNECT_REASON::TYPE reason, G2SERVICE_LOGIN_FAIL_REASON::TYPE reason_user) = 0;
    virtual void on_g2admin_detour_proto_receive_response_alive_check(G2HADMIN_DP handle, int channel, int check) = 0;
    virtual void on_g2admin_detour_proto_receive_rest_api(G2HADMIN_DP handle, int channel, const G2REST_API_RESPONSE& resp) {}
};

//////////////////////////////////////////////////////////////////////////

} // !_namespace_client

#endif // !_G2_CLIENT_DLL_SAMPLER_ADMIN_DETOUR_PROTO_LISTENER_H_
