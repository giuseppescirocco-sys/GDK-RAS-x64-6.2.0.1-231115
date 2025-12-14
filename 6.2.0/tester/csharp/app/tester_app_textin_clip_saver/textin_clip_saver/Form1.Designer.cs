namespace textin_clip_saver
{
    partial class Form1
    {
        /// <summary>
        /// 필수 디자이너 변수입니다.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        /// 사용 중인 모든 리소스를 정리합니다.
        /// </summary>
        /// <param name="disposing">관리되는 리소스를 삭제해야 하면 true이고, 그렇지 않으면 false입니다.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null)) {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows Form 디자이너에서 생성한 코드

        /// <summary>
        /// 디자이너 지원에 필요한 메서드입니다.
        /// 이 메서드의 내용을 코드 편집기로 수정하지 마십시오.
        /// </summary>
        private void InitializeComponent()
        {
            this.label1 = new System.Windows.Forms.Label();
            this.TB_ADDR_1_1 = new System.Windows.Forms.NumberTextBox();
            this.TB_ADDR_1_2 = new System.Windows.Forms.NumberTextBox();
            this.TB_ADDR_1_3 = new System.Windows.Forms.NumberTextBox();
            this.TB_ADDR_1_4 = new System.Windows.Forms.NumberTextBox();
            this.TB_ADDR_2_1 = new System.Windows.Forms.NumberTextBox();
            this.TB_ADDR_2_2 = new System.Windows.Forms.NumberTextBox();
            this.TB_ADDR_2_3 = new System.Windows.Forms.NumberTextBox();
            this.TB_ADDR_2_4 = new System.Windows.Forms.NumberTextBox();
            this.LB_PORT = new System.Windows.Forms.Label();
            this.TB_USER = new System.Windows.Forms.TextBox();
            this.label3 = new System.Windows.Forms.Label();
            this.TB_PASSWORD = new System.Windows.Forms.TextBox();
            this.label4 = new System.Windows.Forms.Label();
            this.label2 = new System.Windows.Forms.Label();
            this.NUD_CAMERA = new System.Windows.Forms.NumericUpDown();
            this.NUD_TEXTIN = new System.Windows.Forms.NumericUpDown();
            this.label5 = new System.Windows.Forms.Label();
            this.CB_UNITY = new System.Windows.Forms.CheckBox();
            this.TB_PREFIX = new System.Windows.Forms.TextBox();
            this.label6 = new System.Windows.Forms.Label();
            this.NUD_COUNT = new System.Windows.Forms.NumericUpDown();
            this.label7 = new System.Windows.Forms.Label();
            this.TB_SEARCH = new System.Windows.Forms.TextBox();
            this.label8 = new System.Windows.Forms.Label();
            this.NUD_PORT = new System.Windows.Forms.NumericUpDown();
            this.BTN_SAVE = new System.Windows.Forms.Button();
            this.CB_DEBUG = new System.Windows.Forms.CheckBox();
            this.PIC_SPIN = new System.Windows.Forms.PictureBox();
            this.DT_BEGIN = new System.Windows.Forms.DateTimePicker();
            this.DT_END = new System.Windows.Forms.DateTimePicker();
            this.label9 = new System.Windows.Forms.Label();
            this.label10 = new System.Windows.Forms.Label();
            this.CB_SCOPE = new System.Windows.Forms.CheckBox();
            this.label11 = new System.Windows.Forms.Label();
            this.label12 = new System.Windows.Forms.Label();
            this.label13 = new System.Windows.Forms.Label();
            this.label14 = new System.Windows.Forms.Label();
            this.label15 = new System.Windows.Forms.Label();
            this.label16 = new System.Windows.Forms.Label();
            this.GB_OPT = new System.Windows.Forms.GroupBox();
            this.BTN_CANCEL = new System.Windows.Forms.Button();
            ((System.ComponentModel.ISupportInitialize)(this.NUD_CAMERA)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.NUD_TEXTIN)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.NUD_COUNT)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.NUD_PORT)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.PIC_SPIN)).BeginInit();
            this.GB_OPT.SuspendLayout();
            this.SuspendLayout();
            // 
            // label1
            // 
            this.label1.AutoSize = true;
            this.label1.Location = new System.Drawing.Point(53, 23);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(33, 12);
            this.label1.TabIndex = 0;
            this.label1.Text = "주소:";
            // 
            // TB_ADDR_1_1
            // 
            this.TB_ADDR_1_1.ImeMode = System.Windows.Forms.ImeMode.Disable;
            this.TB_ADDR_1_1.Location = new System.Drawing.Point(90, 20);
            this.TB_ADDR_1_1.Max = 255;
            this.TB_ADDR_1_1.Min = 0;
            this.TB_ADDR_1_1.Name = "TB_ADDR_1_1";
            this.TB_ADDR_1_1.Size = new System.Drawing.Size(25, 21);
            this.TB_ADDR_1_1.TabIndex = 1;
            this.TB_ADDR_1_1.Text = "192";
            // 
            // TB_ADDR_1_2
            // 
            this.TB_ADDR_1_2.ImeMode = System.Windows.Forms.ImeMode.Disable;
            this.TB_ADDR_1_2.Location = new System.Drawing.Point(121, 20);
            this.TB_ADDR_1_2.Max = 255;
            this.TB_ADDR_1_2.Min = 0;
            this.TB_ADDR_1_2.Name = "TB_ADDR_1_2";
            this.TB_ADDR_1_2.Size = new System.Drawing.Size(25, 21);
            this.TB_ADDR_1_2.TabIndex = 2;
            this.TB_ADDR_1_2.Text = "168";
            // 
            // TB_ADDR_1_3
            // 
            this.TB_ADDR_1_3.ImeMode = System.Windows.Forms.ImeMode.Disable;
            this.TB_ADDR_1_3.Location = new System.Drawing.Point(152, 20);
            this.TB_ADDR_1_3.Max = 255;
            this.TB_ADDR_1_3.Min = 0;
            this.TB_ADDR_1_3.Name = "TB_ADDR_1_3";
            this.TB_ADDR_1_3.Size = new System.Drawing.Size(25, 21);
            this.TB_ADDR_1_3.TabIndex = 3;
            this.TB_ADDR_1_3.Text = "0";
            // 
            // TB_ADDR_1_4
            // 
            this.TB_ADDR_1_4.ImeMode = System.Windows.Forms.ImeMode.Disable;
            this.TB_ADDR_1_4.Location = new System.Drawing.Point(183, 20);
            this.TB_ADDR_1_4.Max = 255;
            this.TB_ADDR_1_4.Min = 0;
            this.TB_ADDR_1_4.Name = "TB_ADDR_1_4";
            this.TB_ADDR_1_4.Size = new System.Drawing.Size(25, 21);
            this.TB_ADDR_1_4.TabIndex = 4;
            this.TB_ADDR_1_4.Text = "1";
            // 
            // TB_ADDR_2_1
            // 
            this.TB_ADDR_2_1.Enabled = false;
            this.TB_ADDR_2_1.ImeMode = System.Windows.Forms.ImeMode.Disable;
            this.TB_ADDR_2_1.Location = new System.Drawing.Point(90, 69);
            this.TB_ADDR_2_1.Max = 255;
            this.TB_ADDR_2_1.Min = 0;
            this.TB_ADDR_2_1.Name = "TB_ADDR_2_1";
            this.TB_ADDR_2_1.ReadOnly = true;
            this.TB_ADDR_2_1.Size = new System.Drawing.Size(25, 21);
            this.TB_ADDR_2_1.TabIndex = 6;
            // 
            // TB_ADDR_2_2
            // 
            this.TB_ADDR_2_2.Enabled = false;
            this.TB_ADDR_2_2.ImeMode = System.Windows.Forms.ImeMode.Disable;
            this.TB_ADDR_2_2.Location = new System.Drawing.Point(121, 69);
            this.TB_ADDR_2_2.Max = 255;
            this.TB_ADDR_2_2.Min = 0;
            this.TB_ADDR_2_2.Name = "TB_ADDR_2_2";
            this.TB_ADDR_2_2.ReadOnly = true;
            this.TB_ADDR_2_2.Size = new System.Drawing.Size(25, 21);
            this.TB_ADDR_2_2.TabIndex = 7;
            // 
            // TB_ADDR_2_3
            // 
            this.TB_ADDR_2_3.Enabled = false;
            this.TB_ADDR_2_3.ImeMode = System.Windows.Forms.ImeMode.Disable;
            this.TB_ADDR_2_3.Location = new System.Drawing.Point(152, 69);
            this.TB_ADDR_2_3.Max = 255;
            this.TB_ADDR_2_3.Min = 0;
            this.TB_ADDR_2_3.Name = "TB_ADDR_2_3";
            this.TB_ADDR_2_3.ReadOnly = true;
            this.TB_ADDR_2_3.Size = new System.Drawing.Size(25, 21);
            this.TB_ADDR_2_3.TabIndex = 8;
            // 
            // TB_ADDR_2_4
            // 
            this.TB_ADDR_2_4.Enabled = false;
            this.TB_ADDR_2_4.ImeMode = System.Windows.Forms.ImeMode.Disable;
            this.TB_ADDR_2_4.Location = new System.Drawing.Point(183, 69);
            this.TB_ADDR_2_4.Max = 255;
            this.TB_ADDR_2_4.Min = 0;
            this.TB_ADDR_2_4.Name = "TB_ADDR_2_4";
            this.TB_ADDR_2_4.Size = new System.Drawing.Size(25, 21);
            this.TB_ADDR_2_4.TabIndex = 9;
            // 
            // LB_PORT
            // 
            this.LB_PORT.AutoSize = true;
            this.LB_PORT.Location = new System.Drawing.Point(53, 98);
            this.LB_PORT.Name = "LB_PORT";
            this.LB_PORT.Size = new System.Drawing.Size(33, 12);
            this.LB_PORT.TabIndex = 2;
            this.LB_PORT.Text = "포트:";
            this.LB_PORT.TextAlign = System.Drawing.ContentAlignment.TopRight;
            // 
            // TB_USER
            // 
            this.TB_USER.Location = new System.Drawing.Point(90, 145);
            this.TB_USER.Name = "TB_USER";
            this.TB_USER.Size = new System.Drawing.Size(118, 21);
            this.TB_USER.TabIndex = 12;
            this.TB_USER.Text = "admin";
            // 
            // label3
            // 
            this.label3.AutoSize = true;
            this.label3.Location = new System.Drawing.Point(13, 148);
            this.label3.Name = "label3";
            this.label3.Size = new System.Drawing.Size(73, 12);
            this.label3.TabIndex = 4;
            this.label3.Text = "사용자 계정:";
            // 
            // TB_PASSWORD
            // 
            this.TB_PASSWORD.Location = new System.Drawing.Point(90, 172);
            this.TB_PASSWORD.Name = "TB_PASSWORD";
            this.TB_PASSWORD.Size = new System.Drawing.Size(118, 21);
            this.TB_PASSWORD.TabIndex = 13;
            this.TB_PASSWORD.UseSystemPasswordChar = true;
            // 
            // label4
            // 
            this.label4.AutoSize = true;
            this.label4.Location = new System.Drawing.Point(29, 175);
            this.label4.Name = "label4";
            this.label4.Size = new System.Drawing.Size(57, 12);
            this.label4.TabIndex = 6;
            this.label4.Text = "비밀번호:";
            // 
            // label2
            // 
            this.label2.AutoSize = true;
            this.label2.Location = new System.Drawing.Point(13, 201);
            this.label2.Name = "label2";
            this.label2.Size = new System.Drawing.Size(73, 12);
            this.label2.TabIndex = 8;
            this.label2.Text = "카메라 번호:";
            // 
            // NUD_CAMERA
            // 
            this.NUD_CAMERA.Location = new System.Drawing.Point(90, 199);
            this.NUD_CAMERA.Maximum = new decimal(new int[] {
            64,
            0,
            0,
            0});
            this.NUD_CAMERA.Name = "NUD_CAMERA";
            this.NUD_CAMERA.Size = new System.Drawing.Size(57, 21);
            this.NUD_CAMERA.TabIndex = 14;
            this.NUD_CAMERA.TextAlign = System.Windows.Forms.HorizontalAlignment.Right;
            // 
            // NUD_TEXTIN
            // 
            this.NUD_TEXTIN.Location = new System.Drawing.Point(90, 226);
            this.NUD_TEXTIN.Maximum = new decimal(new int[] {
            64,
            0,
            0,
            0});
            this.NUD_TEXTIN.Name = "NUD_TEXTIN";
            this.NUD_TEXTIN.Size = new System.Drawing.Size(57, 21);
            this.NUD_TEXTIN.TabIndex = 15;
            this.NUD_TEXTIN.TextAlign = System.Windows.Forms.HorizontalAlignment.Right;
            // 
            // label5
            // 
            this.label5.AutoSize = true;
            this.label5.Location = new System.Drawing.Point(29, 228);
            this.label5.Name = "label5";
            this.label5.Size = new System.Drawing.Size(57, 12);
            this.label5.TabIndex = 10;
            this.label5.Text = "텍스트인:";
            // 
            // CB_UNITY
            // 
            this.CB_UNITY.AutoSize = true;
            this.CB_UNITY.Checked = true;
            this.CB_UNITY.CheckState = System.Windows.Forms.CheckState.Checked;
            this.CB_UNITY.Location = new System.Drawing.Point(90, 123);
            this.CB_UNITY.Name = "CB_UNITY";
            this.CB_UNITY.Size = new System.Drawing.Size(104, 16);
            this.CB_UNITY.TabIndex = 11;
            this.CB_UNITY.Text = "통합 포트 사용";
            this.CB_UNITY.UseVisualStyleBackColor = true;
            // 
            // TB_PREFIX
            // 
            this.TB_PREFIX.Location = new System.Drawing.Point(89, 279);
            this.TB_PREFIX.Name = "TB_PREFIX";
            this.TB_PREFIX.Size = new System.Drawing.Size(119, 21);
            this.TB_PREFIX.TabIndex = 17;
            // 
            // label6
            // 
            this.label6.AutoSize = true;
            this.label6.Location = new System.Drawing.Point(13, 282);
            this.label6.Name = "label6";
            this.label6.Size = new System.Drawing.Size(73, 12);
            this.label6.TabIndex = 14;
            this.label6.Text = "파일 접두어:";
            // 
            // NUD_COUNT
            // 
            this.NUD_COUNT.Location = new System.Drawing.Point(89, 253);
            this.NUD_COUNT.Maximum = new decimal(new int[] {
            3,
            0,
            0,
            0});
            this.NUD_COUNT.Minimum = new decimal(new int[] {
            1,
            0,
            0,
            0});
            this.NUD_COUNT.Name = "NUD_COUNT";
            this.NUD_COUNT.Size = new System.Drawing.Size(58, 21);
            this.NUD_COUNT.TabIndex = 16;
            this.NUD_COUNT.TextAlign = System.Windows.Forms.HorizontalAlignment.Right;
            this.NUD_COUNT.Value = new decimal(new int[] {
            1,
            0,
            0,
            0});
            // 
            // label7
            // 
            this.label7.AutoSize = true;
            this.label7.Location = new System.Drawing.Point(9, 255);
            this.label7.Name = "label7";
            this.label7.Size = new System.Drawing.Size(77, 12);
            this.label7.TabIndex = 16;
            this.label7.Text = "저장 파일 수:";
            // 
            // TB_SEARCH
            // 
            this.TB_SEARCH.Location = new System.Drawing.Point(89, 306);
            this.TB_SEARCH.Name = "TB_SEARCH";
            this.TB_SEARCH.Size = new System.Drawing.Size(119, 21);
            this.TB_SEARCH.TabIndex = 18;
            // 
            // label8
            // 
            this.label8.AutoSize = true;
            this.label8.Location = new System.Drawing.Point(53, 309);
            this.label8.Name = "label8";
            this.label8.Size = new System.Drawing.Size(33, 12);
            this.label8.TabIndex = 18;
            this.label8.Text = "검색:";
            // 
            // NUD_PORT
            // 
            this.NUD_PORT.Location = new System.Drawing.Point(89, 96);
            this.NUD_PORT.Maximum = new decimal(new int[] {
            65535,
            0,
            0,
            0});
            this.NUD_PORT.Name = "NUD_PORT";
            this.NUD_PORT.Size = new System.Drawing.Size(58, 21);
            this.NUD_PORT.TabIndex = 10;
            this.NUD_PORT.TextAlign = System.Windows.Forms.HorizontalAlignment.Right;
            this.NUD_PORT.Value = new decimal(new int[] {
            8016,
            0,
            0,
            0});
            // 
            // BTN_SAVE
            // 
            this.BTN_SAVE.Location = new System.Drawing.Point(99, 449);
            this.BTN_SAVE.Name = "BTN_SAVE";
            this.BTN_SAVE.Size = new System.Drawing.Size(79, 23);
            this.BTN_SAVE.TabIndex = 22;
            this.BTN_SAVE.Text = "저장";
            this.BTN_SAVE.UseVisualStyleBackColor = true;
            this.BTN_SAVE.Click += new System.EventHandler(this.BTN_SAVE_Click);
            // 
            // CB_DEBUG
            // 
            this.CB_DEBUG.AutoSize = true;
            this.CB_DEBUG.Location = new System.Drawing.Point(89, 388);
            this.CB_DEBUG.Name = "CB_DEBUG";
            this.CB_DEBUG.Size = new System.Drawing.Size(88, 16);
            this.CB_DEBUG.TabIndex = 21;
            this.CB_DEBUG.Text = "디버그 모드";
            this.CB_DEBUG.UseVisualStyleBackColor = true;
            // 
            // PIC_SPIN
            // 
            this.PIC_SPIN.Location = new System.Drawing.Point(12, 432);
            this.PIC_SPIN.Name = "PIC_SPIN";
            this.PIC_SPIN.Size = new System.Drawing.Size(72, 40);
            this.PIC_SPIN.TabIndex = 20;
            this.PIC_SPIN.TabStop = false;
            // 
            // DT_BEGIN
            // 
            this.DT_BEGIN.CustomFormat = "yyyy-MM-dd HH:mm:ss";
            this.DT_BEGIN.Format = System.Windows.Forms.DateTimePickerFormat.Custom;
            this.DT_BEGIN.Location = new System.Drawing.Point(89, 333);
            this.DT_BEGIN.Name = "DT_BEGIN";
            this.DT_BEGIN.Size = new System.Drawing.Size(145, 21);
            this.DT_BEGIN.TabIndex = 19;
            // 
            // DT_END
            // 
            this.DT_END.CustomFormat = "yyyy-MM-dd HH:mm:ss";
            this.DT_END.Format = System.Windows.Forms.DateTimePickerFormat.Custom;
            this.DT_END.Location = new System.Drawing.Point(89, 360);
            this.DT_END.Name = "DT_END";
            this.DT_END.Size = new System.Drawing.Size(145, 21);
            this.DT_END.TabIndex = 20;
            // 
            // label9
            // 
            this.label9.AutoSize = true;
            this.label9.Location = new System.Drawing.Point(53, 339);
            this.label9.Name = "label9";
            this.label9.Size = new System.Drawing.Size(33, 12);
            this.label9.TabIndex = 25;
            this.label9.Text = "시작:";
            // 
            // label10
            // 
            this.label10.AutoSize = true;
            this.label10.Location = new System.Drawing.Point(53, 366);
            this.label10.Name = "label10";
            this.label10.Size = new System.Drawing.Size(33, 12);
            this.label10.TabIndex = 26;
            this.label10.Text = "종료:";
            // 
            // CB_SCOPE
            // 
            this.CB_SCOPE.AutoSize = true;
            this.CB_SCOPE.Location = new System.Drawing.Point(89, 47);
            this.CB_SCOPE.Name = "CB_SCOPE";
            this.CB_SCOPE.Size = new System.Drawing.Size(76, 16);
            this.CB_SCOPE.TabIndex = 5;
            this.CB_SCOPE.Text = "범위 사용";
            this.CB_SCOPE.UseVisualStyleBackColor = true;
            this.CB_SCOPE.CheckedChanged += new System.EventHandler(this.CB_SCOPE_CheckedChanged);
            // 
            // label11
            // 
            this.label11.AutoSize = true;
            this.label11.Location = new System.Drawing.Point(114, 24);
            this.label11.Name = "label11";
            this.label11.Size = new System.Drawing.Size(9, 12);
            this.label11.TabIndex = 36;
            this.label11.Text = ".";
            // 
            // label12
            // 
            this.label12.AutoSize = true;
            this.label12.Location = new System.Drawing.Point(146, 24);
            this.label12.Name = "label12";
            this.label12.Size = new System.Drawing.Size(9, 12);
            this.label12.TabIndex = 37;
            this.label12.Text = ".";
            // 
            // label13
            // 
            this.label13.AutoSize = true;
            this.label13.Location = new System.Drawing.Point(176, 24);
            this.label13.Name = "label13";
            this.label13.Size = new System.Drawing.Size(9, 12);
            this.label13.TabIndex = 38;
            this.label13.Text = ".";
            // 
            // label14
            // 
            this.label14.AutoSize = true;
            this.label14.Location = new System.Drawing.Point(114, 72);
            this.label14.Name = "label14";
            this.label14.Size = new System.Drawing.Size(9, 12);
            this.label14.TabIndex = 39;
            this.label14.Text = ".";
            // 
            // label15
            // 
            this.label15.AutoSize = true;
            this.label15.Location = new System.Drawing.Point(146, 72);
            this.label15.Name = "label15";
            this.label15.Size = new System.Drawing.Size(9, 12);
            this.label15.TabIndex = 40;
            this.label15.Text = ".";
            // 
            // label16
            // 
            this.label16.AutoSize = true;
            this.label16.Location = new System.Drawing.Point(176, 72);
            this.label16.Name = "label16";
            this.label16.Size = new System.Drawing.Size(9, 12);
            this.label16.TabIndex = 41;
            this.label16.Text = ".";
            // 
            // GB_OPT
            // 
            this.GB_OPT.Controls.Add(this.TB_ADDR_1_1);
            this.GB_OPT.Controls.Add(this.TB_ADDR_2_4);
            this.GB_OPT.Controls.Add(this.TB_ADDR_2_3);
            this.GB_OPT.Controls.Add(this.TB_ADDR_2_2);
            this.GB_OPT.Controls.Add(this.TB_ADDR_2_1);
            this.GB_OPT.Controls.Add(this.TB_ADDR_1_4);
            this.GB_OPT.Controls.Add(this.TB_ADDR_1_3);
            this.GB_OPT.Controls.Add(this.TB_ADDR_1_2);
            this.GB_OPT.Controls.Add(this.label1);
            this.GB_OPT.Controls.Add(this.CB_SCOPE);
            this.GB_OPT.Controls.Add(this.LB_PORT);
            this.GB_OPT.Controls.Add(this.label10);
            this.GB_OPT.Controls.Add(this.label3);
            this.GB_OPT.Controls.Add(this.label9);
            this.GB_OPT.Controls.Add(this.TB_USER);
            this.GB_OPT.Controls.Add(this.DT_END);
            this.GB_OPT.Controls.Add(this.label4);
            this.GB_OPT.Controls.Add(this.DT_BEGIN);
            this.GB_OPT.Controls.Add(this.TB_PASSWORD);
            this.GB_OPT.Controls.Add(this.label2);
            this.GB_OPT.Controls.Add(this.CB_DEBUG);
            this.GB_OPT.Controls.Add(this.NUD_CAMERA);
            this.GB_OPT.Controls.Add(this.label5);
            this.GB_OPT.Controls.Add(this.NUD_PORT);
            this.GB_OPT.Controls.Add(this.NUD_TEXTIN);
            this.GB_OPT.Controls.Add(this.TB_SEARCH);
            this.GB_OPT.Controls.Add(this.CB_UNITY);
            this.GB_OPT.Controls.Add(this.label8);
            this.GB_OPT.Controls.Add(this.label6);
            this.GB_OPT.Controls.Add(this.NUD_COUNT);
            this.GB_OPT.Controls.Add(this.TB_PREFIX);
            this.GB_OPT.Controls.Add(this.label7);
            this.GB_OPT.Controls.Add(this.label16);
            this.GB_OPT.Controls.Add(this.label15);
            this.GB_OPT.Controls.Add(this.label14);
            this.GB_OPT.Controls.Add(this.label13);
            this.GB_OPT.Controls.Add(this.label12);
            this.GB_OPT.Controls.Add(this.label11);
            this.GB_OPT.Location = new System.Drawing.Point(12, 12);
            this.GB_OPT.Name = "GB_OPT";
            this.GB_OPT.Size = new System.Drawing.Size(252, 412);
            this.GB_OPT.TabIndex = 42;
            this.GB_OPT.TabStop = false;
            // 
            // BTN_CANCEL
            // 
            this.BTN_CANCEL.Enabled = false;
            this.BTN_CANCEL.Location = new System.Drawing.Point(184, 449);
            this.BTN_CANCEL.Name = "BTN_CANCEL";
            this.BTN_CANCEL.Size = new System.Drawing.Size(79, 23);
            this.BTN_CANCEL.TabIndex = 23;
            this.BTN_CANCEL.Text = "취소";
            this.BTN_CANCEL.UseVisualStyleBackColor = true;
            this.BTN_CANCEL.Click += new System.EventHandler(this.BTN_CANCEL_Click);
            // 
            // Form1
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(7F, 12F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(275, 482);
            this.Controls.Add(this.BTN_CANCEL);
            this.Controls.Add(this.GB_OPT);
            this.Controls.Add(this.PIC_SPIN);
            this.Controls.Add(this.BTN_SAVE);
            this.FormBorderStyle = System.Windows.Forms.FormBorderStyle.FixedDialog;
            this.MaximizeBox = false;
            this.Name = "Form1";
            this.Text = "TextIn Clip Saver";
            ((System.ComponentModel.ISupportInitialize)(this.NUD_CAMERA)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.NUD_TEXTIN)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.NUD_COUNT)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.NUD_PORT)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.PIC_SPIN)).EndInit();
            this.GB_OPT.ResumeLayout(false);
            this.GB_OPT.PerformLayout();
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.Label label1;
        private System.Windows.Forms.NumberTextBox TB_ADDR_1_1;
        private System.Windows.Forms.NumberTextBox TB_ADDR_1_2;
        private System.Windows.Forms.NumberTextBox TB_ADDR_1_3;
        private System.Windows.Forms.NumberTextBox TB_ADDR_1_4;
        private System.Windows.Forms.NumberTextBox TB_ADDR_2_4;
        private System.Windows.Forms.NumberTextBox TB_ADDR_2_3;
        private System.Windows.Forms.NumberTextBox TB_ADDR_2_2;
        private System.Windows.Forms.NumberTextBox TB_ADDR_2_1;
        private System.Windows.Forms.Label LB_PORT;
        private System.Windows.Forms.TextBox TB_USER;
        private System.Windows.Forms.Label label3;
        private System.Windows.Forms.TextBox TB_PASSWORD;
        private System.Windows.Forms.Label label4;
        private System.Windows.Forms.Label label2;
        private System.Windows.Forms.NumericUpDown NUD_CAMERA;
        private System.Windows.Forms.NumericUpDown NUD_TEXTIN;
        private System.Windows.Forms.Label label5;
        private System.Windows.Forms.CheckBox CB_UNITY;
        private System.Windows.Forms.TextBox TB_PREFIX;
        private System.Windows.Forms.Label label6;
        private System.Windows.Forms.NumericUpDown NUD_COUNT;
        private System.Windows.Forms.Label label7;
        private System.Windows.Forms.TextBox TB_SEARCH;
        private System.Windows.Forms.Label label8;
        private System.Windows.Forms.NumericUpDown NUD_PORT;
        private System.Windows.Forms.Button BTN_SAVE;
        private System.Windows.Forms.CheckBox CB_DEBUG;
        private System.Windows.Forms.PictureBox PIC_SPIN;
        private System.Windows.Forms.DateTimePicker DT_BEGIN;
        private System.Windows.Forms.DateTimePicker DT_END;
        private System.Windows.Forms.Label label9;
        private System.Windows.Forms.Label label10;
        private System.Windows.Forms.CheckBox CB_SCOPE;
        private System.Windows.Forms.Label label11;
        private System.Windows.Forms.Label label12;
        private System.Windows.Forms.Label label13;
        private System.Windows.Forms.Label label14;
        private System.Windows.Forms.Label label15;
        private System.Windows.Forms.Label label16;
        private System.Windows.Forms.GroupBox GB_OPT;
        private System.Windows.Forms.Button BTN_CANCEL;
    }
}

