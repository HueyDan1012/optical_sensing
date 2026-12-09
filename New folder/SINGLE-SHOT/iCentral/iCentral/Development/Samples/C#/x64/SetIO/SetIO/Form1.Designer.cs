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
            this.lblLineSelector = new System.Windows.Forms.Label();
            this.cmb_LineSelector = new System.Windows.Forms.ComboBox();
            this.lblLineMode = new System.Windows.Forms.Label();
            this.cmb_LineMode = new System.Windows.Forms.ComboBox();
            this.label11 = new System.Windows.Forms.Label();
            this.comboBox_DevList = new System.Windows.Forms.ComboBox();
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
            // lblLineSelector
            // 
            this.lblLineSelector.AutoSize = true;
            this.lblLineSelector.Location = new System.Drawing.Point(76, 136);
            this.lblLineSelector.Name = "lblLineSelector";
            this.lblLineSelector.Size = new System.Drawing.Size(89, 12);
            this.lblLineSelector.TabIndex = 3;
            this.lblLineSelector.Text = "LineSelector：";
            // 
            // cmb_LineSelector
            // 
            this.cmb_LineSelector.FormattingEnabled = true;
            this.cmb_LineSelector.Location = new System.Drawing.Point(221, 134);
            this.cmb_LineSelector.Name = "cmb_LineSelector";
            this.cmb_LineSelector.Size = new System.Drawing.Size(121, 20);
            this.cmb_LineSelector.TabIndex = 4;
            // 
            // lblLineMode
            // 
            this.lblLineMode.AutoSize = true;
            this.lblLineMode.Location = new System.Drawing.Point(76, 182);
            this.lblLineMode.Name = "lblLineMode";
            this.lblLineMode.Size = new System.Drawing.Size(65, 12);
            this.lblLineMode.TabIndex = 11;
            this.lblLineMode.Text = "LineMode：";
            // 
            // cmb_LineMode
            // 
            this.cmb_LineMode.FormattingEnabled = true;
            this.cmb_LineMode.Items.AddRange(new object[] {
            "True",
            "False"});
            this.cmb_LineMode.Location = new System.Drawing.Point(221, 177);
            this.cmb_LineMode.Name = "cmb_LineMode";
            this.cmb_LineMode.Size = new System.Drawing.Size(121, 20);
            this.cmb_LineMode.TabIndex = 12;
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
            // Form1
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 12F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(386, 211);
            this.Controls.Add(this.comboBox_DevList);
            this.Controls.Add(this.label11);
            this.Controls.Add(this.cmb_LineMode);
            this.Controls.Add(this.lblLineMode);
            this.Controls.Add(this.cmb_LineSelector);
            this.Controls.Add(this.lblLineSelector);
            this.Controls.Add(this.btnClose);
            this.Controls.Add(this.btnOpen);
            this.Name = "Form1";
            this.Text = "SetIO";
            this.Shown += new System.EventHandler(this.Form1_Shown);
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion

        private System.Windows.Forms.Button btnOpen;
        private System.Windows.Forms.Button btnClose;
        private System.Windows.Forms.Label lblLineSelector;
        private System.Windows.Forms.ComboBox cmb_LineSelector;
        private System.Windows.Forms.Label lblLineMode;
        private System.Windows.Forms.ComboBox cmb_LineMode;
        private System.Windows.Forms.Label label11;
        private System.Windows.Forms.ComboBox comboBox_DevList;
    }
}

