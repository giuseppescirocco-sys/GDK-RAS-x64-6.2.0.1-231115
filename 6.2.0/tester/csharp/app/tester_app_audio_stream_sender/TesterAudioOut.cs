using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Diagnostics;
using System.Drawing;
using System.IO;
using System.Text;
using System.Windows.Forms;
using SlimDX;
using SlimDX.DirectSound;

using GDK;

namespace GDK_tester
{
    public partial class TesterAudioOut : Form
    {
        public TesterAudioOut()
        {
            InitializeComponent();

            _adaptor = new g2watch();
            _adaptor.set_listener(this);
            _adaptor.startup(2, 60000, Handle);
            _decoder = new g2decoder_audio();
            _channel = -1;
            _num = -1;
            _encoded = null;

            _capture = new SoundCapture();
            foreach (DeviceInformation di in _capture.Devices) {
                CBX_DEVICES.Items.Add(di.Description);
            }
            if (CBX_DEVICES.Items.Count > 0) {
                CBX_DEVICES.SelectedIndex = 0;
                BTN_CONNECT.Enabled = true;
                BTN_DISCONNECT.Enabled = false;
                BTN_START.Enabled = true;
                BTN_STOP.Enabled = false;
                GRP_CONTROL_AUDIO.Enabled = false;

                _looper = new g2looper();
                _looper.create(looperProc);
                _looper.name = "TesterAudioOut::looperProc";
                _looper.run(true);
            }
            else {
                BTN_CONNECT.Enabled = false;
                BTN_DISCONNECT.Enabled = false;
                GRP_CONTROL_AUDIO.Enabled = false;
            }

            _finalize = false;
        }
        private void on_form_closing(object sender, FormClosingEventArgs e)
        {
            _finalize = true;

            if (_looper != null) {
                _looper.cleanup();
            }
            if (_capture != null) {
                _capture.cleanup();
            }
            if (_adaptor.is_disconnectable(_channel)) {
                _adaptor.disconnect(_channel);

                while (validChannel(_channel)) {
                    g2looper.sleep(10);
                }
            }
            _adaptor.cleanup();
            _decoder.encoder_cleanup();
        }
        protected void looperProc()
        {
            byte[] data;
            int size;
            if (_capture.check(out data, out size)) {
                if (_encoded == null || _encoded.Length < size) {
                    _encoded = new byte[size];
                }

                G2ENCODER_AUDIO_PARAM param = new G2ENCODER_AUDIO_PARAM();
                param._data = data;
                param._output = _encoded;
                param._data_len = (uint)size;
                if (_decoder.compress(ref param)) {
                    while (validChannel(_channel)) {
                        if (_adaptor.is_able_to_send(_channel, param._output_len)) {
                            G2RESULT_SEND resSend = new G2RESULT_SEND();
                            if (!_adaptor.si_fns_send_audio_out_data(_channel, _num, ref _ci, param._output, (int)param._output_len, out resSend)) {
                                Debug.WriteLine(string.Format("{0} - failed to send audio out data: {1}", DateTime.Now, resSend.result));
                            }
                            break;
                        }
                        g2looper.sleep(1);
                    }
                }
            }
            else {
                g2looper.sleep(1);
            }
        }
        private void onBtnConnect(object sender, EventArgs e)
        {
            form_connect form = new form_connect(G2NETWORK_INFO.PORT_TYPE.WATCH_PORT, 8016);
            if (form.ShowDialog(this) != DialogResult.OK) {
                return;
            }

            BTN_CONNECT.Enabled = false;

            G2NETWORK_INFO ni = form.internal_inf.ni;
            int channel_pre = _channel;
            if (_adaptor.is_disconnectable(channel_pre)) {
                _adaptor.disconnect(channel_pre);

                while (_adaptor.is_disconnected(channel_pre) != true) {
                    g2looper.sleep(10);
                }
            }
            if (ni._address_type == G2NETWORK_INFO.ADDRESS_TYPE.DVRNS) {
                if (form.internal_inf.FEN_query) {
                    if (g2fen.get().is_startup() != true) {
                        g2fen.get().startup(2, 2, 2, 2, "tester_fen_history_watch.dat");
                    }

                    if (g2fen.get().is_startup()) {
                        this.Enabled = false;
                        g2fen.get().set_gateway(ni._extra_server_address, ni.get_port(G2NETWORK_INFO.PORT_TYPE.EXTRA_SERVER_PORT));
                        g2fen.get().join_service((uint)TimeSpan.FromMinutes(2).TotalMilliseconds, true);
                        this.Enabled = true;
                    }

                    if (g2fen.get().is_activate() != true) {
                        g2main.dvrns_setup(ni._extra_server_address, ni.get_port(G2NETWORK_INFO.PORT_TYPE.EXTRA_SERVER_PORT));
                    }
                }
            }
            lock (_adaptor) {
                G2CONNECT_RES res;
                int channel = _adaptor.connect_ras(ref ni, out res);
                if (validChannel(channel)) {
                    BTN_DISCONNECT.Enabled = true;

                    _channel = channel;
                }
                else {
                    _channel = -1;

                    if (res._err_dvrns != 0) {
                        string error = g2foundation.get_string_dvrns_error(res._err_dvrns);
                        MessageBox.Show(error, "Dvrns Error...");
                    }

                    BTN_CONNECT.Enabled = true;
                }
            }
        }
        private void onBtnDisconnect(object sender, EventArgs e)
        {
            int channel = _channel;
            if (validChannel(channel)) {
                _adaptor.disconnect(channel);
            }
        }
        private void onBtnStart(object sender, EventArgs e)
        {
            _num = (int)NUD_AUDIO_OUT.Value - 1;
            if (_status.audio_out(_num) != G2DEVICE_STATUS.COMMON.ACTIVE) {
                MessageBox.Show("Remote audio out device is not activated.");
                return;
            }
            if (_adaptor.si_fns_request_audio_out_open(_channel, _num)) {
                BTN_START.Enabled = false;
                BTN_STOP.Enabled = true;
                CBX_DEVICES.Enabled = false;
                NUD_AUDIO_OUT.Enabled = false;
            }
            else {
                MessageBox.Show("Failed to start capturing.");
            }
        }
        private void onBtnStop(object sender, EventArgs e)
        {
            _looper.suspend();
            _capture.cleanup();
            _adaptor.si_fns_request_audio_out_close(_channel, _num);

            BTN_START.Enabled = true;
            BTN_STOP.Enabled = false;
            CBX_DEVICES.Enabled = true;
            NUD_AUDIO_OUT.Enabled = true;
        }
        public void onPostWatchConnected()
        {
            if (this.InvokeRequired) {
                this.BeginInvoke((MethodInvoker)delegate() {
                    onPostWatchConnected();
                });
                return;
            }

            int count_audio_out = 0;
            G2_PRODUCT_INFO pi;
            if (_adaptor.get_product_info(_channel, out pi)) {
                count_audio_out = pi.device.count_audio_out;
            }
            if (count_audio_out > 0) {
                BTN_CONNECT.Enabled = false;
                BTN_DISCONNECT.Enabled = true;
                BTN_START.Enabled = true;
                BTN_STOP.Enabled = false;
                CBX_DEVICES.Enabled = true;
                GRP_CONTROL_AUDIO.Enabled = true;
                NUD_AUDIO_OUT.Enabled = true;
                NUD_AUDIO_OUT.Maximum = count_audio_out;
                NUD_AUDIO_OUT.Value = NUD_AUDIO_OUT.Minimum;
            }
            else {
                MessageBox.Show("Unavailable remote audio out.");
                _adaptor.disconnect(_channel);
            }

            _ci = new G2AUDIO_CODEC_INFO();
        }
        public void onPostWatchDisconnected(G2DISCONNECT_REASON.TYPE reason)
        {
            if (this.InvokeRequired) {
                this.BeginInvoke((MethodInvoker)delegate() {
                    onPostWatchDisconnected(reason);
                });
                return;
            }
            if (_finalize != true) {
                CBX_DEVICES.Enabled = true;
                BTN_START.Enabled = true;
                BTN_STOP.Enabled = false;
                BTN_CONNECT.Enabled = true;
                BTN_DISCONNECT.Enabled = false;
                GRP_CONTROL_AUDIO.Enabled = false;
                NUD_AUDIO_OUT.Enabled = true;

                _looper.suspend();
                _capture.cleanup();
                _decoder.encoder_cleanup();

                if (reason != G2DISCONNECT_REASON.TYPE.LOGOUT) {
                    string reasonStr = g2foundation.get_string_disconnect_reason(reason);
                    MessageBox.Show(string.Format("{0} ({1})", reasonStr, reason));
                }
            }
        }
        public void onPostWatchReceiveAudioOutOpen(G2AUDIO_CODEC_INFO ci, bool available, int num)
        {
            if (this.InvokeRequired) {
                this.BeginInvoke((MethodInvoker)delegate() {
                    onPostWatchReceiveAudioOutOpen(ci, available, num);
                });
                return;
            }

            if (available) {
                _ci = ci;

                int selected = CBX_DEVICES.SelectedIndex;
                Guid guid = _capture.Devices[selected].DriverGuid;
                if (_capture.startup(guid, ref _ci) &&
                    _decoder.encoder_startup(ref _ci)) {
                    _looper.resume();
                    return;
                }
                else {
                    _capture.cleanup();
                    _decoder.encoder_cleanup();
                    MessageBox.Show("Failed to initialize capture device.");
                }
            }
            else {
                MessageBox.Show("Unavailable remote audio out.");
            }
            BTN_START.Enabled = true;
            BTN_STOP.Enabled = false;
            CBX_DEVICES.Enabled = true;
            NUD_AUDIO_OUT.Enabled = true;
        }
        public void onPostWatchReceiveAudioCodecInfo(G2AUDIO_CODEC_INFO ci, int num)
        {
            if (this.InvokeRequired) {
                this.BeginInvoke((MethodInvoker)delegate() {
                    onPostWatchReceiveAudioCodecInfo(ci, num);
                });
                return;
            }
            if (_ci.Equals(ci) || !_capture.Capturing) {
                return;
            }

            _looper.suspend();
            while (_looper.is_suspending) {
                g2looper.sleep(1);
            }

            _capture.cleanup();
            _decoder.encoder_cleanup();
            _ci = ci;

            int selected = CBX_DEVICES.SelectedIndex;
            Guid guid = _capture.Devices[selected].DriverGuid;
            if (_capture.startup(guid, ref _ci) &&
                _decoder.encoder_startup(ref _ci)) {
                _looper.resume();
                return;
            }
            else {
                _capture.cleanup();
                _decoder.encoder_cleanup();
                MessageBox.Show("Failed to initialize capture device.");
            }

            BTN_START.Enabled = true;
            BTN_STOP.Enabled = false;
            CBX_DEVICES.Enabled = true;
            NUD_AUDIO_OUT.Enabled = true;
        }
        public bool validChannel(int channel)
        {
            return channel >= 0;
        }
        private g2watch _adaptor;
        private g2decoder_audio _decoder;
        private g2looper _looper;
        private int _channel;
        private int _num;
        private byte[] _encoded;
        private SoundCapture _capture;
        private bool _finalize;
        private G2AUDIO_CODEC_INFO _ci;
        private G2DEVICE_STATUS _status;
    }
}