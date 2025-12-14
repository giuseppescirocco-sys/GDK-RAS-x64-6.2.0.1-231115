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
    public partial class form_gps_data_search : Form
    {
        public enum TYPE { GPS = 0, GPVNT, PAVTA }

        public form_gps_data_search(G2SEARCH_G2_GPS_DATA_SEARCH_OPTIONS options)
        {
            InitializeComponent();

            _options = options;

            imp_set_device();
        }
        public void set_time_range(G2TIME from, G2TIME to)
        {
            _range_from = from;
            _range_to = to;
        }
        public void load()
        {
            imp_load();

            if (CHK_FIRST.Checked &&
                CHK_LAST.Checked)
            {
                if (_range_from.valid &&
                    _range_to.valid)
                {
                    DTP_FROM.Value = _range_from;
                    DTP_TO.Value = _range_to;
                }
            }
        }

        protected void imp_load()
        {
            G2SCOPE scope = _options._scope;
            g2channel_set channels_camera = _options._channels;

            if (scope._begin._time.valid) DTP_FROM.Value = scope._begin._time;
            if (scope._end._time.valid) DTP_TO.Value = scope._end._time;

            CHK_FIRST.Checked = (scope._begin._time.valid != true);
            DTP_FROM.Enabled = CHK_FIRST.Checked != true;
            CHK_LAST.Checked = (scope._end._time.valid != true);
            DTP_TO.Enabled = CHK_LAST.Checked != true;

            CHK_CHECK_TIME_OVERLAP.Checked = _options._check_time_overlap;
            CHK_CHECK_WHOLE_FRAEM_SCOPE.Checked = _options._check_whole_frame_scope;

            foreach (TreeNode root in TRV_DEVICES.Nodes)
            {
                bool check_all = true;
                foreach (TreeNode node in root.Nodes)
                {
                    int i = (int)node.Tag;
                    node.Checked = channels_camera.contains(i);
                    if (node.Checked != true)
                    {
                        check_all = false;
                    }
                }
                root.Checked = check_all;
            }
        }
        protected bool imp_save()
        {
            G2SCOPE scope;
            if (imp_get_time_range(out scope) != true)
            {
                MessageBox.Show(this, "Invalid recording range", "Gps Data Search", MessageBoxButtons.OK, MessageBoxIcon.Information);
                return false;
            }

            g2channel_set channels_camera = new g2channel_set();

            foreach (TreeNode root in TRV_DEVICES.Nodes)
            {
                foreach (TreeNode node in root.Nodes)
                {
                    if (node.Checked) channels_camera.insert((int)node.Tag);
                }
            }

            if (channels_camera.empty())
            {
                MessageBox.Show(this, "Please select anpr search items.", "Gps Data Search", MessageBoxButtons.OK, MessageBoxIcon.Information);
                return false;
            }


            _options._channels = channels_camera;
            _options._scope = scope;
            _options._check_time_overlap = CHK_CHECK_TIME_OVERLAP.Checked;
            _options._check_whole_frame_scope = CHK_CHECK_WHOLE_FRAEM_SCOPE.Checked;

            return true;
        }

        protected void imp_set_device()
        {
            TRV_DEVICES.Nodes.Clear();
            TRV_DEVICES.AfterCheck += new TreeViewEventHandler(on_tree_device_after_check);

            TreeNode node = new TreeNode("Gps Data");
            foreach (int i in Enum.GetValues(typeof(TYPE)))
            {
                node.Nodes.Add(Enum.GetName(typeof(TYPE), i)).Tag = i;
            }
            node.ExpandAll();
            TRV_DEVICES.Nodes.Add(node);
        }
        protected bool imp_get_time_range(out G2SCOPE scope)
        {
            scope = new G2SCOPE();

            if (CHK_FIRST.Checked) scope._begin._time.reset();
            else scope._begin._time = DTP_FROM.Value;
            if (CHK_LAST.Checked) scope._end._time.reset();
            else scope._end._time = DTP_TO.Value;

            return (scope._begin._time.valid && scope._end._time.valid &&
                   (scope._begin._time >= scope._end._time)) ? false : true;
        }

        private void on_chk_first(object sender, EventArgs e)
        {
            bool enable = (CHK_FIRST.Checked != true);
            DTP_FROM.Enabled = enable;
        }
        private void on_chk_last(object sender, EventArgs e)
        {
            bool enable = (CHK_LAST.Checked != true);
            DTP_TO.Enabled = enable;
        }
        private void on_dtp_mouse_wheel(object sender, MouseEventArgs e)
        {
            SendKeys.Send(e.Delta > 0 ? "{UP}" : "{DOWN}");
        }
        private void on_tree_device_after_check(object sender, TreeViewEventArgs e)
        {
            if (e.Action != TreeViewAction.Unknown)
            {
                if (e.Node.Nodes.Count > 0)
                {
                    foreach (TreeNode node in e.Node.Nodes)
                    {
                        node.Checked = e.Node.Checked;
                    }
                }
            }
        }
        private void on_btn_OK(object sender, EventArgs e)
        {
            if (imp_save())
            {
                this.DialogResult = DialogResult.OK;
                this.Close();
            }
        }

        private G2TIME _range_from;
        private G2TIME _range_to;
        public G2SEARCH_G2_GPS_DATA_SEARCH_OPTIONS _options;
    }
}
