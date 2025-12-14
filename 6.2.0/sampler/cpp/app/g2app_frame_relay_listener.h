// g2app_frame_relay_listener.h : header file
//

#ifndef _G2_CLIENT_DLL_SAMPLER_APP_FRAME_RELAY_LISTENER_H
#define _G2_CLIENT_DLL_SAMPLER_APP_FRAME_RELAY_LISTENER_H
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <include/app/g2_app_frame_relay.h>
#include <string>

///////////////////////////////////////////////////////////////////////////////

namespace client {

    class g2app_frame_relay_listener {
    public:
        virtual void on_g2app_frame_relay_connected(G2HANDLE handle, int32_t channel) = 0;
        virtual void on_g2app_frame_relay_disconnected(G2HANDLE handle, int32_t channel, int32_t reason) = 0;
        virtual void on_g2app_frame_relay_receive_request_site_product_info(G2HANDLE handle, int32_t channel) = 0;
    };

}   // end of client

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_SAMPLER_APP_FRAME_RELAY_LISTENER_H


// <EOF>

