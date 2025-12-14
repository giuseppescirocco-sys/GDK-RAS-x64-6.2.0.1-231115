namespace GDK_tester
{
    partial class TesterAudioOut
    {
        /// <summary>
        /// Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        /// Clean up any resources being used.
        /// </summary>
        /// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null)) {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows Form Designer generated code

        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(TesterAudioOut));
            this.BTN_CONNECT = new System.Windows.Forms.Button();
            this.BTN_DISCONNECT = new System.Windows.Forms.Button();
            this.GRP_CONTROL_AUDIO = new System.Windows.Forms.GroupBox();
            this.NUD_AUDIO_OUT = new System.Windows.Forms.NumericUpDown();
            this.LB_AUDIOOUT = new System.Windows.Forms.Label();
            this.BTN_START = new System.Windows.Forms.Button();
            this.CBX_DEVICES = new System.Windows.Forms.ComboBox();
            this.BTN_STOP = new System.Windows.Forms.Button();
            this.GRP_CONTROL_AUDIO.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.NUD_AUDIO_OUT)).BeginInit();
            this.SuspendLayout();
            // 
            // BTN_CONNECT
            // 
            this.BTN_CONNECT.Location = new System.Drawing.Point(322, 19);
            this.BTN_CONNECT.Name = "BTN_CONNECT";
            this.BTN_CONNECT.Size = new System.Drawing.Size(91, 23);
            this.BTN_CONNECT.TabIndex = 2;
            this.BTN_CONNECT.Text = "Connect";
            this.BTN_CONNECT.UseVisualStyleBackColor = true;
            this.BTN_CONNECT.Click += new System.EventHandler(this.onBtnConnect);
            // 
            // BTN_DISCONNECT
            // 
            this.BTN_DISCONNECT.Enabled = false;
            this.BTN_DISCONNECT.Location = new System.Drawing.Point(322, 48);
            this.BTN_DISCONNECT.Name = "BTN_DISCONNECT";
            this.BTN_DISCONNECT.Size = new System.Drawing.Size(91, 23);
            this.BTN_DISCONNECT.TabIndex = 3;
            this.BTN_DISCONNECT.Text = "Disconnect";
            this.BTN_DISCONNECT.UseVisualStyleBackColor = true;
            this.BTN_DISCONNECT.Click += new System.EventHandler(this.onBtnDisconnect);
            // 
            // GRP_CONTROL_AUDIO
            // 
            this.GRP_CONTROL_AUDIO.Controls.Add(this.NUD_AUDIO_OUT);
            this.GRP_CONTROL_AUDIO.Controls.Add(this.LB_AUDIOOUT);
            this.GRP_CONTROL_AUDIO.Controls.Add(this.BTN_START);
            this.GRP_CONTROL_AUDIO.Controls.Add(this.CBX_DEVICES);
            this.GRP_CONTROL_AUDIO.Controls.Add(this.BTN_STOP);
            this.GRP_CONTROL_AUDIO.Location = new System.Drawing.Point(12, 12);
            this.GRP_CONTROL_AUDIO.Name = "GRP_CONTROL_AUDIO";
            this.GRP_CONTROL_AUDIO.Size = new System.Drawing.Size(304, 81);
            this.GRP_CONTROL_AUDIO.TabIndex = 10;
            this.GRP_CONTROL_AUDIO.TabStop = false;
            this.GRP_CONTROL_AUDIO.Text = "Audio";
            // 
            // NUD_AUDIO_OUT
            // 
            this.NUD_AUDIO_OUT.Location = new System.Drawing.Point(95, 48);
            this.NUD_AUDIO_OUT.Maximum = new decimal(new int[] {
            1,
            0,
            0,
            0});
            this.NUD_AUDIO_OUT.Minimum = new decimal(new int[] {
            1,
            0,
            0,
            0});
            this.NUD_AUDIO_OUT.Name = "NUD_AUDIO_OUT";
            this.NUD_AUDIO_OUT.Size = new System.Drawing.Size(39, 20);
            this.NUD_AUDIO_OUT.TabIndex = 13;
            this.NUD_AUDIO_OUT.TextAlign = System.Windows.Forms.HorizontalAlignment.Right;
            this.NUD_AUDIO_OUT.Value = new decimal(new int[] {
            1,
            0,
            0,
            0});
            // 
            // LB_AUDIOOUT
            // 
            this.LB_AUDIOOUT.AutoSize = true;
            this.LB_AUDIOOUT.Location = new System.Drawing.Point(12, 52);
            this.LB_AUDIOOUT.Name = "LB_AUDIOOUT";
            this.LB_AUDIOOUT.Size = new System.Drawing.Size(83, 13);
            this.LB_AUDIOOUT.TabIndex = 14;
            this.LB_AUDIOOUT.Text = "Device Number:";
            // 
            // BTN_START
            // 
            this.BTN_START.Location = new System.Drawing.Point(140, 47);
            this.BTN_START.Name = "BTN_START";
            this.BTN_START.Size = new System.Drawing.Size(75, 23);
            this.BTN_START.TabIndex = 11;
            this.BTN_START.Text = "Start";
            this.BTN_START.UseVisualStyleBackColor = true;
            this.BTN_START.Click += new System.EventHandler(this.onBtnStart);
            // 
            // CBX_DEVICES
            // 
            this.CBX_DEVICES.DropDownStyle = System.Windows.Forms.ComboBoxStyle.DropDownList;
            this.CBX_DEVICES.FormattingEnabled = true;
            this.CBX_DEVICES.Location = new System.Drawing.Point(6, 20);
            this.CBX_DEVICES.Name = "CBX_DEVICES";
            this.CBX_DEVICES.Size = new System.Drawing.Size(289, 21);
            this.CBX_DEVICES.TabIndex = 0;
            // 
            // BTN_STOP
            // 
            this.BTN_STOP.Enabled = false;
            this.BTN_STOP.Location = new System.Drawing.Point(221, 47);
            this.BTN_STOP.Name = "BTN_STOP";
            this.BTN_STOP.Size = new System.Drawing.Size(75, 23);
            this.BTN_STOP.TabIndex = 12;
            this.BTN_STOP.Text = "Stop";
            this.BTN_STOP.UseVisualStyleBackColor = true;
            this.BTN_STOP.Click += new System.EventHandler(this.onBtnStop);
            // 
            // TesterAudioOut
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(425, 102);
            this.Controls.Add(this.GRP_CONTROL_AUDIO);
            this.Controls.Add(this.BTN_CONNECT);
            this.Controls.Add(this.BTN_DISCONNECT);
            this.Font = new System.Drawing.Font("Tahoma", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(0)));
            this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedDialog;
            this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
            this.MaximizeBox = false;
            this.Name = "TesterAudioOut";
            this.SizeGripStyle = System.Windows.Forms.SizeGripStyle.Hide;
            this.Text = "tester_app_audio_stream_sender";
            this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.on_form_closing);
            this.GRP_CONTROL_AUDIO.ResumeLayout(false);
            this.GRP_CONTROL_AUDIO.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.NUD_AUDIO_OUT)).EndInit();
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.Button BTN_CONNECT;
        private System.Windows.Forms.Button BTN_DISCONNECT;
        private System.Windows.Forms.GroupBox GRP_CONTROL_AUDIO;
        private System.Windows.Forms.Button BTN_START;
        private System.Windows.Forms.ComboBox CBX_DEVICES;
        private System.Windows.Forms.Button BTN_STOP;
        private System.Windows.Forms.NumericUpDown NUD_AUDIO_OUT;
        private System.Windows.Forms.Label LB_AUDIOOUT;
    }
}

