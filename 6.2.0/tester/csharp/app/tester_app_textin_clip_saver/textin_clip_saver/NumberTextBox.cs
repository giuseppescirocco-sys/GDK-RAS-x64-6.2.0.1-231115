using System;
using System.Collections.Generic;
using System.Windows.Forms;

namespace System.Windows.Forms
{
    public class NumberTextBox : TextBox
    {
        public NumberTextBox()
            : this(0, Int32.MaxValue)
        {
        }
        public NumberTextBox(int min, int max)
            : base()
        {
            if ((min > max) || min < 0 || max < 0) {
                throw new Exception("Minimum and maximum values are not supported");
            }
            _min = min;
            _max = max;
        }
        protected override void OnKeyPress(KeyPressEventArgs e)
        {
            int num;
            if (Int32.TryParse(this.Text, out num) && num >= _min && num <= _max) {
                _previous = this.Text;
            }
            e.Handled = !char.IsDigit(e.KeyChar) && !char.IsControl(e.KeyChar);
        }

        protected override void OnTextChanged(EventArgs e)
        {
            if (this.Text == string.Empty) {
                return;
            }
            int num;
            if (Int32.TryParse(this.Text, out num)) {
                if (num > _max) {
                    this.Text = _previous;
                    this.Select(this.Text.Length, 0);
                }
            }
            else {
                this.Text = _previous;
                this.Select(this.Text.Length, 0);
            }
        }
        protected override void OnLeave(EventArgs e)
        {
            int num;
            if (!Int32.TryParse(this.Text, out num) || num < _min || num > _max) {
                this.Text = _previous;
                this.Select(this.Text.Length, 0);
            }
        }
        public int Min { get { return _min; } set { _min = value; } }
        public int Max { get { return _max; } set { _max = value; } }
        private string _previous;
        private int _min;
        private int _max;
    }
}