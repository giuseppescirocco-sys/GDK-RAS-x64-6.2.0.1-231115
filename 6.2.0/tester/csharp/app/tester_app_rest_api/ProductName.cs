using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Text;
using System.Windows.Forms;

namespace GDK_tester
{
    public partial class ProductName : Form
    {
        public ProductName()
        {
            InitializeComponent();
        }
        private void onBtnOk(object sender, EventArgs e)
        {
            _name = TB_PRODUCT.Text.Trim();
            DialogResult = DialogResult.OK;
            Close();
        }
        public string name { get { return _name; } }
        private string _name = "";
    }
}