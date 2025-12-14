namespace GDK_tester
{
    partial class TesterRestAPI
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
            this.BTN_CONNECT = new System.Windows.Forms.Button();
            this.BTN_DISCONNECT = new System.Windows.Forms.Button();
            this.BTN_REQUEST = new System.Windows.Forms.Button();
            this.TB_URI = new System.Windows.Forms.TextBox();
            this.TB_HEADERS = new System.Windows.Forms.TextBox();
            this.TB_BODY = new System.Windows.Forms.TextBox();
            this.LB_METHOD = new System.Windows.Forms.Label();
            this.LB_URI = new System.Windows.Forms.Label();
            this.CB_METHOD = new System.Windows.Forms.ComboBox();
            this.LB_HEADERS = new System.Windows.Forms.Label();
            this.LB_BODY = new System.Windows.Forms.Label();
            this.GB_REST_API = new System.Windows.Forms.GroupBox();
            this.GB_REST_API.SuspendLayout();
            this.SuspendLayout();
            //
            // BTN_CONNECT
            //
            this.BTN_CONNECT.Location = new System.Drawing.Point(431, 18);
            this.BTN_CONNECT.Name = "BTN_CONNECT";
            this.BTN_CONNECT.Size = new System.Drawing.Size(91, 23);
            this.BTN_CONNECT.TabIndex = 4;
            this.BTN_CONNECT.Text = "Connect";
            this.BTN_CONNECT.UseVisualStyleBackColor = true;
            this.BTN_CONNECT.Click += new System.EventHandler(this.onBtnConnect);
            //
            // BTN_DISCONNECT
            //
            this.BTN_DISCONNECT.Enabled = false;
            this.BTN_DISCONNECT.Location = new System.Drawing.Point(431, 45);
            this.BTN_DISCONNECT.Name = "BTN_DISCONNECT";
            this.BTN_DISCONNECT.Size = new System.Drawing.Size(91, 23);
            this.BTN_DISCONNECT.TabIndex = 5;
            this.BTN_DISCONNECT.Text = "Disconnect";
            this.BTN_DISCONNECT.UseVisualStyleBackColor = true;
            this.BTN_DISCONNECT.Click += new System.EventHandler(this.onBtnDisconnect);
            //
            // BTN_REQUEST
            //
            this.BTN_REQUEST.Location = new System.Drawing.Point(315, 40);
            this.BTN_REQUEST.Name = "BTN_REQUEST";
            this.BTN_REQUEST.Size = new System.Drawing.Size(91, 23);
            this.BTN_REQUEST.TabIndex = 6;
            this.BTN_REQUEST.Text = "Request";
            this.BTN_REQUEST.UseVisualStyleBackColor = true;
            this.BTN_REQUEST.Click += new System.EventHandler(this.onBtnRequest);
            //
            // TB_URI
            //
            this.TB_URI.Location = new System.Drawing.Point(8, 87);
            this.TB_URI.Name = "TB_URI";
            this.TB_URI.Size = new System.Drawing.Size(398, 21);
            this.TB_URI.TabIndex = 7;
            //
            // TB_HEADERS
            //
            this.TB_HEADERS.Location = new System.Drawing.Point(8, 131);
            this.TB_HEADERS.Multiline = true;
            this.TB_HEADERS.Name = "TB_HEADERS";
            this.TB_HEADERS.Size = new System.Drawing.Size(398, 175);
            this.TB_HEADERS.TabIndex = 8;
            //
            // TB_BODY
            //
            this.TB_BODY.Location = new System.Drawing.Point(8, 329);
            this.TB_BODY.Multiline = true;
            this.TB_BODY.Name = "TB_BODY";
            this.TB_BODY.Size = new System.Drawing.Size(398, 198);
            this.TB_BODY.TabIndex = 9;
            //
            // LB_METHOD
            //
            this.LB_METHOD.AutoSize = true;
            this.LB_METHOD.Location = new System.Drawing.Point(6, 27);
            this.LB_METHOD.Name = "LB_METHOD";
            this.LB_METHOD.Size = new System.Drawing.Size(47, 12);
            this.LB_METHOD.TabIndex = 10;
            this.LB_METHOD.Text = "Method";
            //
            // LB_URI
            //
            this.LB_URI.AutoSize = true;
            this.LB_URI.Location = new System.Drawing.Point(6, 72);
            this.LB_URI.Name = "LB_URI";
            this.LB_URI.Size = new System.Drawing.Size(24, 12);
            this.LB_URI.TabIndex = 11;
            this.LB_URI.Text = "URI";
            //
            // CB_METHOD
            //
            this.CB_METHOD.DropDownStyle = System.Windows.Forms.ComboBoxStyle.DropDownList;
            this.CB_METHOD.FormattingEnabled = true;
            this.CB_METHOD.Location = new System.Drawing.Point(8, 42);
            this.CB_METHOD.Name = "CB_METHOD";
            this.CB_METHOD.Size = new System.Drawing.Size(301, 20);
            this.CB_METHOD.TabIndex = 12;
            //
            // LB_HEADERS
            //
            this.LB_HEADERS.AutoSize = true;
            this.LB_HEADERS.Location = new System.Drawing.Point(6, 116);
            this.LB_HEADERS.Name = "LB_HEADERS";
            this.LB_HEADERS.Size = new System.Drawing.Size(52, 12);
            this.LB_HEADERS.TabIndex = 13;
            this.LB_HEADERS.Text = "Headers";
            //
            // LB_BODY
            //
            this.LB_BODY.AutoSize = true;
            this.LB_BODY.Location = new System.Drawing.Point(6, 314);
            this.LB_BODY.Name = "LB_BODY";
            this.LB_BODY.Size = new System.Drawing.Size(34, 12);
            this.LB_BODY.TabIndex = 14;
            this.LB_BODY.Text = "Body";
            //
            // GB_REST_API
            //
            this.GB_REST_API.Controls.Add(this.LB_URI);
            this.GB_REST_API.Controls.Add(this.LB_BODY);
            this.GB_REST_API.Controls.Add(this.BTN_REQUEST);
            this.GB_REST_API.Controls.Add(this.LB_HEADERS);
            this.GB_REST_API.Controls.Add(this.LB_METHOD);
            this.GB_REST_API.Controls.Add(this.TB_URI);
            this.GB_REST_API.Controls.Add(this.CB_METHOD);
            this.GB_REST_API.Controls.Add(this.TB_HEADERS);
            this.GB_REST_API.Controls.Add(this.TB_BODY);
            this.GB_REST_API.Location = new System.Drawing.Point(12, 12);
            this.GB_REST_API.Name = "GB_REST_API";
            this.GB_REST_API.Size = new System.Drawing.Size(412, 538);
            this.GB_REST_API.TabIndex = 15;
            this.GB_REST_API.TabStop = false;
            this.GB_REST_API.Text = "REST API Request";
            this.GB_REST_API.Enabled = false;
            //
            // TesterRestAPI
            //
            this.AutoScaleDimensions = new System.Drawing.SizeF(7F, 12F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(528, 559);
            this.Controls.Add(this.GB_REST_API);
            this.Controls.Add(this.BTN_CONNECT);
            this.Controls.Add(this.BTN_DISCONNECT);
            this.Name = "TesterRestAPI";
            this.Text = "tester_app_rest_api";
            this.FormClosing += new System.Windows.Forms.FormClosingEventHandler(this.onFormClosing);
            this.GB_REST_API.ResumeLayout(false);
            this.GB_REST_API.PerformLayout();
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.Button BTN_CONNECT;
        private System.Windows.Forms.Button BTN_DISCONNECT;
        private System.Windows.Forms.Button BTN_REQUEST;
        private System.Windows.Forms.TextBox TB_URI;
        private System.Windows.Forms.TextBox TB_HEADERS;
        private System.Windows.Forms.TextBox TB_BODY;
        private System.Windows.Forms.Label LB_METHOD;
        private System.Windows.Forms.Label LB_URI;
        private System.Windows.Forms.ComboBox CB_METHOD;
        private System.Windows.Forms.Label LB_HEADERS;
        private System.Windows.Forms.Label LB_BODY;
        private System.Windows.Forms.GroupBox GB_REST_API;
    }
}

