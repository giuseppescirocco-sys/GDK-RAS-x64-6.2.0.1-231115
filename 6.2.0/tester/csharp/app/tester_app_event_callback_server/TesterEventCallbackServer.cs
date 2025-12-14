using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Globalization;
using System.Text;
using System.Windows.Forms;
using GDK;

namespace GDK_tester
{
    public partial class TesterEventCallbackServer : Form
    {
        public TesterEventCallbackServer()
        {
            InitializeComponent();

            _adaptor = new g2status();
            _adaptor.set_listener(this);
            _adaptor.startup(0, 64, 4);
        }

        private void onFormClosing(object sender, FormClosingEventArgs e)
        {
            if (_adaptor.callback_server_is_started())
            {
                _adaptor.callback_server_shutdown();
            }
            _adaptor.cleanup();
        }

        public void receiveCallbackEvent(ref G2EVENT_INFO ei)
        {
            if (this.InvokeRequired)
            {
                G2EVENT_INFO param = ei;
                this.BeginInvoke((MethodInvoker)delegate() { receiveCallbackEvent(ref param); });
                return;
            }

            string type = ei.string_event_type();
            string data = ei._event_ras._label;
            string time = ei._spot._time.to_string_date_time();
            string mac = ei._event_ras._site._mac.ToString();

            ListViewItem lvi = new ListViewItem(ei._event_ras._site._site);
            lvi.Tag = ei;
            lvi.SubItems.Add(type);
            lvi.SubItems.Add(data);
            lvi.SubItems.Add(time);
            lvi.SubItems.Add(mac);
            LSV_EVENT.Items.Insert(0, lvi);

            if (LSV_EVENT.Items.Count > 10000)
            {
                LSV_EVENT.Items.RemoveAt(LSV_EVENT.Items.Count - 1);
            }
        }

        private void onBtnStartup(object sender, EventArgs e)
        {
            if (_adaptor.callback_server_is_started())
            {
                _adaptor.callback_server_shutdown();
            }
            else
            {
                ushort port = 0;
                try
                {
                    port = ushort.Parse(CALLBACK_EDT_PORT.Text);
                }
                catch (Exception) { }

                if (port == 0)
                {
                    MessageBox.Show(this, "Callback Port is not valid.", "Callback Startup", MessageBoxButtons.OK, MessageBoxIcon.Error);
                    CALLBACK_EDT_PORT.Text = "";
                    return;
                }

                if (_adaptor.callback_server_startup(port) != true)
                {
                    MessageBox.Show(this, "Failed to startup callback server.", "Callback", MessageBoxButtons.OK, MessageBoxIcon.Error);
                }
            }

            if (_adaptor.callback_server_is_started())
            {
                CALLBACK_BTN_STARTUP.Text = "Shutdown";
                CALLBACK_EDT_PORT.Enabled = false;
                LSV_EVENT.ForeColor = SystemColors.WindowText;
            }
            else
            {
                CALLBACK_BTN_STARTUP.Text = "Startup";
                CALLBACK_EDT_PORT.Enabled = true;
                LSV_EVENT.ForeColor = Color.DimGray;
            }
        }

        private void onKeyPress(object sender, KeyPressEventArgs e)
        {
            NumberFormatInfo nfi = CultureInfo.CurrentCulture.NumberFormat;
            string sepDecimal = nfi.NumberDecimalSeparator;
            string sepGroup = nfi.NumberGroupSeparator;
            string sign = nfi.NegativeSign;
            if (sepGroup == ((char)160).ToString())
            {
                sepGroup = " ";
            }

            string keyInput = e.KeyChar.ToString();
            if (Char.IsDigit(e.KeyChar))
            {
                // digits are OK
            }
            else if (keyInput.Equals(sepDecimal) || keyInput.Equals(sepGroup) || keyInput.Equals(sign))
            {
                // decimal separator is OK
            }
            else if (e.KeyChar == '\b')
            {
                // backspace key is OK
            }
            else
            {
                // consume this invalid key and beep
                e.Handled = true;
            }
        }

        private void onLsvMouseDoubleClick(object sender, MouseEventArgs e)
        {
            G2EVENT_INFO info = (G2EVENT_INFO)LSV_EVENT.FocusedItem.Tag;
            string site = info._event_ras._site._site;
            string type = info.string_event_type();
            string data = info._event_ras._label;
            string time = info._spot._time.to_string_date_time();
            string mac = info._event_ras._site._mac.ToString();
            System.Diagnostics.Debug.WriteLine(string.Format("site: {0}, event type: {1}, data: {2}, time: {3}, mac: {4}", site, type, data, time, mac));
        }

        private g2status _adaptor;
    }
}