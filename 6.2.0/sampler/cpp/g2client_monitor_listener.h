// g2client_monitor_listener.h : header file
//

#ifndef _G2_CLIENT_DLL_SAMPLER_MONITOR_LISTENER_H
#define _G2_CLIENT_DLL_SAMPLER_MONITOR_LISTENER_H
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include <include/g2_monitor.h>
#include <vector>

///////////////////////////////////////////////////////////////////////////////

namespace client {

    class g2monitoring_device_status;

    class g2monitor_listener {
    public:
        virtual void on_g2monitor_connected(G2HMONITOR handle, const G2GUID& service) = 0;
        virtual void on_g2monitor_disconnected(G2HMONITOR handle, const G2GUID& service, G2DISCONNECT_REASON::TYPE reason) = 0;
        virtual void on_g2monitor_require_reconnect(G2HMONITOR handle, const G2GUID& service, bool& reconnect) = 0;
        virtual void on_g2monitor_receive_event(G2HMONITOR handle, const G2EVENT_INFO& ei) = 0;
        virtual void on_g2monitor_receive_service_log_load(G2HMONITOR handle, const G2SYSTEM_LOG& log) = 0;
        virtual void on_g2monitor_receive_service_log_load_end(G2HMONITOR handle) = 0;
        virtual void on_g2monitor_receive_service_log_load_fail(G2HMONITOR handle) = 0;
        virtual void on_g2monitor_receive_service_log_load_stop(G2HMONITOR handle) = 0;
        virtual void on_g2monitor_status_connected(G2HMONITOR handle, const G2GUID& service) = 0;
        virtual void on_g2monitor_status_disconnected(G2HMONITOR handle, const G2GUID& service, G2DISCONNECT_REASON::TYPE reason) = 0;
        virtual void on_g2monitor_status_receive_device_status(G2HMONITOR handle, const std::vector<std::shared_ptr<g2monitoring_device_status> >& status) = 0;
        virtual void on_g2monitor_status_receive_device_health(G2HMONITOR handle, const std::vector<G2MONITORING_DEVICE_HEALTH>& health) = 0;
        virtual void on_g2monitor_status_receive_event(G2HMONITOR handle, const G2EVENT_INFO& ei) = 0;
    };

}   // end of client

///////////////////////////////////////////////////////////////////////////////
#endif  // _G2_CLIENT_DLL_SAMPLER_MONITOR_LISTENER_H


// <EOF>

