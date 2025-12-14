using System;
using System.Collections.Generic;
using System.IO;
using System.Text;
using System.Runtime.InteropServices;
using System.Diagnostics;
using System.Windows.Forms;
using GDK;

namespace GDK_tester
{
    using G2HSTATUS = System.Int32;

    public partial class TesterEventCallbackServer : g2status_listener
    {
        public void on_g2status_connected(G2HSTATUS handle, int channel) { }
        public void on_g2status_disconnected(G2HSTATUS handle, int channel, G2DISCONNECT_REASON.TYPE reason) { }
        public void on_g2status_receive_instant_recording_start(G2HSTATUS handle, int channel, G2INSTANT_RECORDING_RESULT.TYPE result, G2INSTANT_RECORDING_CHANNEL_STATUS[] status) { }
        public void on_g2status_receive_instant_recording_stop(G2HSTATUS handle, int channel, G2INSTANT_RECORDING_RESULT.TYPE result) { }
        public void on_g2status_receive_instant_recording_status(G2HSTATUS handle, int channel, G2INSTANT_RECORDING_RESULT.TYPE result, G2INSTANT_RECORDING_CHANNEL_STATUS[] status) { }
        public void on_g2status_receive_status(G2HSTATUS handle, int channel, ref g2monitoring_device_status status) { }
        public void on_g2status_receive_callback_event(G2HSTATUS handle, ref G2EVENT_INFO info)
        {
            receiveCallbackEvent(ref info);
        }
        public void on_g2status_receive_log_system(G2HSTATUS handle, int channel, G2STATUS_LOG_SYSTEM[] logs) { }
        public void on_g2status_receive_log_event(G2HSTATUS handle, int channel, G2STATUS_LOG_EVENT[] logs) { }
        public void on_g2status_receive_log_debug(G2HSTATUS handle, int channel, G2STATUS_LOG_SYSTEM[] logs) { }
    }
}
