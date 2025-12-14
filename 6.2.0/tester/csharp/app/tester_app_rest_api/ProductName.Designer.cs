namespace GDK_tester
{
    partial class ProductName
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
            this.BTN_OK = new System.Windows.Forms.Button();
            this.TB_PRODUCT = new System.Windows.Forms.TextBox();
            this.SuspendLayout();
            //
            // BTN_OK
            //
            this.BTN_OK.Location = new System.Drawing.Point(128, 11);
            this.BTN_OK.Name = "BTN_OK";
            this.BTN_OK.Size = new System.Drawing.Size(75, 23);
            this.BTN_OK.TabIndex = 1;
            this.BTN_OK.Text = "Ok";
            this.BTN_OK.UseVisualStyleBackColor = true;
            this.BTN_OK.Click += new System.EventHandler(this.onBtnOk);
            //
            // TB_PRODUCT
            //
            this.TB_PRODUCT.Location = new System.Drawing.Point(12, 12);
            this.TB_PRODUCT.Name = "TB_PRODUCT";
            this.TB_PRODUCT.Size = new System.Drawing.Size(110, 21);
            this.TB_PRODUCT.TabIndex = 0;
            //
            // ProductName
            //
            this.AutoScaleDimensions = new System.Drawing.SizeF(7F, 12F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(210, 44);
            this.ControlBox = false;
            this.Controls.Add(this.TB_PRODUCT);
            this.Controls.Add(this.BTN_OK);
            this.MaximizeBox = false;
            this.MinimizeBox = false;
            this.Name = "ProductName";
            this.Text = "Product Name";
            this.ResumeLayout(false);
            this.PerformLayout();
        }

        #endregion

        private System.Windows.Forms.Button BTN_OK;
        private System.Windows.Forms.TextBox TB_PRODUCT;
    }
}