using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;
using System.Threading;
using GDK;

class Program
{
    // channel -> sitename
    static readonly Dictionary<int, string> ChannelToSite = new Dictionary<int, string>();

    static void Main(string[] args)
    {
        try
        {
            // 1) Init SDK
            g2main.app_initialize(G2LANGUAGE.ID.ITALIAN);
            Console.WriteLine("GDK init OK");

            // 2) Setup DVRNS/FEN directory
            g2main.dvrns_setup("dvrnames.net", 10088);
            Console.WriteLine("DVRNS setup OK");

            // 3) Watch init
            var watch = new g2watch();
            watch.set_listener(new WatchListener());
            watch.startup(10, IntPtr.Zero);
            Console.WriteLine("WATCH startup OK (10 channels)");

            // 4) Targets (FEN name + user + pass + SERVICE port)
            // IMPORTANT: Port MUST be numeric (e.g., 11000). Do NOT put internal codes here.
            var targets = new List<NvrTarget>
            {
                new NvrTarget(site: "loggebor1", user: "admin", pass: "password", servicePort: 11000),
                new NvrTarget(site: "uffipick",  user: "admin", pass: "password", servicePort: 11000),
            };

            // 5) Connect options
            var options = new G2CONNECT_OPTIONS();
            options.set_default();

            // 6) Connect (RAS event session)
            foreach (var t in targets)
            {
                var ni = BuildNetworkInfoForFen(t);

                G2CONNECT_RES res;
                int channel = watch.connect_ras_event(ref ni, ref options, out res);

                ChannelToSite[channel] = t.Site;

                Console.WriteLine(
                    $"CONNECT_REQ ch={channel} site={t.Site} err={res.err} fen={res.err_dvrns}"
                );
            }

            Console.WriteLine("Monitoring... (CTRL+C per uscire)");

            // Optional: periodic checks
            while (true)
            {
                // for (int ch = 0; ch < 10; ch++)
                // {
                //     watch.request_alive_check(ch);
                //     watch.request_device_status(ch);
                // }

                Thread.Sleep(5000);
            }
        }
        catch (Exception ex)
        {
            Console.WriteLine("FATAL: " + ex);
        }
        finally
        {
            try { g2main.app_finalize(); } catch { }
        }
    }

    static G2NETWORK_INFO BuildNetworkInfoForFen(NvrTarget t)
    {
        var ni = new G2NETWORK_INFO();

        // Version required by many builds
        ni._version._version = (int)G2VERSION_NETWORK.TYPE.NETWORKINFO;

        // Use FEN/DVRNS name as address
        ni._address_type = G2NETWORK_INFO.ADDRESS_TYPE.DVRNS;
        ni._address = t.Site;

        // Credentials
        ni._user_id = t.User;
        ni._password = t.Pass;

        // Protocols for IDIS NVR
        ni._command_protocol_type = G2NETWORK_INFO.COMMAND_PROTOCOL_TYPE.IDIS;
        ni._media_stream_protocol_type = G2NETWORK_INFO.MEDIA_STREAM_PROTOCOL_TYPE.IDIS;
        ni._media_record_protocol_type = G2NETWORK_INFO.MEDIA_STREAM_PROTOCOL_TYPE.IDIS;
        ni._media_search_protocol_type = G2NETWORK_INFO.MEDIA_STREAM_PROTOCOL_TYPE.IDIS;

        // Service port (numeric!)
        if (t.ServicePort > 0)
            ni.set_port(G2NETWORK_INFO.PORT_TYPE.SERVICE_PORT, (ushort)t.ServicePort);

        return ni;
    }

    class NvrTarget
    {
        public string Site;
        public string User;
        public string Pass;
        public int ServicePort;

        public NvrTarget(string site, string user, string pass, int servicePort)
        {
            Site = site;
            User = user;
            Pass = pass;
            ServicePort = servicePort;
        }
    }

    class WatchListener : g2watch_listener
    {
        public void on_g2watch_connected(int handle, int channel)
        {
            Console.WriteLine($"CONNECTED ch={channel} site={Site(channel)}");
        }

        public void on_g2watch_disconnected(int handle, int channel, G2DISCONNECT_REASON.TYPE reason)
        {
            Console.WriteLine($"DISCONNECTED ch={channel} site={Site(channel)} reason={reason}");
        }

        public void on_g2watch_receive_event(int handle, int channel, ref G2EVENT_INFO ei)
        {
            Console.WriteLine($"EVENT ch={channel} site={Site(channel)} L1={ei.level1} L2={ei.level2}");
        }

        public void on_g2watch_receive_device_status(int handle, int channel, ref G2DEVICE_STATUS status)
        {
            Console.WriteLine($"STATUS ch={channel} site={Site(channel)} sitename={status._sitename._string}");
        }

        // --- required stubs ---
        public void on_g2watch_receive_frame_data(int h, int c, ref G2FRAME f) { }
        public void on_g2watch_receive_audio_data(int h, int c, ref G2FRAME f) { }
        public void on_g2watch_receive_ptz_preset(int h, int c, int cam, ref G2LIVE_PTZ_PRESET p) { }
        public void on_g2watch_receive_ptz_menu(int h, int c, int cam, ref G2LIVE_PTZ_MENU m) { }
        public void on_g2watch_receive_camera_title_idr(int h, int c, int cam, string title) { }
        public void on_g2watch_receive_text_in(int h, int c, ref G2TEXT_IN d) { }
        public void on_g2watch_receive_network_camera_information(int h, int c) { }
        public void on_g2watch_receive_audio_out_not_available(int h, int c) { }
        public void on_g2watch_receive_command_result_control_color_status(int h, int c, int cam, ref G2LIVE_COMMAND_CONTROL_COLOR control, ref G2LIVE_COMMAND_CONTROL_COLOR_RANGE range) { }
        public void on_g2watch_receive_command_result_control_color(int h, int c, int cam, ref G2LIVE_COMMAND_CONTROL_COLOR control, G2LIVE_COMMAND_RESULT.TYPE result) { }
        public void on_g2watch_receive_command_result_control_ptz_status(int h, int c, int cam, ref G2LIVE_COMMAND_CONTROL_PTZ control, ref G2LIVE_COMMAND_CONTROL_PTZ_RANGE range) { }
        public void on_g2watch_receive_command_result_control_ptz(int h, int c, int cam, G2LIVE_COMMAND_RESULT.TYPE result) { }
        public void on_g2watch_receive_network_alarm_result(int h, int c, ref G2LIVE_NETWORK_ALARM_RESULT r) { }
        public void on_g2watch_receive_elevator_status_info_response(int h, int c, uint seq) { }
        public void on_g2watch_receive_instant_recording_start(int h, int c, G2INSTANT_RECORDING_RESULT.TYPE r, G2INSTANT_RECORDING_CHANNEL_STATUS[] s) { }
        public void on_g2watch_receive_instant_recording_stop(int h, int c, G2INSTANT_RECORDING_RESULT.TYPE r) { }
        public void on_g2watch_receive_instant_recording_status(int h, int c, G2INSTANT_RECORDING_RESULT.TYPE r, G2INSTANT_RECORDING_CHANNEL_STATUS[] s) { }
        public void on_g2watch_receive_rds_remote_control(int h, int c, ref G2LIVE_RDS_REMOTE_CONTROL_RESPONSE resp) { }
        public void on_g2watch_receive_rest_api(int h, int c, ref G2REST_API_RESPONSE resp) { }
        public void on_g2watch_receive_gps_data(int h, int c, ref G2EVENT gps) { }
        public void on_g2watch_audio_streaming_started(int h, int c, int cam) { }
        public void on_g2watch_audio_streaming_stopped(int h, int c, int cam) { }
        public void on_g2watch_audio_capturing_started(int h, int c, int cam) { }
        public void on_g2watch_audio_capturing_stopped(int h, int c, int cam) { }
        public void on_g2watch_probe_session_profile(int h, int c, ref G2PROBE_SESSION_PROFILE p) { }
        public void on_g2watch_si_fns_receive_audio_out_open(int h, int c, ref G2AUDIO_CODEC_INFO ci, bool available, int num) { }
        public void on_g2watch_si_fns_receive_audio_codec_info(int h, int c, ref G2AUDIO_CODEC_INFO ci, int num) { }

        static string Site(int channel)
        {
            return ChannelToSite.TryGetValue(channel, out var s) ? s : "?";
        }
    }
}
