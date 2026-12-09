<?xml version='1.0' encoding='UTF-8'?>
<Project Type="Project" LVVersion="15008000">
	<Item Name="我的电脑" Type="My Computer">
		<Property Name="server.app.propertiesEnabled" Type="Bool">true</Property>
		<Property Name="server.control.propertiesEnabled" Type="Bool">true</Property>
		<Property Name="server.tcp.enabled" Type="Bool">false</Property>
		<Property Name="server.tcp.port" Type="Int">0</Property>
		<Property Name="server.tcp.serviceName" Type="Str">我的电脑/VI服务器</Property>
		<Property Name="server.tcp.serviceName.default" Type="Str">我的电脑/VI服务器</Property>
		<Property Name="server.vi.callsEnabled" Type="Bool">true</Property>
		<Property Name="server.vi.propertiesEnabled" Type="Bool">true</Property>
		<Property Name="specify.custom.address" Type="Bool">false</Property>
		<Item Name="BitmapList.vi" Type="VI" URL="../BitmapList.vi"/>
		<Item Name="CLIDelegate.dll" Type="Document" URL="../Depend/CLIDelegate.dll"/>
		<Item Name="CloseDevice.vi" Type="VI" URL="../CloseDevice.vi"/>
		<Item Name="CloseStream.vi" Type="VI" URL="../CloseStream.vi"/>
		<Item Name="CloseTrigger.vi" Type="VI" URL="../CloseTrigger.vi"/>
		<Item Name="DeviceClosedEvent.vi" Type="VI" URL="../DeviceClosedEvent.vi"/>
		<Item Name="DeviceLostEvent.vi" Type="VI" URL="../DeviceLostEvent.vi"/>
		<Item Name="DeviceOpenEvent.vi" Type="VI" URL="../DeviceOpenEvent.vi"/>
		<Item Name="Discovery.vi" Type="VI" URL="../Discovery.vi"/>
		<Item Name="ExecuteSoftwareTrigger.vi" Type="VI" URL="../ExecuteSoftwareTrigger.vi"/>
		<Item Name="FrameList.vi" Type="VI" URL="../FrameList.vi"/>
		<Item Name="GetEnumParametrize.vi" Type="VI" URL="../GetEnumParametrize.vi"/>
		<Item Name="GetFloatParametrize.vi" Type="VI" URL="../GetFloatParametrize.vi"/>
		<Item Name="ImageGrabEvent.vi" Type="VI" URL="../ImageGrabEvent.vi"/>
		<Item Name="Main.vi" Type="VI" URL="../Main.vi"/>
		<Item Name="OpenDevice.vi" Type="VI" URL="../OpenDevice.vi"/>
		<Item Name="OpenStream.vi" Type="VI" URL="../OpenStream.vi"/>
		<Item Name="OpenTrigger.vi" Type="VI" URL="../OpenTrigger.vi"/>
		<Item Name="SetEnumParametrize.vi" Type="VI" URL="../SetEnumParametrize.vi"/>
		<Item Name="SetFloatParametrize.vi" Type="VI" URL="../SetFloatParametrize.vi"/>
		<Item Name="StartGrabEvent.vi" Type="VI" URL="../StartGrabEvent.vi"/>
		<Item Name="StopGrabEvent.vi" Type="VI" URL="../StopGrabEvent.vi"/>
		<Item Name="依赖关系" Type="Dependencies">
			<Item Name="vi.lib" Type="Folder">
				<Item Name="BuildHelpPath.vi" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/BuildHelpPath.vi"/>
				<Item Name="Calculate Frames per Second.vi" Type="VI" URL="/&lt;vilib&gt;/vision/Calculate Frames per Second.vi"/>
				<Item Name="Check Special Tags.vi" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/Check Special Tags.vi"/>
				<Item Name="Clear Errors.vi" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/Clear Errors.vi"/>
				<Item Name="Color (U64)" Type="VI" URL="/&lt;vilib&gt;/vision/Image Controls.llb/Color (U64)"/>
				<Item Name="Convert property node font to graphics font.vi" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/Convert property node font to graphics font.vi"/>
				<Item Name="Details Display Dialog.vi" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/Details Display Dialog.vi"/>
				<Item Name="DialogType.ctl" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/DialogType.ctl"/>
				<Item Name="DialogTypeEnum.ctl" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/DialogTypeEnum.ctl"/>
				<Item Name="Error Code Database.vi" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/Error Code Database.vi"/>
				<Item Name="ErrWarn.ctl" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/ErrWarn.ctl"/>
				<Item Name="eventvkey.ctl" Type="VI" URL="/&lt;vilib&gt;/event_ctls.llb/eventvkey.ctl"/>
				<Item Name="Find Tag.vi" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/Find Tag.vi"/>
				<Item Name="Format Message String.vi" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/Format Message String.vi"/>
				<Item Name="General Error Handler Core CORE.vi" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/General Error Handler Core CORE.vi"/>
				<Item Name="General Error Handler.vi" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/General Error Handler.vi"/>
				<Item Name="Get String Text Bounds.vi" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/Get String Text Bounds.vi"/>
				<Item Name="Get Text Rect.vi" Type="VI" URL="/&lt;vilib&gt;/picture/picture.llb/Get Text Rect.vi"/>
				<Item Name="GetHelpDir.vi" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/GetHelpDir.vi"/>
				<Item Name="GetRTHostConnectedProp.vi" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/GetRTHostConnectedProp.vi"/>
				<Item Name="Image Type" Type="VI" URL="/&lt;vilib&gt;/vision/Image Controls.llb/Image Type"/>
				<Item Name="IMAQ ArrayToColorImage" Type="VI" URL="/&lt;vilib&gt;/vision/Basics.llb/IMAQ ArrayToColorImage"/>
				<Item Name="IMAQ Create" Type="VI" URL="/&lt;vilib&gt;/vision/Basics.llb/IMAQ Create"/>
				<Item Name="Imaq Dispose" Type="VI" URL="/&lt;vilib&gt;/vision/Basics.llb/Imaq Dispose"/>
				<Item Name="IMAQ Image.ctl" Type="VI" URL="/&lt;vilib&gt;/vision/Image Controls.llb/IMAQ Image.ctl"/>
				<Item Name="Longest Line Length in Pixels.vi" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/Longest Line Length in Pixels.vi"/>
				<Item Name="LVBoundsTypeDef.ctl" Type="VI" URL="/&lt;vilib&gt;/Utility/miscctls.llb/LVBoundsTypeDef.ctl"/>
				<Item Name="LVRectTypeDef.ctl" Type="VI" URL="/&lt;vilib&gt;/Utility/miscctls.llb/LVRectTypeDef.ctl"/>
				<Item Name="Not Found Dialog.vi" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/Not Found Dialog.vi"/>
				<Item Name="Search and Replace Pattern.vi" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/Search and Replace Pattern.vi"/>
				<Item Name="Set Bold Text.vi" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/Set Bold Text.vi"/>
				<Item Name="Set String Value.vi" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/Set String Value.vi"/>
				<Item Name="Simple Error Handler.vi" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/Simple Error Handler.vi"/>
				<Item Name="TagReturnType.ctl" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/TagReturnType.ctl"/>
				<Item Name="Three Button Dialog CORE.vi" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/Three Button Dialog CORE.vi"/>
				<Item Name="Three Button Dialog.vi" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/Three Button Dialog.vi"/>
				<Item Name="To .NET Object.vi" Type="VI" URL="/&lt;vilib&gt;/Platform/dotnet.llb/To .NET Object.vi"/>
				<Item Name="Trim Whitespace.vi" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/Trim Whitespace.vi"/>
				<Item Name="whitespace.ctl" Type="VI" URL="/&lt;vilib&gt;/Utility/error.llb/whitespace.ctl"/>
			</Item>
			<Item Name="GetIntParametrize.vi" Type="VI" URL="../GetIntParametrize.vi"/>
			<Item Name="mscorlib" Type="VI" URL="mscorlib">
				<Property Name="NI.PreserveRelativePath" Type="Bool">true</Property>
			</Item>
			<Item Name="nivision.dll" Type="Document" URL="nivision.dll">
				<Property Name="NI.PreserveRelativePath" Type="Bool">true</Property>
			</Item>
			<Item Name="nivissvc.dll" Type="Document" URL="nivissvc.dll">
				<Property Name="NI.PreserveRelativePath" Type="Bool">true</Property>
			</Item>
			<Item Name="SavePicture.vi" Type="VI" URL="../SavePicture.vi"/>
			<Item Name="SetIntParametrize.vi" Type="VI" URL="../SetIntParametrize.vi"/>
			<Item Name="System.Drawing" Type="Document" URL="System.Drawing">
				<Property Name="NI.PreserveRelativePath" Type="Bool">true</Property>
			</Item>
			<Item Name="System.Windows.Forms" Type="Document" URL="System.Windows.Forms">
				<Property Name="NI.PreserveRelativePath" Type="Bool">true</Property>
			</Item>
			<Item Name="ThridLibray.dll" Type="Document" URL="../Bin/MvDemo/data/ThridLibray.dll"/>
		</Item>
		<Item Name="程序生成规范" Type="Build">
			<Item Name="MvDemo" Type="EXE">
				<Property Name="App_copyErrors" Type="Bool">true</Property>
				<Property Name="App_INI_aliasGUID" Type="Str">{A54005DE-F05B-49D4-985C-723E42D1E9C4}</Property>
				<Property Name="App_INI_GUID" Type="Str">{819F384F-2A61-435F-875D-7ABE3BDD381B}</Property>
				<Property Name="App_serverConfig.httpPort" Type="Int">8002</Property>
				<Property Name="App_winsec.description" Type="Str">http://www.Microsoft.com</Property>
				<Property Name="Bld_autoIncrement" Type="Bool">true</Property>
				<Property Name="Bld_buildCacheID" Type="Str">{47ABE75F-4598-44E2-A395-4F147B8FA57F}</Property>
				<Property Name="Bld_buildSpecName" Type="Str">MvDemo</Property>
				<Property Name="Bld_defaultLanguage" Type="Str">ChineseS</Property>
				<Property Name="Bld_excludeInlineSubVIs" Type="Bool">true</Property>
				<Property Name="Bld_excludeLibraryItems" Type="Bool">true</Property>
				<Property Name="Bld_excludePolymorphicVIs" Type="Bool">true</Property>
				<Property Name="Bld_localDestDir" Type="Path">../Bin/MvDemo</Property>
				<Property Name="Bld_localDestDirType" Type="Str">relativeToProject</Property>
				<Property Name="Bld_modifyLibraryFile" Type="Bool">true</Property>
				<Property Name="Bld_previewCacheID" Type="Str">{D355641A-B927-4BA2-9B32-2C1D52792D2B}</Property>
				<Property Name="Bld_version.build" Type="Int">5</Property>
				<Property Name="Bld_version.major" Type="Int">1</Property>
				<Property Name="Destination[0].destName" Type="Str">MvDemo.exe</Property>
				<Property Name="Destination[0].path" Type="Path">../Bin/MvDemo/MvDemo.exe</Property>
				<Property Name="Destination[0].path.type" Type="Str">relativeToProject</Property>
				<Property Name="Destination[0].preserveHierarchy" Type="Bool">true</Property>
				<Property Name="Destination[0].type" Type="Str">App</Property>
				<Property Name="Destination[1].destName" Type="Str">支持目录</Property>
				<Property Name="Destination[1].path" Type="Path">../Bin/MvDemo/data</Property>
				<Property Name="Destination[1].path.type" Type="Str">relativeToProject</Property>
				<Property Name="DestinationCount" Type="Int">2</Property>
				<Property Name="Exe_actXinfo_enumCLSID[0]" Type="Str">{C5C015FD-72E4-45BE-8D26-DA6E86C9CFA3}</Property>
				<Property Name="Exe_actXinfo_enumCLSID[1]" Type="Str">{ED26674A-0237-4BA7-BC18-CC0F153EBAAC}</Property>
				<Property Name="Exe_actXinfo_enumCLSID[10]" Type="Str">{1F9983E0-6695-48DC-9359-BC365FDEDD92}</Property>
				<Property Name="Exe_actXinfo_enumCLSID[11]" Type="Str">{5B96CC3A-3325-4631-B624-381D517562B7}</Property>
				<Property Name="Exe_actXinfo_enumCLSID[12]" Type="Str">{FE372768-74C7-4DA9-AB91-7781D23100B9}</Property>
				<Property Name="Exe_actXinfo_enumCLSID[13]" Type="Str">{0E9DDABF-3702-46EA-B6DB-5EC2CAA2491C}</Property>
				<Property Name="Exe_actXinfo_enumCLSID[14]" Type="Str">{8D07F786-7BB5-4A07-9D17-543359CCAAC6}</Property>
				<Property Name="Exe_actXinfo_enumCLSID[15]" Type="Str">{0F328F59-2FEC-4BBF-AE08-2390FF7F64FA}</Property>
				<Property Name="Exe_actXinfo_enumCLSID[16]" Type="Str">{04470734-8DBF-4CEB-B501-E7695677F6B6}</Property>
				<Property Name="Exe_actXinfo_enumCLSID[2]" Type="Str">{A89BFB74-98F3-4E62-9F42-F3C39D707D1B}</Property>
				<Property Name="Exe_actXinfo_enumCLSID[3]" Type="Str">{9EDCC7F3-D018-4DA1-958C-632BCE2E5A68}</Property>
				<Property Name="Exe_actXinfo_enumCLSID[4]" Type="Str">{66FDE0B7-314F-45BC-8766-519C70A794C6}</Property>
				<Property Name="Exe_actXinfo_enumCLSID[5]" Type="Str">{F98B9FEE-83EE-4E47-B03B-24F82825CDA5}</Property>
				<Property Name="Exe_actXinfo_enumCLSID[6]" Type="Str">{915A2195-640A-46CB-AC5D-49A9F6B6AAE9}</Property>
				<Property Name="Exe_actXinfo_enumCLSID[7]" Type="Str">{5B455737-5A3D-42A5-BF1A-15A7167A3488}</Property>
				<Property Name="Exe_actXinfo_enumCLSID[8]" Type="Str">{088D71BE-1A39-4DA8-B624-42F592512AA8}</Property>
				<Property Name="Exe_actXinfo_enumCLSID[9]" Type="Str">{1DCF9E58-8D3A-4097-A638-00363BD6026E}</Property>
				<Property Name="Exe_actXinfo_enumCLSIDsCount" Type="Int">17</Property>
				<Property Name="Exe_actXinfo_majorVersion" Type="Int">5</Property>
				<Property Name="Exe_actXinfo_minorVersion" Type="Int">5</Property>
				<Property Name="Exe_actXinfo_objCLSID[0]" Type="Str">{F8C081C1-69C3-492A-9CFF-FE0A307B1916}</Property>
				<Property Name="Exe_actXinfo_objCLSID[1]" Type="Str">{A772F6BB-A8C2-40DF-9504-FB767BAE4012}</Property>
				<Property Name="Exe_actXinfo_objCLSID[10]" Type="Str">{7AE8F950-1518-49E0-97E5-FFE27BC2FC6D}</Property>
				<Property Name="Exe_actXinfo_objCLSID[11]" Type="Str">{6A96F5CA-16AC-476B-9D9D-AAE398662C67}</Property>
				<Property Name="Exe_actXinfo_objCLSID[12]" Type="Str">{65016445-56DC-4FE6-803D-EFDDB9078EC2}</Property>
				<Property Name="Exe_actXinfo_objCLSID[13]" Type="Str">{B5FA769A-EAF9-4DDE-A671-BF03ED35069F}</Property>
				<Property Name="Exe_actXinfo_objCLSID[2]" Type="Str">{6FD82618-31DC-4487-8C99-D95D1BF76C11}</Property>
				<Property Name="Exe_actXinfo_objCLSID[3]" Type="Str">{6E90325E-952E-4D96-B8F9-3E239811AEDE}</Property>
				<Property Name="Exe_actXinfo_objCLSID[4]" Type="Str">{FB59AACC-BE94-4A97-A118-333D4DD29F37}</Property>
				<Property Name="Exe_actXinfo_objCLSID[5]" Type="Str">{202E44ED-B24A-4253-A4D6-62551885A376}</Property>
				<Property Name="Exe_actXinfo_objCLSID[6]" Type="Str">{0ACD4932-6D34-43CB-821E-413FD8183F66}</Property>
				<Property Name="Exe_actXinfo_objCLSID[7]" Type="Str">{261E225E-70C1-4ECA-95C7-54AE7E28F0BE}</Property>
				<Property Name="Exe_actXinfo_objCLSID[8]" Type="Str">{5226104B-E902-4BD6-B378-B79EF8511ADC}</Property>
				<Property Name="Exe_actXinfo_objCLSID[9]" Type="Str">{2CA182D1-3A45-4078-B8E1-242EFD1CD039}</Property>
				<Property Name="Exe_actXinfo_objCLSIDsCount" Type="Int">14</Property>
				<Property Name="Exe_actXinfo_progIDPrefix" Type="Str">MvDemo</Property>
				<Property Name="Exe_actXServerName" Type="Str">MvDemo</Property>
				<Property Name="Exe_actXServerNameGUID" Type="Str"></Property>
				<Property Name="Source[0].itemID" Type="Str">{BD98B02F-6904-4091-AF84-B113E83728A0}</Property>
				<Property Name="Source[0].type" Type="Str">Container</Property>
				<Property Name="Source[1].destinationIndex" Type="Int">0</Property>
				<Property Name="Source[1].itemID" Type="Ref">/我的电脑/Main.vi</Property>
				<Property Name="Source[1].sourceInclusion" Type="Str">TopLevel</Property>
				<Property Name="Source[1].type" Type="Str">VI</Property>
				<Property Name="SourceCount" Type="Int">2</Property>
				<Property Name="TgtF_companyName" Type="Str">Microsoft</Property>
				<Property Name="TgtF_fileDescription" Type="Str">MvDemo</Property>
				<Property Name="TgtF_internalName" Type="Str">MvDemo</Property>
				<Property Name="TgtF_legalCopyright" Type="Str">版权 2016 Microsoft</Property>
				<Property Name="TgtF_productName" Type="Str">MvDemo</Property>
				<Property Name="TgtF_targetfileGUID" Type="Str">{B80F965B-AE06-48B9-951E-C6110C3F9914}</Property>
				<Property Name="TgtF_targetfileName" Type="Str">MvDemo.exe</Property>
			</Item>
		</Item>
	</Item>
</Project>
