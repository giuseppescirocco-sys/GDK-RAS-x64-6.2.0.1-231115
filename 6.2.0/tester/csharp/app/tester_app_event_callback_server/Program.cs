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
            Application.EnableVisualStyles();
            Application.SetCompatibleTextRenderingDefault(false);
            Application.Run(new TesterEventCallbackServer());
            g2main.app_finalize();
        }
    }
}