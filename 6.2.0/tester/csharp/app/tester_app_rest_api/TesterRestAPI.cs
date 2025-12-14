using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Text;
using System.Windows.Forms;
using GDK;

namespace GDK_tester
{
    public partial class TesterRestAPI : Form
    {
        public TesterRestAPI()
        {
            InitializeComponent();

            ProductName dlg = new ProductName();
            dlg.ShowDialog();
            if (dlg.name.Length > 0)
            {
                g2main.set_client_product_info(dlg.name);
                this.Text += string.Format(" - {0}", dlg.name);
            }
            foreach (string name in Enum.GetNames(typeof(G2REST_API_REQUEST.METHOD)))
            {
                CB_METHOD.Items.Add(name);
            }
            CB_METHOD.SelectedIndex = 0;

            _adaptor = new g2watch();
            _adaptor.set_listener(this);
            _adaptor.startup(2, 60000, Handle);
        }
        private void onFormClosing(object sender, FormClosingEventArgs e)
        {
            _finalize = true;
            if (_adaptor.is_disconnectable(_channel)) {
                _adaptor.disconnect(_channel);

                while (validChannel(_channel)) {
                    g2looper.sleep(10);
                }
            }
            _adaptor.cleanup();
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
        private void onBtnRequest(object sender, EventArgs e)
        {
            string method = CB_METHOD.SelectedItem as string;
            string uri = TB_URI.Text;
            Dictionary<string, string> headers = new Dictionary<string, string>();
            foreach (string token in TB_HEADERS.Text.Split(Environment.NewLine.ToCharArray(), StringSplitOptions.RemoveEmptyEntries))
            {
                token.Trim();
                if (token.Length > 0)
                {
                    string[] sub = token.Split(new char[]{':'}, StringSplitOptions.RemoveEmptyEntries);
                    if (sub.Length == 2)
                    {
                        string key = sub[0].Trim();
                        string value = sub[1].Trim();
                        if (key.Length > 0)
                        {
                            headers[key] = value;
                        }
                    }
                }
            }
            byte[] body = Encoding.Default.GetBytes(TB_BODY.Text);

            G2REST_API_REQUEST req = new G2REST_API_REQUEST();
            req._method = method;
            req._uri = uri;
            req._headers = headers;
            req._body = body;

            _adaptor.request_rest_api(_channel, req);
        }
        public void onPostWatchConnected()
        {
            if (this.InvokeRequired) {
                this.BeginInvoke((MethodInvoker)delegate() {
                    onPostWatchConnected();
                });
                return;
            }
            GB_REST_API.Enabled = true;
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
                BTN_CONNECT.Enabled = true;
                BTN_DISCONNECT.Enabled = false;
                GB_REST_API.Enabled = false;

                string reasonStr = g2foundation.get_string_disconnect_reason(reason);
                MessageBox.Show(string.Format("{0} ({1})", reasonStr, (int)reason));
            }
        }
        public void onPostWatchReceiveRestAPI(G2REST_API_RESPONSE resp)
        {
            if (this.InvokeRequired) {
                this.BeginInvoke((MethodInvoker)delegate() {
                    onPostWatchReceiveRestAPI(resp);
                });
                return;
            }
            StringBuilder sb = new StringBuilder();
            sb.AppendLine(" * Status");
            sb.AppendLine(resp._status);
            sb.AppendLine("");
            sb.AppendLine(" * Headers");
            foreach (KeyValuePair<string, string> pair in resp._headers)
            {
                sb.AppendLine(string.Format("{0} : {1}", pair.Key, pair.Value));
            }
            sb.AppendLine("");
            sb.AppendLine(" * Body");
            sb.AppendLine(Encoding.Default.GetString(resp._body));
            MessageBox.Show(sb.ToString(), "G2REST_API_RESPONSE");
        }
        public bool validChannel(int channel)
        {
            return channel >= 0;
        }
        private g2watch _adaptor;
        private int _channel;
        private bool _finalize;
    }
}