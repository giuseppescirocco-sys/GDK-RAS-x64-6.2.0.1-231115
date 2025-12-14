// g2_define_admin_detour_proto.h : header file
//

#ifndef _G2_DEFINE_ADMIN_DETOUR_PROTO_H
#define _G2_DEFINE_ADMIN_DETOUR_PROTO_H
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

struct G2ADMIN_DETOUR_PROTO_CALLBACK {
    enum TYPE {
        on_connected = 0,
        on_disconnected = 1,
        on_receive_alive_check = 2,
        on_receive_rest_api = 3,

        CALLBACK_COUNT = 4
    };
};

///////////////////////////////////////////////////////////////////////////////

struct G2ADMIN_DETOUR_PROTO_PARAM_DISCONNECT {
    unsigned int reason;
    int reason_user;
};

#ifdef __cplusplus
}
#endif

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_DEFINE_ADMIN_DETOUR_PROTO_H


// <EOF>

