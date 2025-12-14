namespace GDK_tester
{
    partial class form_anpr_search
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
            if (disposing && (components != null))
            {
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
            System.Windows.Forms.TreeNode treeNode = new System.Windows.Forms.TreeNode("Root Device");
            this.STC_FROM = new System.Windows.Forms.Label();
            this.STC_TO = new System.Windows.Forms.Label();
            this.CHK_FIRST = new System.Windows.Forms.CheckBox();
            this.CHK_LAST = new System.Windows.Forms.CheckBox();
            this.DTP_FROM = new System.Windows.Forms.DateTimePicker();
            this.DTP_TO = new System.Windows.Forms.DateTimePicker();
            this.TRV_DEVICES = new System.Windows.Forms.TreeView();
            this.BTN_OK = new System.Windows.Forms.Button();
            this.BTN_CANCEL = new System.Windows.Forms.Button();
            this.CHK_CHECK_TIME_OVERLAP = new System.Windows.Forms.CheckBox();
            this.CHK_CHECK_WHOLE_FRAEM_SCOPE = new System.Windows.Forms.CheckBox();
            this.EDT_PLATE_NUMBER = new System.Windows.Forms.TextBox();
            this.STC_PLATE_NUMBER = new System.Windows.Forms.Label();
            this.SuspendLayout();
            // 
            // STC_FROM
            // 
            this.STC_FROM.Location = new System.Drawing.Point(12, 11);
            this.STC_FROM.Name = "STC_FROM";
            this.STC_FROM.Size = new System.Drawing.Size(55, 17);
            this.STC_FROM.TabIndex = 16;
            this.STC_FROM.Text = "From :";
            this.STC_FROM.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // STC_TO
            // 
            this.STC_TO.Location = new System.Drawing.Point(12, 34);
            this.STC_TO.Name = "STC_TO";
            this.STC_TO.Size = new System.Drawing.Size(55, 17);
            this.STC_TO.TabIndex = 17;
            this.STC_TO.Text = "To :";
            this.STC_TO.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // CHK_FIRST
            // 
            this.CHK_FIRST.AutoSize = true;
            this.CHK_FIRST.Location = new System.Drawing.Point(73, 12);
            this.CHK_FIRST.Name = "CHK_FIRST";
            this.CHK_FIRST.Size = new System.Drawing.Size(47, 17);
            this.CHK_FIRST.TabIndex = 0;
            this.CHK_FIRST.Text = "First";
            this.CHK_FIRST.UseVisualStyleBackColor = true;
            this.CHK_FIRST.CheckedChanged += new System.EventHandler(this.on_chk_first);
            // 
            // CHK_LAST
            // 
            this.CHK_LAST.AutoSize = true;
            this.CHK_LAST.Location = new System.Drawing.Point(73, 35);
            this.CHK_LAST.Name = "CHK_LAST";
            this.CHK_LAST.Size = new System.Drawing.Size(46, 17);
            this.CHK_LAST.TabIndex = 1;
            this.CHK_LAST.Text = "Last";
            this.CHK_LAST.UseVisualStyleBackColor = true;
            this.CHK_LAST.CheckedChanged += new System.EventHandler(this.on_chk_last);
            // 
            // DTP_FROM
            // 
            this.DTP_FROM.CustomFormat = " yyyy-MM-dd HH:mm:ss";
            this.DTP_FROM.Format = System.Windows.Forms.DateTimePickerFormat.Custom;
            this.DTP_FROM.Location = new System.Drawing.Point(126, 9);
            this.DTP_FROM.Name = "DTP_FROM";
            this.DTP_FROM.Size = new System.Drawing.Size(148, 20);
            this.DTP_FROM.TabIndex = 2;
            this.DTP_FROM.MouseWheel += new System.Windows.Forms.MouseEventHandler(this.on_dtp_mouse_wheel);
            // 
            // DTP_TO
            // 
            this.DTP_TO.CustomFormat = " yyyy-MM-dd HH:mm:ss";
            this.DTP_TO.Format = System.Windows.Forms.DateTimePickerFormat.Custom;
            this.DTP_TO.Location = new System.Drawing.Point(125, 35);
            this.DTP_TO.Name = "DTP_TO";
            this.DTP_TO.Size = new System.Drawing.Size(149, 20);
            this.DTP_TO.TabIndex = 3;
            this.DTP_TO.MouseWheel += new System.Windows.Forms.MouseEventHandler(this.on_dtp_mouse_wheel);
            // 
            // TRV_DEVICES
            // 
            this.TRV_DEVICES.CheckBoxes = true;
            this.TRV_DEVICES.Location = new System.Drawing.Point(12, 61);
            this.TRV_DEVICES.Name = "TRV_DEVICES";
            treeNode.Name = "ROOT_DEVICE";
            treeNode.Text = "Root Device";
            this.TRV_DEVICES.Nodes.AddRange(new System.Windows.Forms.TreeNode[] {
            treeNode});
            this.TRV_DEVICES.Size = new System.Drawing.Size(390, 200);
            this.TRV_DEVICES.TabIndex = 4;
            // 
            // BTN_OK
            // 
            this.BTN_OK.Location = new System.Drawing.Point(246, 310);
            this.BTN_OK.Name = "BTN_OK";
            this.BTN_OK.Size = new System.Drawing.Size(75, 23);
            this.BTN_OK.TabIndex = 5;
            this.BTN_OK.Text = "OK";
            this.BTN_OK.UseVisualStyleBackColor = true;
            this.BTN_OK.Click += new System.EventHandler(this.on_btn_OK);
            // 
            // BTN_CANCEL
            // 
            this.BTN_CANCEL.DialogResult = System.Windows.Forms.DialogResult.Cancel;
            this.BTN_CANCEL.Location = new System.Drawing.Point(327, 310);
            this.BTN_CANCEL.Name = "BTN_CANCEL";
            this.BTN_CANCEL.Size = new System.Drawing.Size(75, 23);
            this.BTN_CANCEL.TabIndex = 6;
            this.BTN_CANCEL.Text = "Cancel";
            this.BTN_CANCEL.UseVisualStyleBackColor = true;
            // 
            // CHK_CHECK_TIME_OVERLAP
            // 
            this.CHK_CHECK_TIME_OVERLAP.AutoSize = true;
            this.CHK_CHECK_TIME_OVERLAP.Location = new System.Drawing.Point(15, 293);
            this.CHK_CHECK_TIME_OVERLAP.Name = "CHK_CHECK_TIME_OVERLAP";
            this.CHK_CHECK_TIME_OVERLAP.Size = new System.Drawing.Size(121, 17);
            this.CHK_CHECK_TIME_OVERLAP.TabIndex = 35;
            this.CHK_CHECK_TIME_OVERLAP.Text = "Check Time Overlap";
            this.CHK_CHECK_TIME_OVERLAP.UseVisualStyleBackColor = true;
            // 
            // CHK_CHECK_WHOLE_FRAEM_SCOPE
            // 
            this.CHK_CHECK_WHOLE_FRAEM_SCOPE.AutoSize = true;
            this.CHK_CHECK_WHOLE_FRAEM_SCOPE.Location = new System.Drawing.Point(15, 316);
            this.CHK_CHECK_WHOLE_FRAEM_SCOPE.Name = "CHK_CHECK_WHOLE_FRAEM_SCOPE";
            this.CHK_CHECK_WHOLE_FRAEM_SCOPE.Size = new System.Drawing.Size(150, 17);
            this.CHK_CHECK_WHOLE_FRAEM_SCOPE.TabIndex = 36;
            this.CHK_CHECK_WHOLE_FRAEM_SCOPE.Text = "Check Whole frame scope";
            this.CHK_CHECK_WHOLE_FRAEM_SCOPE.UseVisualStyleBackColor = true;
            // 
            // EDT_PLATE_NUMBER
            // 
            this.EDT_PLATE_NUMBER.Location = new System.Drawing.Point(99, 267);
            this.EDT_PLATE_NUMBER.Name = "EDT_PLATE_NUMBER";
            this.EDT_PLATE_NUMBER.Size = new System.Drawing.Size(303, 20);
            this.EDT_PLATE_NUMBER.TabIndex = 37;
            // 
            // STC_PLATE_NUMBER
            // 
            this.STC_PLATE_NUMBER.Location = new System.Drawing.Point(12, 268);
            this.STC_PLATE_NUMBER.Name = "STC_PLATE_NUMBER";
            this.STC_PLATE_NUMBER.Size = new System.Drawing.Size(81, 17);
            this.STC_PLATE_NUMBER.TabIndex = 38;
            this.STC_PLATE_NUMBER.Text = "Plate Number :";
            this.STC_PLATE_NUMBER.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // form_anpr_search
            // 
            this.AcceptButton = this.BTN_OK;
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.CancelButton = this.BTN_CANCEL;
            this.ClientSize = new System.Drawing.Size(414, 343);
            this.Controls.Add(this.STC_PLATE_NUMBER);
            this.Controls.Add(this.EDT_PLATE_NUMBER);
            this.Controls.Add(this.CHK_CHECK_WHOLE_FRAEM_SCOPE);
            this.Controls.Add(this.CHK_CHECK_TIME_OVERLAP);
            this.Controls.Add(this.STC_TO);
            this.Controls.Add(this.STC_FROM);
            this.Controls.Add(this.TRV_DEVICES);
            this.Controls.Add(this.CHK_FIRST);
            this.Controls.Add(this.CHK_LAST);
            this.Controls.Add(this.DTP_FROM);
            this.Controls.Add(this.DTP_TO);
            this.Controls.Add(this.BTN_OK);
            this.Controls.Add(this.BTN_CANCEL);
            this.Font = new System.Drawing.Font("Tahoma", 8F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(129)));
            this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedToolWindow;
            this.MaximizeBox = false;
            this.MinimizeBox = false;
            this.Name = "form_anpr_search";
            this.SizeGripStyle = System.Windows.Forms.SizeGripStyle.Hide;
            this.StartPosition = System.Windows.Forms.FormStartPosition.CenterParent;
            this.Text = "Anpr Search";
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion

        private System.Windows.Forms.Label STC_FROM;
        private System.Windows.Forms.Label STC_TO;
        private System.Windows.Forms.CheckBox CHK_FIRST;
        private System.Windows.Forms.CheckBox CHK_LAST;
        private System.Windows.Forms.DateTimePicker DTP_FROM;
        private System.Windows.Forms.DateTimePicker DTP_TO;
        private System.Windows.Forms.TreeView TRV_DEVICES;
        private System.Windows.Forms.Button BTN_OK;
        private System.Windows.Forms.Button BTN_CANCEL;
        private System.Windows.Forms.CheckBox CHK_CHECK_TIME_OVERLAP;
        private System.Windows.Forms.CheckBox CHK_CHECK_WHOLE_FRAEM_SCOPE;
        private System.Windows.Forms.TextBox EDT_PLATE_NUMBER;
        private System.Windows.Forms.Label STC_PLATE_NUMBER;
    }
}
