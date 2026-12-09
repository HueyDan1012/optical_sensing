namespace CommonInterface
{
    partial class Form1
    {
        /// <summary>
        /// 必需的设计器变量。
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        /// 清理所有正在使用的资源。
        /// </summary>
        /// <param name="disposing">如果应释放托管资源，为 true；否则为 false。</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows 窗体设计器生成的代码

        /// <summary>
        /// 设计器支持所需的方法 - 不要
        /// 使用代码编辑器修改此方法的内容。
        /// </summary>
        private void InitializeComponent()
        {
            this.btnOpen = new System.Windows.Forms.Button();
            this.btnClose = new System.Windows.Forms.Button();
            this.label1 = new System.Windows.Forms.Label();
            this.cmb_PixelFormat = new System.Windows.Forms.ComboBox();
            this.label2 = new System.Windows.Forms.Label();
            this.label3 = new System.Windows.Forms.Label();
            this.textBox_AcquisitionFrameCount = new System.Windows.Forms.TextBox();
            this.label4 = new System.Windows.Forms.Label();
            this.textBox_ExposureTime = new System.Windows.Forms.TextBox();
            this.label5 = new System.Windows.Forms.Label();
            this.comboBox_SharpnessAuto = new System.Windows.Forms.ComboBox();
            this.label6 = new System.Windows.Forms.Label();
            this.label7 = new System.Windows.Forms.Label();
            this.label8 = new System.Windows.Forms.Label();
            this.label9 = new System.Windows.Forms.Label();
            this.label10 = new System.Windows.Forms.Label();
            this.label11 = new System.Windows.Forms.Label();
            this.comboBox_DevList = new System.Windows.Forms.ComboBox();
            this.textBox_Model = new System.Windows.Forms.TextBox();
            this.SuspendLayout();
            // 
            // btnOpen
            // 
            this.btnOpen.Location = new System.Drawing.Point(42, 78);
            this.btnOpen.Name = "btnOpen";
            this.btnOpen.Size = new System.Drawing.Size(125, 33);
            this.btnOpen.TabIndex = 1;
            this.btnOpen.Text = "Open Camera";
            this.btnOpen.UseVisualStyleBackColor = true;
            this.btnOpen.Click += new System.EventHandler(this.btnOpen_Click);
            // 
            // btnClose
            // 
            this.btnClose.Location = new System.Drawing.Point(205, 78);
            this.btnClose.Name = "btnClose";
            this.btnClose.Size = new System.Drawing.Size(114, 33);
            this.btnClose.TabIndex = 2;
            this.btnClose.Text = "Close Camera";
            this.btnClose.UseVisualStyleBackColor = true;
            this.btnClose.Click += new System.EventHandler(this.btnClose_Click);
            // 
            // label1
            // 
            this.label1.AutoSize = true;
            this.label1.Location = new System.Drawing.Point(133, 171);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(77, 12);
            this.label1.TabIndex = 3;
            this.label1.Text = "PixelFormat:";
            // 
            // cmb_PixelFormat
            // 
            this.cmb_PixelFormat.FormattingEnabled = true;
            this.cmb_PixelFormat.Location = new System.Drawing.Point(278, 169);
            this.cmb_PixelFormat.Name = "cmb_PixelFormat";
            this.cmb_PixelFormat.Size = new System.Drawing.Size(121, 20);
            this.cmb_PixelFormat.TabIndex = 4;
            this.cmb_PixelFormat.SelectedIndexChanged += new System.EventHandler(this.cmb_PixelFormat_SelectedIndexChanged);
            // 
            // label2
            // 
            this.label2.AutoSize = true;
            this.label2.Location = new System.Drawing.Point(133, 134);
            this.label2.Name = "label2";
            this.label2.Size = new System.Drawing.Size(101, 12);
            this.label2.TabIndex = 5;
            this.label2.Text = "DeviceModelName:";
            // 
            // label3
            // 
            this.label3.AutoSize = true;
            this.label3.Location = new System.Drawing.Point(133, 211);
            this.label3.Name = "label3";
            this.label3.Size = new System.Drawing.Size(137, 12);
            this.label3.TabIndex = 7;
            this.label3.Text = "AcquisitionFrameCount:";
            // 
            // textBox_AcquisitionFrameCount
            // 
            this.textBox_AcquisitionFrameCount.Location = new System.Drawing.Point(278, 211);
            this.textBox_AcquisitionFrameCount.Name = "textBox_AcquisitionFrameCount";
            this.textBox_AcquisitionFrameCount.Size = new System.Drawing.Size(121, 21);
            this.textBox_AcquisitionFrameCount.TabIndex = 8;
            this.textBox_AcquisitionFrameCount.Validated += new System.EventHandler(this.textBox_AcquisitionFrameCount_Validated);
            // 
            // label4
            // 
            this.label4.AutoSize = true;
            this.label4.Location = new System.Drawing.Point(133, 257);
            this.label4.Name = "label4";
            this.label4.Size = new System.Drawing.Size(83, 12);
            this.label4.TabIndex = 9;
            this.label4.Text = "ExposureTime:";
            // 
            // textBox_ExposureTime
            // 
            this.textBox_ExposureTime.Location = new System.Drawing.Point(278, 252);
            this.textBox_ExposureTime.Name = "textBox_ExposureTime";
            this.textBox_ExposureTime.Size = new System.Drawing.Size(121, 21);
            this.textBox_ExposureTime.TabIndex = 10;
            this.textBox_ExposureTime.Validated += new System.EventHandler(this.textBox_ExposureTime_Validated);
            // 
            // label5
            // 
            this.label5.AutoSize = true;
            this.label5.Location = new System.Drawing.Point(133, 300);
            this.label5.Name = "label5";
            this.label5.Size = new System.Drawing.Size(89, 12);
            this.label5.TabIndex = 11;
            this.label5.Text = "SharpnessAuto:";
            // 
            // comboBox_SharpnessAuto
            // 
            this.comboBox_SharpnessAuto.FormattingEnabled = true;
            this.comboBox_SharpnessAuto.Items.AddRange(new object[] {
            "True",
            "False"});
            this.comboBox_SharpnessAuto.Location = new System.Drawing.Point(278, 295);
            this.comboBox_SharpnessAuto.Name = "comboBox_SharpnessAuto";
            this.comboBox_SharpnessAuto.Size = new System.Drawing.Size(121, 20);
            this.comboBox_SharpnessAuto.TabIndex = 12;
            // 
            // label6
            // 
            this.label6.AutoSize = true;
            this.label6.Location = new System.Drawing.Point(48, 300);
            this.label6.Name = "label6";
            this.label6.Size = new System.Drawing.Size(29, 12);
            this.label6.TabIndex = 17;
            this.label6.Text = "Bool";
            // 
            // label7
            // 
            this.label7.AutoSize = true;
            this.label7.Location = new System.Drawing.Point(48, 257);
            this.label7.Name = "label7";
            this.label7.Size = new System.Drawing.Size(35, 12);
            this.label7.TabIndex = 16;
            this.label7.Text = "Float";
            // 
            // label8
            // 
            this.label8.AutoSize = true;
            this.label8.Location = new System.Drawing.Point(48, 211);
            this.label8.Name = "label8";
            this.label8.Size = new System.Drawing.Size(47, 12);
            this.label8.TabIndex = 15;
            this.label8.Text = "Integer";
            // 
            // label9
            // 
            this.label9.AutoSize = true;
            this.label9.Location = new System.Drawing.Point(48, 134);
            this.label9.Name = "label9";
            this.label9.Size = new System.Drawing.Size(41, 12);
            this.label9.TabIndex = 14;
            this.label9.Text = "String";
            // 
            // label10
            // 
            this.label10.AutoSize = true;
            this.label10.Location = new System.Drawing.Point(48, 171);
            this.label10.Name = "label10";
            this.label10.Size = new System.Drawing.Size(71, 12);
            this.label10.TabIndex = 13;
            this.label10.Text = "Enumeration";
            // 
            // label11
            // 
            this.label11.AutoSize = true;
            this.label11.Location = new System.Drawing.Point(40, 26);
            this.label11.Name = "label11";
            this.label11.Size = new System.Drawing.Size(47, 12);
            this.label11.TabIndex = 18;
            this.label11.Text = "Cameras";
            // 
            // comboBox_DevList
            // 
            this.comboBox_DevList.FormattingEnabled = true;
            this.comboBox_DevList.Location = new System.Drawing.Point(99, 23);
            this.comboBox_DevList.Name = "comboBox_DevList";
            this.comboBox_DevList.Size = new System.Drawing.Size(262, 20);
            this.comboBox_DevList.TabIndex = 19;
            // 
            // textBox_Model
            // 
            this.textBox_Model.Location = new System.Drawing.Point(278, 131);
            this.textBox_Model.Name = "textBox_Model";
            this.textBox_Model.Size = new System.Drawing.Size(121, 21);
            this.textBox_Model.TabIndex = 20;
            // 
            // Form1
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 12F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(480, 405);
            this.Controls.Add(this.textBox_Model);
            this.Controls.Add(this.comboBox_DevList);
            this.Controls.Add(this.label11);
            this.Controls.Add(this.label6);
            this.Controls.Add(this.label7);
            this.Controls.Add(this.label8);
            this.Controls.Add(this.label9);
            this.Controls.Add(this.label10);
            this.Controls.Add(this.comboBox_SharpnessAuto);
            this.Controls.Add(this.label5);
            this.Controls.Add(this.textBox_ExposureTime);
            this.Controls.Add(this.label4);
            this.Controls.Add(this.textBox_AcquisitionFrameCount);
            this.Controls.Add(this.label3);
            this.Controls.Add(this.label2);
            this.Controls.Add(this.cmb_PixelFormat);
            this.Controls.Add(this.label1);
            this.Controls.Add(this.btnClose);
            this.Controls.Add(this.btnOpen);
            this.Name = "Form1";
            this.Text = "CommonInterface";
            this.Shown += new System.EventHandler(this.Form1_Shown);
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion

        private System.Windows.Forms.Button btnOpen;
        private System.Windows.Forms.Button btnClose;
        private System.Windows.Forms.Label label1;
        private System.Windows.Forms.ComboBox cmb_PixelFormat;
        private System.Windows.Forms.Label label2;
        private System.Windows.Forms.Label label3;
        private System.Windows.Forms.TextBox textBox_AcquisitionFrameCount;
        private System.Windows.Forms.Label label4;
        private System.Windows.Forms.TextBox textBox_ExposureTime;
        private System.Windows.Forms.Label label5;
        private System.Windows.Forms.ComboBox comboBox_SharpnessAuto;
        private System.Windows.Forms.Label label6;
        private System.Windows.Forms.Label label7;
        private System.Windows.Forms.Label label8;
        private System.Windows.Forms.Label label9;
        private System.Windows.Forms.Label label10;
        private System.Windows.Forms.Label label11;
        private System.Windows.Forms.ComboBox comboBox_DevList;
        private System.Windows.Forms.TextBox textBox_Model;
    }
}

