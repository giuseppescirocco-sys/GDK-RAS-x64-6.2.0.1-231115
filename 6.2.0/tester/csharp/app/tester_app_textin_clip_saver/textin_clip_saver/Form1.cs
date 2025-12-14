using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.IO;
using System.Text;
using System.Windows.Forms;
using System.Diagnostics;
using System.Threading;
using System.Net;

namespace textin_clip_saver
{
    public partial class Form1 : Form
    {
        enum ERROR_STATUS
        {
            SAVE_CLIPCOPY = -9,
            REQUEST_CLIPCOPY = -8,
            STOP_TEXTIN = -7,
            EMPTY_TEXTIN = -6,
            SEARCH_TEXTIN = -5,
            CONNECT_FAILED = -4,
            INVALID_FILENAME = -3,
            INVALID_KEYWORD = -2,
            UNKNOWN = -1,
            SUCCESS = 0,
        };
        public Form1()
        {
            InitializeComponent();
            DateTime now = DateTime.Now;
            DT_BEGIN.Value = now.AddHours(-1);
            DT_END.Value = now;
#if DEBUG
            TB_ADDR_1_1.Text = "10";
            TB_ADDR_1_2.Text = "0";
            TB_ADDR_1_3.Text = "127";
            TB_ADDR_1_4.Text = "130";
            NUD_PORT.Value = 10019;
            CB_UNITY.Checked = false;
            TB_SEARCH.Text = "~";
#endif
        }
        private void CB_SCOPE_CheckedChanged(object sender, EventArgs e)
        {
            bool check = CB_SCOPE.Checked;
            TB_ADDR_2_1.Enabled = check;
            TB_ADDR_2_2.Enabled = check;
            TB_ADDR_2_3.Enabled = check;
            TB_ADDR_2_4.Enabled = check;
            if (check) {
                TB_ADDR_2_1.Text = TB_ADDR_1_1.Text;
                TB_ADDR_2_2.Text = TB_ADDR_1_2.Text;
                TB_ADDR_2_3.Text = TB_ADDR_1_3.Text;
                TB_ADDR_2_4.Text = TB_ADDR_1_4.Text;
                TB_ADDR_2_4.Min = Convert.ToInt32(TB_ADDR_1_4.Text);
            }
            else {
                TB_ADDR_2_1.Text = "";
                TB_ADDR_2_2.Text = "";
                TB_ADDR_2_3.Text = "";
                TB_ADDR_2_4.Text = "";
            }
        }
        private void BTN_SAVE_Click(object sender, EventArgs e)
        {
            GB_OPT.Enabled = false;
            BTN_SAVE.Enabled = false;
            try {
                if (File.Exists(_filename) != true) {
                    throw new Exception(string.Format("저장 프로그램을 찾을 수 없습니다. ({0})", _filename));
                }
                if (DT_BEGIN.Value >= DT_END.Value) {
                    throw new Exception("잘못된 시간을 입력하였습니다.");
                }
                int port = (int)NUD_PORT.Value;
                string user = TB_USER.Text.Trim();
                string password = TB_PASSWORD.Text.Trim();
                bool unity = CB_UNITY.Checked;
                int camera = (int)NUD_CAMERA.Value - 1;
                int textin = (int)NUD_TEXTIN.Value - 1;
                int count = (int)NUD_COUNT.Value;
                string prefix = TB_PREFIX.Text.Trim();
                string search = TB_SEARCH.Text.Trim();
                string from = DT_BEGIN.Value.ToString("yyyy-MM-dd HH:mm:ss");
                string to = DT_END.Value.ToString("yyyy-MM-dd HH:mm:ss");
                bool debug = CB_DEBUG.Checked;
                if (user.Length == 0) {
                    throw new Exception("잘못된 사용자 계정을 입력하였습니다.");
                }
                if (search.Length == 0) {
                    throw new Exception("잘못된 검색어를 입력하였습니다.");
                }
                _cancel = false;
                BTN_CANCEL.Enabled = true;
                int a = Convert.ToInt32(TB_ADDR_1_4.Text);
                int b = CB_SCOPE.Checked ? Convert.ToInt32(TB_ADDR_2_4.Text) : a;
                for (int i = a; i <= b && _cancel != true; ++i) {
                    string address = string.Format("{0}.{1}.{2}.{3}", TB_ADDR_1_1.Text, TB_ADDR_1_2.Text, TB_ADDR_1_3.Text, i);
                    string arguments = string.Format("--address \"{0}:{1}\" --user \"{2}\" --password \"{3}\" --camera {4} --textin {5} --unity {6} --filename \"{7}\"  --keyword \"{8}\" --count {9} --begin \"{10}\" --end \"{11}\"",
                                       address, port, user, password, camera, textin, unity ? "true" : "false", prefix, search, count, from, to);
                    if (debug) {
                        arguments += string.Format(" --verbose");
                    }
                    ProcessStartInfo psi = new ProcessStartInfo(_filename, arguments);
                    psi.UseShellExecute = debug;
                    psi.CreateNoWindow = true;
                    Process ps = Process.Start(psi);
                    using (Graphics g = PIC_SPIN.CreateGraphics()) {
                        SpinCircle sp = new SpinCircle();
                        sp.create(Color.FromArgb(128, 128, 255), new PointF(PIC_SPIN.Width / 2, PIC_SPIN.Height / 2));
                        DateTime begin = DateTime.Now;
                        while (ps.HasExited != true) {
                            Application.DoEvents();
                            if (_cancel) {
                                ps.Kill();
                            }
                            else {
                                DateTime time = DateTime.Now;
                                if (begin.Second != time.Second) {
                                    begin = time;
                                    g.Clear(PIC_SPIN.BackColor);
                                    sp.update();
                                    sp.render(g);
                                }
                                else {
                                    Thread.Sleep(1);
                                }
                                ps.Refresh();
                            }
                        }
                        sp.cleanup();
                        g.Clear(PIC_SPIN.BackColor);
                    }
                    MessageBox.Show(string.Format("{0} : {1}", address, _cancel ? "취소" : ((ERROR_STATUS)ps.ExitCode).ToString()));
                }
            }
            catch (Exception ex) {
                MessageBox.Show(ex.Message);
            }
            BTN_SAVE.Enabled = true;
            BTN_CANCEL.Enabled = false;
            GB_OPT.Enabled = true;
        }
        private void BTN_CANCEL_Click(object sender, EventArgs e)
        {
            _cancel = true;
        }
        private string _filename = "tester_cpp_app_g2_search_textin_clip_saver.exe";
        private bool _cancel = false;
    }
}