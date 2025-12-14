namespace GDK_tester
{
    partial class TesterEventCallbackServer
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
            this.GRP_CALLBACK = new System.Windows.Forms.GroupBox();
            this.CALLBACK_BTN_STARTUP = new System.Windows.Forms.Button();
            this.CALLBACK_STC_PORT = new System.Windows.Forms.Label();
            this.CALLBACK_EDT_PORT = new System.Windows.Forms.TextBox();
            this.LSV_EVENT = new System.Windows.Forms.ListView();
            this.LSV_EVENT_COL_SITE = new System.Windows.Forms.ColumnHeader();
            this.LSV_EVENT_COL_EVENT = new System.Windows.Forms.ColumnHeader();
            this.LSV_EVENT_COL_DATA = new System.Windows.Forms.ColumnHeader();
            this.LSV_EVENT_COL_TIME = new System.Windows.Forms.ColumnHeader();
            this.LSV_EVENT_COL_MAC = new System.Windows.Forms.ColumnHeader();
            this.PNL_EVENT = new System.Windows.Forms.Panel();
            this.GRP_CALLBACK.SuspendLayout();
            this.PNL_EVENT.SuspendLayout();
            this.SuspendLayout();
            //
            // GRP_CALLBACK
            //
            this.GRP_CALLBACK.Controls.Add(this.CALLBACK_BTN_STARTUP);
            this.GRP_CALLBACK.Controls.Add(this.CALLBACK_STC_PORT);
            this.GRP_CALLBACK.Controls.Add(this.CALLBACK_EDT_PORT);
            this.GRP_CALLBACK.Dock = System.Windows.Forms.DockStyle.Left;
            this.GRP_CALLBACK.Location = new System.Drawing.Point(5, 0);
            this.GRP_CALLBACK.Name = "GRP_CALLBACK";
            this.GRP_CALLBACK.Size = new System.Drawing.Size(142, 111);
            this.GRP_CALLBACK.TabIndex = 15;
            this.GRP_CALLBACK.TabStop = false;
            this.GRP_CALLBACK.Text = "Callback";
            //
            // CALLBACK_BTN_STARTUP
            //
            this.CALLBACK_BTN_STARTUP.Location = new System.Drawing.Point(49, 45);
            this.CALLBACK_BTN_STARTUP.Name = "CALLBACK_BTN_STARTUP";
            this.CALLBACK_BTN_STARTUP.Size = new System.Drawing.Size(80, 23);
            this.CALLBACK_BTN_STARTUP.TabIndex = 1;
            this.CALLBACK_BTN_STARTUP.Text = "Startup";
            this.CALLBACK_BTN_STARTUP.UseVisualStyleBackColor = true;
            this.CALLBACK_BTN_STARTUP.Click += new System.EventHandler(this.onBtnStartup);
            //
            // CALLBACK_STC_PORT
            //
            this.CALLBACK_STC_PORT.AutoSize = true;
            this.CALLBACK_STC_PORT.Location = new System.Drawing.Point(12, 22);
            this.CALLBACK_STC_PORT.Name = "CALLBACK_STC_PORT";
            this.CALLBACK_STC_PORT.Size = new System.Drawing.Size(35, 12);
            this.CALLBACK_STC_PORT.TabIndex = 2;
            this.CALLBACK_STC_PORT.Text = "Port :";
            this.CALLBACK_STC_PORT.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            //
            // CALLBACK_EDT_PORT
            //
            this.CALLBACK_EDT_PORT.Location = new System.Drawing.Point(49, 19);
            this.CALLBACK_EDT_PORT.MaxLength = 5;
            this.CALLBACK_EDT_PORT.Name = "CALLBACK_EDT_PORT";
            this.CALLBACK_EDT_PORT.Size = new System.Drawing.Size(80, 21);
            this.CALLBACK_EDT_PORT.TabIndex = 0;
            this.CALLBACK_EDT_PORT.Text = "8201";
            this.CALLBACK_EDT_PORT.KeyPress += new System.Windows.Forms.KeyPressEventHandler(this.onKeyPress);
            //
            // LSV_EVENT
            //
            this.LSV_EVENT.Columns.AddRange(new System.Windows.Forms.ColumnHeader[] {
            this.LSV_EVENT_COL_SITE,
            this.LSV_EVENT_COL_EVENT,
            this.LSV_EVENT_COL_DATA,
            this.LSV_EVENT_COL_TIME,
            this.LSV_EVENT_COL_MAC});
            this.LSV_EVENT.Dock = System.Windows.Forms.DockStyle.Fill;
            this.LSV_EVENT.ForeColor = System.Drawing.SystemColors.WindowText;
            this.LSV_EVENT.FullRowSelect = true;
            this.LSV_EVENT.GridLines = true;
            this.LSV_EVENT.HeaderStyle = System.Windows.Forms.ColumnHeaderStyle.Nonclickable;
            this.LSV_EVENT.HideSelection = false;
            this.LSV_EVENT.Location = new System.Drawing.Point(5, 5);
            this.LSV_EVENT.MultiSelect = false;
            this.LSV_EVENT.Name = "LSV_EVENT";
            this.LSV_EVENT.ShowItemToolTips = true;
            this.LSV_EVENT.Size = new System.Drawing.Size(537, 101);
            this.LSV_EVENT.TabIndex = 16;
            this.LSV_EVENT.UseCompatibleStateImageBehavior = false;
            this.LSV_EVENT.View = System.Windows.Forms.View.Details;
            this.LSV_EVENT.MouseDoubleClick += new System.Windows.Forms.MouseEventHandler(this.onLsvMouseDoubleClick);
            //
            // LSV_EVENT_COL_SITE
            //
            this.LSV_EVENT_COL_SITE.Text = "Site";
            this.LSV_EVENT_COL_SITE.Width = 120;
            //
            // LSV_EVENT_COL_EVENT
            //
            this.LSV_EVENT_COL_EVENT.Text = "Event";
            this.LSV_EVENT_COL_EVENT.Width = 120;
            //
            // LSV_EVENT_COL_DATA
            //
            this.LSV_EVENT_COL_DATA.Text = "Data";
            this.LSV_EVENT_COL_DATA.Width = 141;
            //
            // LSV_EVENT_COL_TIME
            //
            this.LSV_EVENT_COL_TIME.Text = "Time";
            this.LSV_EVENT_COL_TIME.Width = 130;
            //
            // LSV_EVENT_COL_MAC
            //
            this.LSV_EVENT_COL_MAC.Text = "Mac";
            this.LSV_EVENT_COL_MAC.Width = 130;
            //
            // PNL_EVENT
            //
            this.PNL_EVENT.Controls.Add(this.LSV_EVENT);
            this.PNL_EVENT.Dock = System.Windows.Forms.DockStyle.Fill;
            this.PNL_EVENT.Location = new System.Drawing.Point(147, 0);
            this.PNL_EVENT.Name = "PNL_EVENT";
            this.PNL_EVENT.Padding = new System.Windows.Forms.Padding(5);
            this.PNL_EVENT.Size = new System.Drawing.Size(547, 111);
            this.PNL_EVENT.TabIndex = 17;
            //
            // TesterEventCallbackServer
            //
            this.AutoScaleDimensions = new System.Drawing.SizeF(7F, 12F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(694, 111);
            this.Controls.Add(this.PNL_EVENT);
            this.Controls.Add(this.GRP_CALLBACK);
            this.MinimumSize = new System.Drawing.Size(710, 150);
            this.Name = "TesterEventCallbackServer";
            this.Padding = new System.Windows.Forms.Padding(5, 0, 0, 0);
            this.Text = "TesterEventCallbackServer";
            this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.onFormClosing);
            this.GRP_CALLBACK.ResumeLayout(false);
            this.GRP_CALLBACK.PerformLayout();
            this.PNL_EVENT.ResumeLayout(false);
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.GroupBox GRP_CALLBACK;
        private System.Windows.Forms.Button CALLBACK_BTN_STARTUP;
        private System.Windows.Forms.Label CALLBACK_STC_PORT;
        private System.Windows.Forms.TextBox CALLBACK_EDT_PORT;
        private System.Windows.Forms.ListView LSV_EVENT;
        private System.Windows.Forms.ColumnHeader LSV_EVENT_COL_SITE;
        private System.Windows.Forms.ColumnHeader LSV_EVENT_COL_EVENT;
        private System.Windows.Forms.ColumnHeader LSV_EVENT_COL_DATA;
        private System.Windows.Forms.ColumnHeader LSV_EVENT_COL_TIME;
        private System.Windows.Forms.ColumnHeader LSV_EVENT_COL_MAC;
        private System.Windows.Forms.Panel PNL_EVENT;

    }
}

