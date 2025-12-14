using System;
using System.Collections.Generic;
using System.Windows.Forms;
using GDK;

namespace GDK_tester
{
    static class Program
    {
        [STAThread]
        static void Main()
        {
            g2main.app_initialize(G2LANGUAGE.ID.ENGLISH);
            g2main.options_si_fns_live_audio_out_send_audio_data(true);
            Application.EnableVisualStyles();
            Application.SetCompatibleTextRenderingDefault(false);
            Application.Run(new TesterAudioOut());
            g2main.app_finalize();
        }
    }
}