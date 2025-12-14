using System;
using System.Collections.Generic;
using System.Text;
using System.Threading;
using System.Windows.Forms;
using GDK;

namespace GDK_tester
{
    using G2HWATCH = System.Int32;

    public partial class TesterAudioOut : g2watch_listener
    {
        #region g2watch_listener

        public void on_g2watch_connected(G2HWATCH handle, int channel)
        {
            lock (_adaptor) {
                if (_channel != channel) {
                    _adaptor.disconnect(channel);
                    return;
                }
            }

            _adaptor.set_session_timeout(channel, 120000);

            onPostWatchConnected();
        }
        public void on_g2watch_disconnected(G2HWATCH handle, int channel, G2DISCONNECT_REASON.TYPE reason)
        {
            lock (_adaptor) {
                if (_channel != channel) {
                    return;
                }
            }

            _channel = -1;

            onPostWatchDisconnected(reason);
        }
        public void on_g2watch_receive_frame_data(G2HWATCH handle, int channel, ref G2FRAME frame) {}
        public void on_g2watch_receive_audio_data(G2HWATCH handle, int channel, ref G2FRAME frame) {}
        public void on_g2watch_receive_event(G2HWATCH handle, int channel, ref G2EVENT_INFO ei) {}
        public void on_g2watch_receive_device_status(G2HWATCH handle, int channel, ref G2DEVICE_STATUS status)
        {
            _status = status;
        }
        public void on_g2watch_receive_ptz_preset(G2HWATCH handle, int channel, int camera, ref G2LIVE_PTZ_PRESET preset) {}
        public void on_g2watch_receive_ptz_menu(G2HWATCH handle, int channel, int camera, ref G2LIVE_PTZ_MENU menu) {}
        public void on_g2watch_receive_camera_title_idr(G2HWATCH handle, int channel, int camera, string title) {}
        public void on_g2watch_receive_text_in(G2HWATCH handle, int channel, ref G2TEXT_IN data) {}
        public void on_g2watch_receive_network_camera_information(G2HWATCH handle, int channel) {}
        public void on_g2watch_receive_audio_out_not_available(G2HWATCH handle, int channel) {}
        public void on_g2watch_receive_command_result_control_color_status(G2HWATCH handle, int channel, int camera, ref G2LIVE_COMMAND_CONTROL_COLOR control, ref G2LIVE_COMMAND_CONTROL_COLOR_RANGE range) {}
        public void on_g2watch_receive_command_result_control_color(G2HWATCH handle, int channel, int camera, ref G2LIVE_COMMAND_CONTROL_COLOR control, G2LIVE_COMMAND_RESULT.TYPE result) {}
        public void on_g2watch_receive_command_result_control_ptz_status(G2HWATCH handle, int channel, int camera, ref G2LIVE_COMMAND_CONTROL_PTZ control, ref G2LIVE_COMMAND_CONTROL_PTZ_RANGE range) {}
        public void on_g2watch_receive_command_result_control_ptz(G2HWATCH handle, int channel, int camera, G2LIVE_COMMAND_RESULT.TYPE result) {}
        public void on_g2watch_receive_network_alarm_result(G2HWATCH handle, int channel, ref G2LIVE_NETWORK_ALARM_RESULT result) {}
        public void on_g2watch_receive_elevator_status_info_response(G2HWATCH handle, int channel, uint seq_number) {}
        public void on_g2watch_receive_instant_recording_start(G2HWATCH handle, int channel, G2INSTANT_RECORDING_RESULT.TYPE result, G2INSTANT_RECORDING_CHANNEL_STATUS[] status) {}
        public void on_g2watch_receive_instant_recording_stop(G2HWATCH handle, int channel, G2INSTANT_RECORDING_RESULT.TYPE result) {}
        public void on_g2watch_receive_instant_recording_status(G2HWATCH handle, int channel, G2INSTANT_RECORDING_RESULT.TYPE result, G2INSTANT_RECORDING_CHANNEL_STATUS[] status) {}
        public void on_g2watch_receive_rds_remote_control(G2HWATCH handle, int channel, ref G2LIVE_RDS_REMOTE_CONTROL_RESPONSE resp) {}
        public void on_g2watch_receive_rest_api(G2HWATCH handle, int channel, ref G2REST_API_RESPONSE resp) {}
        public void on_g2watch_receive_gps_data(G2HWATCH handle, int channel, ref G2EVENT gps_data) {}
        public void on_g2watch_audio_streaming_started(G2HWATCH handle, int channel, int camera) {}
        public void on_g2watch_audio_streaming_stopped(G2HWATCH handle, int channel, int camera) {}
        public void on_g2watch_audio_capturing_started(G2HWATCH handle, int channel, int camera) {}
        public void on_g2watch_audio_capturing_stopped(G2HWATCH handle, int channel, int camera) {}
        public void on_g2watch_probe_session_profile(G2HWATCH handle, int channel, ref G2PROBE_SESSION_PROFILE probe) {}
        public void on_g2watch_si_fns_receive_audio_out_open(G2HWATCH handle, int channel, ref G2AUDIO_CODEC_INFO ci, bool available, int num)
        {
            onPostWatchReceiveAudioOutOpen(ci, available, num);
        }
        public void on_g2watch_si_fns_receive_audio_codec_info(G2HWATCH handle, int channel, ref G2AUDIO_CODEC_INFO ci, int num)
        {
            onPostWatchReceiveAudioCodecInfo(ci, num);
        }

        #endregion // g2watch_listener
    }
}
