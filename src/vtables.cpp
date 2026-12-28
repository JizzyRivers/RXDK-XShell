// XShell's virtual tables, in the console's order. Objects still have their
// table stored by hand, so the order of the slots is what calls rely on.
//
// XS_SLOT names a function src/ defines, by the console address it replaces.
// XS_ORIGINAL names a function or data item that is still the console's.
#include "vtables.h"

#include "xshell_original.h"

#define XS_SLOT(address) __asm__("_xs_new_" #address)

// Run-time type information, still in the console's data.
extern "C" const char CCommonControl_tableType[] XS_ORIGINAL(00082d40);
extern "C" const char CCompositeControl_tableType[] XS_ORIGINAL(00082d94);
extern "C" const char CStdMenuScreen_tableType[] XS_ORIGINAL(00082e38);
extern "C" const char CPopupHandler_tableType[] XS_ORIGINAL(00082e88);
extern "C" const char CCertToolsMenuScreen_tableType[] XS_ORIGINAL(00082ee0);
extern "C" const char CModalMessageHandler_tableType[] XS_ORIGINAL(00082ef8);
extern "C" const char CModalMessageControl_tableType[] XS_ORIGINAL(00082f70);
extern "C" const char CChooseUtilityPartitionHandler_tableType[] XS_ORIGINAL(00082f88);
extern "C" const char CChooseUtilityPartition_tableType[] XS_ORIGINAL(00082fec);
extern "C" const char CChooseSavedGameTitleDirHandler_tableType[] XS_ORIGINAL(00083004);
extern "C" const char CChooseSavedGameTitleDir_tableType[] XS_ORIGINAL(00083068);
extern "C" const char ValueItem_baseTableDataType[] XS_ORIGINAL(00083180);
extern "C" const char IntegerValue_tableDataType[] XS_ORIGINAL(000831d4);
extern "C" const char ChecksumValue_tableDataType[] XS_ORIGINAL(00083228);
extern "C" const char EepromChecksum_tableDataType[] XS_ORIGINAL(00083280);
extern "C" const char FactoryChecksum_tableDataType[] XS_ORIGINAL(000832d8);
extern "C" const char UserChecksum_tableDataType[] XS_ORIGINAL(00083330);
extern "C" const char EncryptedChecksum_tableDataType[] XS_ORIGINAL(00083388);
extern "C" const char CDateTimeHandler_tableType[] XS_ORIGINAL(000833a0);
extern "C" const char CDateTimeControl_tableType[] XS_ORIGINAL(000833fc);
extern "C" const char CEnumListener_tableType[] XS_ORIGINAL(00083464);
extern "C" const char CEnumEditHandler_tableType[] XS_ORIGINAL(0008347c);
extern "C" const char CEnumEditControl_tableType[] XS_ORIGINAL(000834fc);
extern "C" const char EnumValue_tableDataType[] XS_ORIGINAL(00083550);
extern "C" const char CLaunchMenu_tableType[] XS_ORIGINAL(000835a8);
extern "C" const char CLiveToolsClearConfig_tableType[] XS_ORIGINAL(000835fc);
extern "C" const char CLiveToolsCreateAccount_tableType[] XS_ORIGINAL(00083650);
extern "C" const char CLiveToolsManageAccounts_tableType[] XS_ORIGINAL(000836a8);
extern "C" const char CLiveToolsDeleteAllAccounts_tableType[] XS_ORIGINAL(000836fc);
extern "C" const char CSetUserAccountHandler_tableType[] XS_ORIGINAL(00083714);
extern "C" const char CSetUserAccountCtrl_tableType[] XS_ORIGINAL(00083778);
extern "C" const char CChooseManageAccountHandler_tableType[] XS_ORIGINAL(00083790);
extern "C" const char CChooseManageAccountCtrl_tableType[] XS_ORIGINAL(000837f4);
extern "C" const char PasscodeValue_tableDataType[] XS_ORIGINAL(00083848);
extern "C" const char StringValue_tableDataType[] XS_ORIGINAL(0008389c);
extern "C" const char CMenuSystem_tableType[] XS_ORIGINAL(000838ec);
extern "C" const char CProgressHandler_tableType[] XS_ORIGINAL(00083904);
extern "C" const char CProgressControl_tableType[] XS_ORIGINAL(00083960);
extern "C" const char CMemoryUnitScreen_tableType[] XS_ORIGINAL(000839b4);
extern "C" const char CUnitChooserHandler_tableType[] XS_ORIGINAL(000839cc);
extern "C" const char CUnitChooser_tableType[] XS_ORIGINAL(00083a30);
extern "C" const char CUnitActionsHandler_tableType[] XS_ORIGINAL(00083a48);
extern "C" const char CUnitActions_tableType[] XS_ORIGINAL(00083aac);
extern "C" const char DebugMachineName_tableDataType[] XS_ORIGINAL(00083b50);
extern "C" const char DebugIpConfig_toggleTableDataType[] XS_ORIGINAL(00083b68);
extern "C" const char DebugIpConfig_tableDataType[] XS_ORIGINAL(00083bdc);
extern "C" const char DebugIpAddress_tableDataType[] XS_ORIGINAL(00083c30);
extern "C" const char DebugSubnetMask_tableDataType[] XS_ORIGINAL(00083c84);
extern "C" const char DebugGateway_tableDataType[] XS_ORIGINAL(00083cd8);
extern "C" const char DebugFactoryEA_tableDataType[] XS_ORIGINAL(00083d2c);
extern "C" const char TitleIpConfig_toggleTableDataType[] XS_ORIGINAL(00083d44);
extern "C" const char TitleIpConfig_tableDataType[] XS_ORIGINAL(00083d9c);
extern "C" const char TitleIpAddress_tableDataType[] XS_ORIGINAL(00083df0);
extern "C" const char TitleSubnetMask_tableDataType[] XS_ORIGINAL(00083e44);
extern "C" const char TitleGateway_tableDataType[] XS_ORIGINAL(00083e98);
extern "C" const char TitleDNSConfig_toggleTableDataType[] XS_ORIGINAL(00083eb0);
extern "C" const char TitleDNSConfig_tableDataType[] XS_ORIGINAL(00083f08);
extern "C" const char TitlePrimaryDNS_tableDataType[] XS_ORIGINAL(00083f5c);
extern "C" const char TitleSecondaryDNS_tableDataType[] XS_ORIGINAL(00083fb0);
extern "C" const char TitlePPPOEConfig_toggleTableDataType[] XS_ORIGINAL(00083fc8);
extern "C" const char TitlePPPOEConfig_tableDataType[] XS_ORIGINAL(00084020);
extern "C" const char TitlePPPOEUserName_tableDataType[] XS_ORIGINAL(00084074);
extern "C" const char TitlePPPOEPassword_tableDataType[] XS_ORIGINAL(000840c8);
extern "C" const char TitlePPPOEServiceName_tableDataType[] XS_ORIGINAL(0008411c);
extern "C" const char TitleHostName_tableDataType[] XS_ORIGINAL(00084170);
extern "C" const char TitleMACAddress_tableDataType[] XS_ORIGINAL(000841c4);
extern "C" const char TitleFactoryEA_tableDataType[] XS_ORIGINAL(00084218);
extern "C" const char CPasscodeHandler_tableType[] XS_ORIGINAL(00084230);
extern "C" const char CPasscodeCtrl_tableType[] XS_ORIGINAL(0008428c);
extern "C" const char CProgramItemEntry_tableType[] XS_ORIGINAL(000842f4);
extern "C" const char CProgramItem_tableType[] XS_ORIGINAL(0008436c);
extern "C" const char CSubMenuItem_item_tableType[] XS_ORIGINAL(00084384);
extern "C" const char CSubMenuItem_tableType[] XS_ORIGINAL(000843e0);
extern "C" const char DateTimeValue_tableDataType[] XS_ORIGINAL(00084434);
extern "C" const char TimeZoneValue_tableDataType[] XS_ORIGINAL(0008448c);
extern "C" const char UseDaylightSavings_tableDataType[] XS_ORIGINAL(000844e4);
extern "C" const char AutoLogonValue_tableDataType[] XS_ORIGINAL(0008453c);
extern "C" const char LanguageValue_tableDataType[] XS_ORIGINAL(00084594);
extern "C" const char LauncherLanguageValue_tableDataType[] XS_ORIGINAL(000845ec);
extern "C" const char LauncherViewValue_tableDataType[] XS_ORIGINAL(00084644);
extern "C" const char GameRegionValue_tableDataType[] XS_ORIGINAL(0008469c);
extern "C" const char AvRegionValue_tableDataType[] XS_ORIGINAL(000846f4);
extern "C" const char ScreenFormatValue_tableDataType[] XS_ORIGINAL(0008474c);
extern "C" const char Enable480PValue_tableDataType[] XS_ORIGINAL(000847a4);
extern "C" const char Enable720PValue_tableDataType[] XS_ORIGINAL(000847fc);
extern "C" const char Enable1080IValue_tableDataType[] XS_ORIGINAL(00084854);
extern "C" const char EnablePAL60Value_tableDataType[] XS_ORIGINAL(000848ac);
extern "C" const char SpeakersValue_tableDataType[] XS_ORIGINAL(00084904);
extern "C" const char EnableDolbyDigitalValue_tableDataType[] XS_ORIGINAL(0008495c);
extern "C" const char EnableDTSValue_tableDataType[] XS_ORIGINAL(000849b4);
extern "C" const char CQosTest_tableType[] XS_ORIGINAL(000849cc);
extern "C" const char CQosTestControl_tableType[] XS_ORIGINAL(00084a60);
extern "C" const char CValueMenuScreen_tableType[] XS_ORIGINAL(00084ab4);
extern "C" const char ToggleItem_listenerTableDataType[] XS_ORIGINAL(00084acc);
extern "C" const char ToggleItem_entryTableDataType[] XS_ORIGINAL(00084ae4);
extern "C" const char ToggleItem_controlTableDataType[] XS_ORIGINAL(00084b48);
extern "C" const char ValueItem_listenerTableDataType[] XS_ORIGINAL(00084b60);
extern "C" const char ValueItem_entryTableDataType[] XS_ORIGINAL(00084b78);
extern "C" const char ValueItem_controlTableDataType[] XS_ORIGINAL(00084bdc);
extern "C" const char CKeyboardHandler_tableType[] XS_ORIGINAL(00084bf4);
extern "C" const char CVirtualKeyboard_tableType[] XS_ORIGINAL(00084c50);
extern "C" const char CWipeScreen_tableType[] XS_ORIGINAL(00084ca4);
extern "C" const char CRestoreScreen_tableType[] XS_ORIGINAL(00084cf8);
extern "C" const char CTextControl_tableType[] XS_ORIGINAL(00084d44);
extern "C" const char CListControl_tableType[] XS_ORIGINAL(00084d90);
extern "C" const char CGridControl_tableType[] XS_ORIGINAL(00084ddc);
extern "C" const char CImageControl_tableType[] XS_ORIGINAL(00084e24);
extern "C" const char CBitmapControl_tableType[] XS_ORIGINAL(00084e70);
extern "C" const char CTitleImageControl_tableType[] XS_ORIGINAL(00084ebc);
extern "C" const char CTextureImageControl_tableType[] XS_ORIGINAL(00084f08);
extern "C" const char CFrameControl_tableType[] XS_ORIGINAL(00084f50);

// The addresses are only taken, never called through these declarations.
extern "C" void CAutoLogonValue_DeletingDestructor() XS_SLOT(00022ebe);
extern "C" void CAutoLogonValue_GetBody() XS_SLOT(000222b7);
extern "C" void CAutoLogonValue_SetBody() XS_SLOT(000222d5);
extern "C" void CAutoLogonValue_StateBody() XS_SLOT(00022ebb);
extern "C" void CAvRegionValue_DeletingDestructor() XS_SLOT(000231bb);
extern "C" void CAvRegionValue_GetBody() XS_SLOT(000225b0);
extern "C" void CAvRegionValue_SetBody() XS_SLOT(00022a3c);
extern "C" void CAvRegionValue_StateBody() XS_SLOT(000231b8);
extern "C" void CBitmapControl_CreateChildrenBody() XS_SLOT(000a64e0);
extern "C" void CBitmapControl_DeletingDestructor() XS_SLOT(000a64b0);
extern "C" void CBitmapControl_LoadTextureBody() XS_SLOT(000a65c0);
extern "C" void CCertToolsMenuScreen_DeletingDestructor() XS_SLOT(00014727);
extern "C" void CCertToolsMenuScreen_GetButtonHintBody() XS_SLOT(00012888);
extern "C" void CCertToolsMenuScreen_HandleButtonBody() XS_SLOT(00014bb2);
extern "C" void CCertToolsMenuScreen_InitBody() XS_SLOT(0001286d);
extern "C" void CCertToolsMenuScreen_OnPopupResultBody() XS_SLOT(00014535);
extern "C" void CCertToolsMenuScreen_RefreshBody() XS_SLOT(00013241);
extern "C" void CCertToolsMenuScreen_UpdateHighlightBody() XS_SLOT(00013472);
extern "C" void CChecksumValue_FormatBody() XS_SLOT(00014975);
extern "C" void CChecksumValue_HandlerBody() XS_SLOT(000149b7);
extern "C" void CChecksumValue_ResetBody() XS_SLOT(000149ba);
extern "C" void CChecksumValue_SetTextBody() XS_SLOT(000149ae);
extern "C" void CChecksumValue_StateBody() XS_SLOT(000149b3);
extern "C" void CChooseAccountOptionHandler_RefreshBody() XS_SLOT(00018fa3);
extern "C" void CChooseManageAccountOptionCtrl_DeletingDestructor() XS_SLOT(00019bbd);
extern "C" void CChooseSavedGameTitleDir_DeletingDestructor() XS_SLOT(000132df);
extern "C" void CChooseUtilityPartition_DeletingDestructor() XS_SLOT(0001326f);
extern "C" void CCommonControl_DeletingDestructor() XS_SLOT(00012a4f);
extern "C" void CCommonControl_HandleInputBody() XS_SLOT(00012a27);
extern "C" void CCommonControl_InitBody() XS_SLOT(000a26d0);
extern "C" void CCommonControl_MoveBody() XS_SLOT(000a2890);
extern "C" void CCommonControl_SetBoundsBody() XS_SLOT(000a2850);
extern "C" void CCommonControl_SetFlag2Body() XS_SLOT(000a29a0);
extern "C" void CCommonControl_SetFlag4Body() XS_SLOT(000a29e0);
extern "C" void CCommonControl_SetHeightBody() XS_SLOT(000a2970);
extern "C" void CCommonControl_SetOriginBody() XS_SLOT(00012a2a);
extern "C" void CCommonControl_SetVisibleBody() XS_SLOT(000a2a20);
extern "C" void CCommonControl_SetWidthBody() XS_SLOT(000a2940);
extern "C" void CCommonControl_UpdateScreenRectBody() XS_SLOT(000a2780);
extern "C" void CCompositeControl_CreateChildrenBody() XS_SLOT(000a2b20);
extern "C" void CCompositeControl_DeletingDestructor() XS_SLOT(00012aa1);
extern "C" void CCompositeControl_DrawBody() XS_SLOT(000a2c70);
extern "C" void CCompositeControl_FindChildBody() XS_SLOT(000a2d20);
extern "C" void CCompositeControl_FirstChildBody() XS_SLOT(00012a96);
extern "C" void CCompositeControl_HandleInputBody() XS_SLOT(000a2c30);
extern "C" void CCompositeControl_InsertChildBody() XS_SLOT(000a2d70);
extern "C" void CCompositeControl_LastChildBody() XS_SLOT(00012a9a);
extern "C" void CCompositeControl_LayoutChildrenBody() XS_SLOT(000a2fb0);
extern "C" void CCompositeControl_MoveBody() XS_SLOT(000a2ea0);
extern "C" void CCompositeControl_NextChildBody() XS_SLOT(000a2ce0);
extern "C" void CCompositeControl_OnChildVisibilityBody() XS_SLOT(00012a9e);
extern "C" void CCompositeControl_RemoveChildBody() XS_SLOT(000a2e20);
extern "C" void CCompositeControl_SetBoundsBody() XS_SLOT(000a2f30);
extern "C" void CCompositeControl_SetFlag2Body() XS_SLOT(000a2ff0);
extern "C" void CCompositeControl_SetFlag4Body() XS_SLOT(000a3090);
extern "C" void CCompositeControl_SetHeightBody() XS_SLOT(000a2f00);
extern "C" void CCompositeControl_SetOriginBody() XS_SLOT(000a2f60);
extern "C" void CCompositeControl_SetVisibleBody() XS_SLOT(000a3040);
extern "C" void CCompositeControl_SetWidthBody() XS_SLOT(000a2ed0);
extern "C" void CDateTimeControl_DeletingDestructor() XS_SLOT(00015b21);
extern "C" void CDateTimeHandler_GetButtonHintBody() XS_SLOT(00015842);
extern "C" void CDateTimeHandler_HandleButtonBody() XS_SLOT(00015e38);
extern "C" void CDateTimeHandler_RefreshBody() XS_SLOT(00015af6);
extern "C" void CDateTimeValue_DeletingDestructor() XS_SLOT(00022bd6);
extern "C" void CDateTimeValue_FormatBody() XS_SLOT(000228ed);
extern "C" void CDateTimeValue_HandlerBody() XS_SLOT(00021f49);
extern "C" void CDateTimeValue_ResetBody() XS_SLOT(000221bb);
extern "C" void CDateTimeValue_SetTextBody() XS_SLOT(00021f44);
extern "C" void CDateTimeValue_StateBody() XS_SLOT(00022bd3);
extern "C" void CDebugFactoryEA_FormatBody() XS_SLOT(0001e75a);
extern "C" void CDebugFactoryEA_HandlerBody() XS_SLOT(0001f588);
extern "C" void CDebugFactoryEA_SetTextBody() XS_SLOT(0001f57f);
extern "C" void CDebugFactoryEA_StateBody() XS_SLOT(0001f584);
extern "C" void CDebugGateway_FormatBody() XS_SLOT(0001e74e);
extern "C" void CDebugGateway_HandlerBody() XS_SLOT(0001f042);
extern "C" void CDebugGateway_SetTextBody() XS_SLOT(0001f01a);
extern "C" void CDebugGateway_StateBody() XS_SLOT(0001f519);
extern "C" void CDebugIpAddress_FormatBody() XS_SLOT(0001e736);
extern "C" void CDebugIpAddress_HandlerBody() XS_SLOT(0001ef70);
extern "C" void CDebugIpAddress_SetTextBody() XS_SLOT(0001ef48);
extern "C" void CDebugIpAddress_StateBody() XS_SLOT(0001f443);
extern "C" void CDebugIpConfig_FormatBody() XS_SLOT(0001e6d9);
extern "C" void CDebugIpConfig_HandlerBody() XS_SLOT(0001e72c);
extern "C" void CDebugIpConfig_SetTextBody() XS_SLOT(0001e727);
extern "C" void CDebugIpConfig_StateBody() XS_SLOT(0001f3e4);
extern "C" void CDebugMachineName_FormatBody() XS_SLOT(0001e6c0);
extern "C" void CDebugMachineName_HandlerBody() XS_SLOT(0001eebe);
extern "C" void CDebugMachineName_ResetBody() XS_SLOT(0001e6cc);
extern "C" void CDebugMachineName_SetTextBody() XS_SLOT(0001ee96);
extern "C" void CDebugMachineName_StateBody() XS_SLOT(0001f378);
extern "C" void CDebugSubnetMask_FormatBody() XS_SLOT(0001e742);
extern "C" void CDebugSubnetMask_HandlerBody() XS_SLOT(0001efd9);
extern "C" void CDebugSubnetMask_SetTextBody() XS_SLOT(0001efb1);
extern "C" void CDebugSubnetMask_StateBody() XS_SLOT(0001f4ae);
extern "C" void CDefaultPopupHandler_DeletingDestructor() XS_SLOT(00012bae);
extern "C" void CDefaultPopupHandler_RefreshBody() XS_SLOT(00012b8e);
extern "C" void CDefaultPopupHandler_Slot3Body() XS_SLOT(00012b84);
extern "C" void CDefaultPopupHandler_Slot4Body() XS_SLOT(00012b87);
extern "C" void CDefaultPopupHandler_Slot5Body() XS_SLOT(00012b8a);
extern "C" void CDefaultPopupHandler_Slot7Body() XS_SLOT(00012ba8);
extern "C" void CDefaultPopupHandler_Slot8Body() XS_SLOT(00012bab);
extern "C" void CEEPROMChecksum_SumBody() XS_SLOT(000149e6);
extern "C" void CEnable1080IValue_DeletingDestructor() XS_SLOT(00023417);
extern "C" void CEnable1080IValue_GetBody() XS_SLOT(0002272b);
extern "C" void CEnable1080IValue_SetBody() XS_SLOT(00022744);
extern "C" void CEnable1080IValue_StateBody() XS_SLOT(00023414);
extern "C" void CEnable480PValue_DeletingDestructor() XS_SLOT(000232e9);
extern "C" void CEnable480PValue_GetBody() XS_SLOT(00022681);
extern "C" void CEnable480PValue_SetBody() XS_SLOT(0002269a);
extern "C" void CEnable480PValue_StateBody() XS_SLOT(000232e6);
extern "C" void CEnable720PValue_DeletingDestructor() XS_SLOT(00023380);
extern "C" void CEnable720PValue_GetBody() XS_SLOT(000226d6);
extern "C" void CEnable720PValue_SetBody() XS_SLOT(000226ef);
extern "C" void CEnable720PValue_StateBody() XS_SLOT(0002337d);
extern "C" void CEnableDTSValue_DeletingDestructor() XS_SLOT(0002366d);
extern "C" void CEnableDTSValue_GetBody() XS_SLOT(00022877);
extern "C" void CEnableDTSValue_SetBody() XS_SLOT(00022890);
extern "C" void CEnableDTSValue_StateBody() XS_SLOT(0002366a);
extern "C" void CEnableDolbyDigitalValue_DeletingDestructor() XS_SLOT(000235d9);
extern "C" void CEnableDolbyDigitalValue_GetBody() XS_SLOT(00022822);
extern "C" void CEnableDolbyDigitalValue_SetBody() XS_SLOT(0002283b);
extern "C" void CEnableDolbyDigitalValue_StateBody() XS_SLOT(000235d6);
extern "C" void CEnablePAL60Value_DeletingDestructor() XS_SLOT(000234ae);
extern "C" void CEnablePAL60Value_GetBody() XS_SLOT(00022780);
extern "C" void CEnablePAL60Value_SetBody() XS_SLOT(00022ae7);
extern "C" void CEnablePAL60Value_StateBody() XS_SLOT(000234ab);
extern "C" void CEncryptedChecksum_SumBody() XS_SLOT(00014a85);
extern "C" void CEnumEditControl_DeletingDestructor() XS_SLOT(000164c9);
extern "C" void CEnumEditControl_HandleInputBody() XS_SLOT(0001642e);
extern "C" void CEnumEditHandler_GetButtonHintBody() XS_SLOT(00016001);
extern "C" void CEnumEditHandler_HandleButtonBody() XS_SLOT(000162db);
extern "C" void CEnumEditHandler_RefreshBody() XS_SLOT(00016403);
extern "C" void CEnumEditHandler_Slot3Body() XS_SLOT(00016156);
extern "C" void CEnumEditHandler_Slot4Body() XS_SLOT(00016187);
extern "C" void CEnumListener_ChangedBody() XS_SLOT(0001619d);
extern "C" void CEnumListener_IgnoredBody() XS_SLOT(000161b5);
extern "C" void CEnumListener_OtherChangedBody() XS_SLOT(000161a9);
extern "C" void CEnumValueItem_DeletingDestructor() XS_SLOT(00016595);
extern "C" void CEnumValueItem_FormatBody() XS_SLOT(00015f43);
extern "C" void CEnumValueItem_HandlerBody() XS_SLOT(000161b8);
extern "C" void CEnumValueItem_SetTextBody() XS_SLOT(00016590);
extern "C" void CFactoryChecksum_SumBody() XS_SLOT(00014a1b);
extern "C" void CFrameControl_CreateChildrenBody() XS_SLOT(000a3a70);
extern "C" void CFrameControl_DeletingDestructor() XS_SLOT(000a8960);
extern "C" void CFrameControl_DrawBody() XS_SLOT(000a3f20);
extern "C" void CFrameControl_SetOriginBody() XS_SLOT(000a3b00);
extern "C" void CFrameControl_UpdateScreenRectBody() XS_SLOT(000a3f00);
extern "C" void CGameRegionValue_DeletingDestructor() XS_SLOT(00023124);
extern "C" void CGameRegionValue_FormatBody() XS_SLOT(00022527);
extern "C" void CGameRegionValue_GetBody() XS_SLOT(000225a4);
extern "C" void CGameRegionValue_SetBody() XS_SLOT(000229d1);
extern "C" void CGameRegionValue_StateBody() XS_SLOT(00023121);
extern "C" void CGridControl_CreateChildrenBody() XS_SLOT(000a5260);
extern "C" void CGridControl_DeletingDestructor() XS_SLOT(000a5230);
extern "C" void CGridControl_DrawBody() XS_SLOT(000a5510);
extern "C" void CGridControl_HandleInputBody() XS_SLOT(000a5460);
extern "C" void CGridControl_LayoutChildrenBody() XS_SLOT(000a54e0);
extern "C" void CGridControl_SetOriginBody() XS_SLOT(000a54a0);
extern "C" void CHardDisk_CreateSaveBody() XS_SLOT(0009c51a);
extern "C" void CHardDisk_DeletingDestructor() XS_SLOT(0009c75b);
extern "C" void CHardDisk_MountTitleIdBody() XS_SLOT(0009c586);
extern "C" void CHardDisk_MountTitleWideBody() XS_SLOT(0009c460);
extern "C" void CImageControl_DeletingDestructor() XS_SLOT(000a59b0);
extern "C" void CImageControl_DrawBody() XS_SLOT(000a60e0);
extern "C" void CImageControl_LayoutBody() XS_SLOT(000a5a30);
extern "C" void CImageControl_SetOriginBody() XS_SLOT(000a5a00);
extern "C" void CImageControl_UpdateScreenRectBody() XS_SLOT(000a59e0);
extern "C" void CIntegerValue_CaptionBody() XS_SLOT(00024b78);
extern "C" void CIntegerValue_CheckTextBody() XS_SLOT(00024f3a);
extern "C" void CIntegerValue_FormatBody() XS_SLOT(000240f8);
extern "C" void CIntegerValue_HandlerBody() XS_SLOT(000247fa);
extern "C" void CIntegerValue_ResetBody() XS_SLOT(00014842);
extern "C" void CIntegerValue_SetBody() XS_SLOT(00024159);
extern "C" void CIntegerValue_SetTextBody() XS_SLOT(00024f07);
extern "C" void CIntegerValue_StateBody() XS_SLOT(0001483f);
extern "C" void CIntegerValue_ValueBody() XS_SLOT(00024155);
extern "C" void CKeyboardHandler_DeletingDestructor() XS_SLOT(000862b0);
extern "C" void CKeyboardHandler_GetButtonHintBody() XS_SLOT(00026308);
extern "C" void CKeyboardHandler_HandleButtonBody() XS_SLOT(0002680d);
extern "C" void CKeyboardHandler_RefreshBody() XS_SLOT(0002638b);
extern "C" void CLanguageValue_DeletingDestructor() XS_SLOT(00022f5f);
extern "C" void CLanguageValue_FormatBody() XS_SLOT(00022331);
extern "C" void CLanguageValue_GetBody() XS_SLOT(000223a6);
extern "C" void CLanguageValue_ResetBody() XS_SLOT(00022f55);
extern "C" void CLanguageValue_SetBody() XS_SLOT(000223f0);
extern "C" void CLanguageValue_StateBody() XS_SLOT(00022f52);
extern "C" void CLaunchMenu_DeletingDestructor() XS_SLOT(00016b46);
extern "C" void CLaunchMenu_GetButtonHintBody() XS_SLOT(00016656);
extern "C" void CLaunchMenu_HandleButtonBody() XS_SLOT(00016fe7);
extern "C" void CLaunchMenu_HandleInputBody() XS_SLOT(000165e0);
extern "C" void CLaunchMenu_InitBody() XS_SLOT(00016f14);
extern "C" void CLaunchMenu_OnEnterBody() XS_SLOT(00016aa5);
extern "C" void CLaunchMenu_Slot15Body() XS_SLOT(000168ac);
extern "C" void CLauncherLanguageValue_DeletingDestructor() XS_SLOT(00022ff6);
extern "C" void CLauncherLanguageValue_FormatBody() XS_SLOT(00022934);
extern "C" void CLauncherLanguageValue_GetBody() XS_SLOT(00022971);
extern "C" void CLauncherLanguageValue_ResetBody() XS_SLOT(0002248e);
extern "C" void CLauncherLanguageValue_SetBody() XS_SLOT(00022461);
extern "C" void CLauncherLanguageValue_StateBody() XS_SLOT(00022ff3);
extern "C" void CLauncherViewValue_DeletingDestructor() XS_SLOT(0002308d);
extern "C" void CLauncherViewValue_FormatBody() XS_SLOT(000224b2);
extern "C" void CLauncherViewValue_GetBody() XS_SLOT(000229bc);
extern "C" void CLauncherViewValue_SetBody() XS_SLOT(000224f8);
extern "C" void CLauncherViewValue_StateBody() XS_SLOT(0002308a);
extern "C" void CListControl_CreateChildrenBody() XS_SLOT(000a44f0);
extern "C" void CListControl_DeletingDestructor() XS_SLOT(000a44c0);
extern "C" void CListControl_DrawBody() XS_SLOT(000a4890);
extern "C" void CListControl_HandleInputBody() XS_SLOT(000a4610);
extern "C" void CListControl_InsertChildBody() XS_SLOT(000a4ad0);
extern "C" void CListControl_LayoutChildrenBody() XS_SLOT(000a4690);
extern "C" void CListControl_OnChildVisibilityBody() XS_SLOT(000a4c80);
extern "C" void CListControl_RemoveChildBody() XS_SLOT(000a4bc0);
extern "C" void CListControl_SetOriginBody() XS_SLOT(000a4650);
extern "C" void CListControl_UpdateScreenRectBody() XS_SLOT(000a46c0);
extern "C" void CLiveToolsClearConfig_DrawBody() XS_SLOT(0001828d);
extern "C" void CLiveToolsClearConfig_GetButtonHintBody() XS_SLOT(00018288);
extern "C" void CLiveToolsClearConfig_HandleButtonBody() XS_SLOT(00018283);
extern "C" void CLiveToolsClearConfig_HandleInputBody() XS_SLOT(00018290);
extern "C" void CLiveToolsClearConfig_OnEnterBody() XS_SLOT(0001846e);
extern "C" void CLiveToolsClearConfig_OnPopupResultBody() XS_SLOT(0001a73b);
extern "C" void CLiveToolsCreateAccount_DrawBody() XS_SLOT(000182b9);
extern "C" void CLiveToolsCreateAccount_GetButtonHintBody() XS_SLOT(000182b4);
extern "C" void CLiveToolsCreateAccount_HandleButtonBody() XS_SLOT(000182af);
extern "C" void CLiveToolsCreateAccount_HandleInputBody() XS_SLOT(000182bc);
extern "C" void CLiveToolsCreateAccount_OnEnterBody() XS_SLOT(0001a89d);
extern "C" void CLiveToolsCreateAccount_OnPopupResultBody() XS_SLOT(0001a661);
extern "C" void CLiveToolsDeleteAllAccounts_DrawBody() XS_SLOT(00018426);
extern "C" void CLiveToolsDeleteAllAccounts_GetButtonHintBody() XS_SLOT(00018421);
extern "C" void CLiveToolsDeleteAllAccounts_HandleButtonBody() XS_SLOT(0001841c);
extern "C" void CLiveToolsDeleteAllAccounts_HandleInputBody() XS_SLOT(00018429);
extern "C" void CLiveToolsDeleteAllAccounts_OnEnterBody() XS_SLOT(0001903f);
extern "C" void CLiveToolsDeleteAllAccounts_OnPopupResultBody() XS_SLOT(00019c0a);
extern "C" void CLiveToolsManageAccounts_DeletingDestructor() XS_SLOT(000183a3);
extern "C" void CLiveToolsManageAccounts_GetButtonHintBody() XS_SLOT(00017b33);
extern "C" void CLiveToolsManageAccounts_HandleButtonBody() XS_SLOT(000193fb);
extern "C" void CLiveToolsManageAccounts_HandleInputBody() XS_SLOT(00019c6d);
extern "C" void CLiveToolsManageAccounts_InitBody() XS_SLOT(00017ae0);
extern "C" void CLiveToolsManageAccounts_OnEnterBody() XS_SLOT(00019c51);
extern "C" void CLiveToolsManageAccounts_OnLeaveBody() XS_SLOT(000187a4);
extern "C" void CLiveToolsManageAccounts_OnPopupResultBody() XS_SLOT(00019cf7);
extern "C" void CLiveToolsManageAccounts_RefreshBody() XS_SLOT(000186c3);
extern "C" void CLiveToolsManageAccounts_UpdateHighlightBody() XS_SLOT(00019441);
extern "C" void CMemoryUnitScreen_DrawBody() XS_SLOT(0001cd97);
extern "C" void CMemoryUnitScreen_GetButtonHintBody() XS_SLOT(0001cd92);
extern "C" void CMemoryUnitScreen_HandleButtonBody() XS_SLOT(0001cd8d);
extern "C" void CMemoryUnitScreen_HandleInputBody() XS_SLOT(0001d3cd);
extern "C" void CMemoryUnitScreen_OnEnterBody() XS_SLOT(0001d318);
extern "C" void CMemoryUnitScreen_OnPopupResultBody() XS_SLOT(0001dac8);
extern "C" void CMemoryUnit_DeletingDestructor() XS_SLOT(0009e09e);
extern "C" void CMemoryUnit_FreeBlocksIfMounted() XS_SLOT(0009df3b);
extern "C" void CMemoryUnit_MountAsTitle() XS_SLOT(0009e23b);
extern "C" void CMemoryUnit_MountAsTitleId() XS_SLOT(0009e2cf);
extern "C" void CMemoryUnit_MountAsTitleWide() XS_SLOT(0009e285);
extern "C" void CMemoryUnit_Remount() XS_SLOT(0009e226);
extern "C" void CMemoryUnit_TotalBlocksIfMounted() XS_SLOT(0009df2d);
extern "C" void CMenuScreen_OnEnterBody() XS_SLOT(00012afc);
extern "C" void CMenuScreen_OnLeaveBody() XS_SLOT(00012afd);
extern "C" void CMenuScreen_OnPopupResultBody() XS_SLOT(00012b1b);
extern "C" void CMenuScreen_ParentBody() XS_SLOT(00012aec);
extern "C" void CMenuScreen_SetParentBody() XS_SLOT(00012af0);
extern "C" void CMenuScreen_SetTitleBody() XS_SLOT(0001b857);
extern "C" void CMenuScreen_Slot11Body() XS_SLOT(00012b18);
extern "C" void CMenuScreen_Slot15Body() XS_SLOT(00012b24);
extern "C" void CMenuScreen_TitleBody() XS_SLOT(00012ae8);
extern "C" void CMenuSystem_BackBody() XS_SLOT(0001ab97);
extern "C" void CMenuSystem_DrawBody() XS_SLOT(0001b6ed);
extern "C" void CMenuSystem_GetButtonHintBody() XS_SLOT(0001abc1);
extern "C" void CMenuSystem_HandleButtonBody() XS_SLOT(0001b68b);
extern "C" void CMenuSystem_HandleInputBody() XS_SLOT(0001b717);
extern "C" void CMenuSystem_HandlePadsBody() XS_SLOT(0001b36f);
extern "C" void CMenuSystem_SetScreenBody() XS_SLOT(0001b755);
extern "C" void CModalMessageControl_DeletingDestructor() XS_SLOT(0001321e);
extern "C" void CModalMessageControl_SelectionChangedBody() XS_SLOT(00013214);
extern "C" void CModalMessageHandler_GetButtonHintBody() XS_SLOT(0001bc41);
extern "C" void CModalMessageHandler_HandleButtonBody() XS_SLOT(0001bba6);
extern "C" void CModalMessageHandler_Slot3Body() XS_SLOT(0001bc94);
extern "C" void CModalMessageHandler_Slot4Body() XS_SLOT(0001bca6);
extern "C" void CPasscodeCtrl_DeletingDestructor() XS_SLOT(00020181);
extern "C" void CPasscodeHandler_GetButtonHintBody() XS_SLOT(0001ff7d);
extern "C" void CPasscodeHandler_HandleButtonBody() XS_SLOT(0002026e);
extern "C" void CPasscodeHandler_RefreshBody() XS_SLOT(000203d6);
extern "C" void CPasscodeValue_DeletingDestructor() XS_SLOT(0001a7ea);
extern "C" void CPasscodeValue_FormatBody() XS_SLOT(0001a7e0);
extern "C" void CPasscodeValue_HandlerBody() XS_SLOT(00020417);
extern "C" void CPasscodeValue_ResetBody() XS_SLOT(0001a7dd);
extern "C" void CPasscodeValue_SetTextBody() XS_SLOT(0001a7e5);
extern "C" void CPasscodeValue_StateBody() XS_SLOT(0001a7da);
extern "C" void CProgramItemEntry_GetButtonHintBody() XS_SLOT(000205bc);
extern "C" void CProgramItemEntry_HandleButtonBody() XS_SLOT(0002141f);
extern "C" void CProgramItemEntry_HighlightedBody() XS_SLOT(000218a9);
extern "C" void CProgramItemEntry_SetScreenBody() XS_SLOT(00020756);
extern "C" void CProgramItem_DeletingDestructor() XS_SLOT(00020b8f);
extern "C" void CProgressControl_DeletingDestructor() XS_SLOT(0001c439);
extern "C" void CProgressControl_HandleInputBody() XS_SLOT(0001bf39);
extern "C" void CProgressHandler_GetButtonHintBody() XS_SLOT(0001b12b);
extern "C" void CProgressHandler_HandleButtonBody() XS_SLOT(0001b0fb);
extern "C" void CProgressHandler_InputBody() XS_SLOT(0001c2c3);
extern "C" void CQosTest_GetButtonHintBody() XS_SLOT(00023aaa);
extern "C" void CQosTest_HandleButtonBody() XS_SLOT(00023d5b);
extern "C" void CQosTest_RefreshBody() XS_SLOT(00023bb4);
extern "C" void CQosTest_UnusedBody() XS_SLOT(00023b0f);
extern "C" void CSavedTitleHandler_RefreshBody() XS_SLOT(000131a4);
extern "C" void CScreenFormatValue_DeletingDestructor() XS_SLOT(00023252);
extern "C" void CScreenFormatValue_GetBody() XS_SLOT(000225f9);
extern "C" void CScreenFormatValue_SetBody() XS_SLOT(00022633);
extern "C" void CScreenFormatValue_StateBody() XS_SLOT(0002324f);
extern "C" void CSetUserAccountCtrl_DeletingDestructor() XS_SLOT(00019b76);
extern "C" void CSetUserAccountCtrl_SelectionChangedBody() XS_SLOT(00018064);
extern "C" void CSetUserAccountHandler_RefreshBody() XS_SLOT(00018cc1);
extern "C" void CSpeakersValue_DeletingDestructor() XS_SLOT(00023545);
extern "C" void CSpeakersValue_GetBody() XS_SLOT(00022799);
extern "C" void CSpeakersValue_SetBody() XS_SLOT(000227c7);
extern "C" void CSpeakersValue_StateBody() XS_SLOT(00023542);
extern "C" void CStdMenuScreen_DeletingDestructor() XS_SLOT(00012b5a);
extern "C" void CStdMenuScreen_DrawBody() XS_SLOT(0001ad82);
extern "C" void CStdMenuScreen_GetButtonHintBody() XS_SLOT(0001ad96);
extern "C" void CStdMenuScreen_HandleButtonBody() XS_SLOT(0001ba90);
extern "C" void CStdMenuScreen_HandleInputBody() XS_SLOT(0001ad8c);
extern "C" void CStdMenuScreen_InitBody() XS_SLOT(0001b94e);
extern "C" void CStdMenuScreen_RefreshBody() XS_SLOT(0001ad4d);
extern "C" void CStdMenuScreen_Slot13Body() XS_SLOT(0001bb7e);
extern "C" void CStdMenuScreen_Slot14Body() XS_SLOT(0001bb90);
extern "C" void CStdMenuScreen_UpdateHighlightBody() XS_SLOT(0001adfb);
extern "C" void CStorage_CancelledBody() XS_SLOT(0009d948);
extern "C" void CStorage_ClearStartBody() XS_SLOT(0009cd6d);
extern "C" void CStorage_CopyImagesBody() XS_SLOT(0009cb51);
extern "C" void CStorage_CopyNameBody() XS_SLOT(0009d8a5);
extern "C" void CStorage_CopyTreeBody() XS_SLOT(0009d0ce);
extern "C" void CStorage_CreateEmptyBody() XS_SLOT(0009d6c8);
extern "C" void CStorage_CreateSaveBody() XS_SLOT(0009cc1a);
extern "C" void CStorage_CreateSizedBody() XS_SLOT(0009cf6f);
extern "C" void CStorage_CreateTitleBody() XS_SLOT(0009cabe);
extern "C" void CStorage_DeleteDriveBody() XS_SLOT(0009c7cd);
extern "C" void CStorage_DeleteTreeBody() XS_SLOT(0009d205);
extern "C" void CStorage_DeletingDestructor() XS_SLOT(0009db54);
extern "C" void CStorage_DriveBody() XS_SLOT(0001208e);
extern "C" void CStorage_ExistsBody() XS_SLOT(0009d669);
extern "C" void CStorage_FileSizeBody() XS_SLOT(0009d623);
extern "C" void CStorage_FillBody() XS_SLOT(0009cdff);
extern "C" void CStorage_FragmentFileBody() XS_SLOT(0009d453);
extern "C" void CStorage_FragmentFilesBody() XS_SLOT(0009dbf5);
extern "C" void CStorage_FragmentFolderBody() XS_SLOT(0009d2f9);
extern "C" void CStorage_FragmentStartBody() XS_SLOT(0009d7ad);
extern "C" void CStorage_FreeBlocksBody() XS_SLOT(0009db70);
extern "C" void CStorage_LabelBody() XS_SLOT(00018240);
extern "C" void CStorage_MapBody() XS_SLOT(0009d706);
extern "C" void CStorage_MountTitleBody() XS_SLOT(0009c3a6);
extern "C" void CStorage_ReadSavesBody() XS_SLOT(0009d8e7);
extern "C" void CStorage_ResizeBody() XS_SLOT(0009cfca);
extern "C" void CStorage_SetCancelCheckBody() XS_SLOT(0009d973);
extern "C" void CStorage_SetCancelledBody() XS_SLOT(0009d927);
extern "C" void CStorage_SetDriveBody() XS_SLOT(0009c0ed);
extern "C" void CStorage_TotalBlocksBody() XS_SLOT(0009db87);
extern "C" void CStorage_UnmapBody() XS_SLOT(0009d762);
extern "C" void CStorage_UnmountTitleBody() XS_SLOT(0009c560);
extern "C" void CStorage_WriteTitleMetaBody() XS_SLOT(0009c811);
extern "C" void CStringValue_CheckTextBody() XS_SLOT(000240dd);
extern "C" void CStringValue_FormatBody() XS_SLOT(00024b2a);
extern "C" void CStringValue_HandlerBody() XS_SLOT(000246a4);
extern "C" void CStringValue_ResetBody() XS_SLOT(0001a89a);
extern "C" void CStringValue_SetTextBody() XS_SLOT(000251d2);
extern "C" void CStringValue_StateBody() XS_SLOT(0001a897);
extern "C" void CSubMenuItemEntry_GetButtonHintBody() XS_SLOT(00021cd0);
extern "C" void CSubMenuItemEntry_HandleButtonBody() XS_SLOT(00021df6);
extern "C" void CSubMenuItemEntry_HighlightedBody() XS_SLOT(00021e41);
extern "C" void CSubMenuItemEntry_SetScreenBody() XS_SLOT(00021ce5);
extern "C" void CSubMenuItem_DeletingDestructor() XS_SLOT(00021e88);
extern "C" void CTextControl_CopyTextBody() XS_SLOT(000a3a10);
extern "C" void CTextControl_CreateChildrenBody() XS_SLOT(000a3190);
extern "C" void CTextControl_DeletingDestructor() XS_SLOT(000a3160);
extern "C" void CTextControl_DrawBody() XS_SLOT(000a3410);
extern "C" void CTextControl_SetColourBody() XS_SLOT(000a33f0);
extern "C" void CTextControl_SetTextBody() XS_SLOT(000a39e0);
extern "C" void CTextControl_UpdateScreenRectBody() XS_SLOT(000a3300);
extern "C" void CTextureImageControl_CreateChildrenBody() XS_SLOT(000a6a70);
extern "C" void CTextureImageControl_DeletingDestructor() XS_SLOT(000a6a40);
extern "C" void CTextureImageControl_LoadTextureBody() XS_SLOT(000a6b50);
extern "C" void CTimeZoneValue_DeletingDestructor() XS_SLOT(00022d83);
extern "C" void CTimeZoneValue_GetBody() XS_SLOT(000221c2);
extern "C" void CTimeZoneValue_ResetBody() XS_SLOT(00022201);
extern "C" void CTimeZoneValue_SetBody() XS_SLOT(000221d2);
extern "C" void CTimeZoneValue_StateBody() XS_SLOT(00022d80);
extern "C" void CTitleDNSConfig_FormatBody() XS_SLOT(0001e937);
extern "C" void CTitleDNSConfig_HandlerBody() XS_SLOT(0001e98a);
extern "C" void CTitleDNSConfig_SetTextBody() XS_SLOT(0001e985);
extern "C" void CTitleDNSConfig_StateBody() XS_SLOT(0001f7a1);
extern "C" void CTitleFactoryEA_FormatBody() XS_SLOT(0001ed75);
extern "C" void CTitleFactoryEA_HandlerBody() XS_SLOT(0001fafa);
extern "C" void CTitleFactoryEA_SetTextBody() XS_SLOT(0001faf1);
extern "C" void CTitleFactoryEA_StateBody() XS_SLOT(0001faf6);
extern "C" void CTitleGateway_FormatBody() XS_SLOT(0001e8d0);
extern "C" void CTitleGateway_HandlerBody() XS_SLOT(0001f105);
extern "C" void CTitleGateway_SetTextBody() XS_SLOT(0001e90f);
extern "C" void CTitleGateway_StateBody() XS_SLOT(0001f729);
extern "C" void CTitleHostName_FormatBody() XS_SLOT(0001ed0d);
extern "C" void CTitleHostName_HandlerBody() XS_SLOT(0001f294);
extern "C" void CTitleHostName_SetTextBody() XS_SLOT(0001ed19);
extern "C" void CTitleHostName_StateBody() XS_SLOT(0001fa38);
extern "C" void CTitleImageControl_CreateChildrenBody() XS_SLOT(000a66b0);
extern "C" void CTitleImageControl_DeletingDestructor() XS_SLOT(000a6680);
extern "C" void CTitleImageControl_LoadTextureBody() XS_SLOT(000a6840);
extern "C" void CTitleIpAddress_FormatBody() XS_SLOT(0001e802);
extern "C" void CTitleIpAddress_HandlerBody() XS_SLOT(0001f083);
extern "C" void CTitleIpAddress_SetTextBody() XS_SLOT(0001e841);
extern "C" void CTitleIpAddress_StateBody() XS_SLOT(0001f653);
extern "C" void CTitleIpConfig_FormatBody() XS_SLOT(0001e766);
extern "C" void CTitleIpConfig_HandlerBody() XS_SLOT(0001e7b9);
extern "C" void CTitleIpConfig_SetTextBody() XS_SLOT(0001e7b4);
extern "C" void CTitleIpConfig_StateBody() XS_SLOT(0001f5f4);
extern "C" void CTitleMACAddress_FormatBody() XS_SLOT(0001ed41);
extern "C" void CTitleMACAddress_HandlerBody() XS_SLOT(0001f2d8);
extern "C" void CTitleMACAddress_SetTextBody() XS_SLOT(0001ed4d);
extern "C" void CTitleMACAddress_StateBody() XS_SLOT(0001fa97);
extern "C" void CTitlePPPOEConfig_FormatBody() XS_SLOT(0001eacb);
extern "C" void CTitlePPPOEConfig_HandlerBody() XS_SLOT(0001eb1e);
extern "C" void CTitlePPPOEConfig_SetTextBody() XS_SLOT(0001eb19);
extern "C" void CTitlePPPOEConfig_StateBody() XS_SLOT(0001f8c5);
extern "C" void CTitlePPPOEPassword_FormatBody() XS_SLOT(0001ebe7);
extern "C" void CTitlePPPOEPassword_HandlerBody() XS_SLOT(0001f20c);
extern "C" void CTitlePPPOEPassword_SetTextBody() XS_SLOT(0001ec51);
extern "C" void CTitlePPPOEPassword_StateBody() XS_SLOT(0001ec79);
extern "C" void CTitlePPPOEServiceName_FormatBody() XS_SLOT(0001ec8d);
extern "C" void CTitlePPPOEServiceName_HandlerBody() XS_SLOT(0001f250);
extern "C" void CTitlePPPOEServiceName_SetTextBody() XS_SLOT(0001ecd1);
extern "C" void CTitlePPPOEServiceName_StateBody() XS_SLOT(0001ecf9);
extern "C" void CTitlePPPOEUserName_FormatBody() XS_SLOT(0001eb67);
extern "C" void CTitlePPPOEUserName_HandlerBody() XS_SLOT(0001f1c8);
extern "C" void CTitlePPPOEUserName_SetTextBody() XS_SLOT(0001ebab);
extern "C" void CTitlePPPOEUserName_StateBody() XS_SLOT(0001ebd3);
extern "C" void CTitlePrimaryDNS_FormatBody() XS_SLOT(0001e9d3);
extern "C" void CTitlePrimaryDNS_HandlerBody() XS_SLOT(0001f146);
extern "C" void CTitlePrimaryDNS_SetTextBody() XS_SLOT(0001ea12);
extern "C" void CTitlePrimaryDNS_StateBody() XS_SLOT(0001ea3a);
extern "C" void CTitleSecondaryDNS_FormatBody() XS_SLOT(0001ea4f);
extern "C" void CTitleSecondaryDNS_HandlerBody() XS_SLOT(0001f187);
extern "C" void CTitleSecondaryDNS_SetTextBody() XS_SLOT(0001ea8e);
extern "C" void CTitleSecondaryDNS_StateBody() XS_SLOT(0001eab6);
extern "C" void CTitleSubnetMask_FormatBody() XS_SLOT(0001e869);
extern "C" void CTitleSubnetMask_HandlerBody() XS_SLOT(0001f0c4);
extern "C" void CTitleSubnetMask_SetTextBody() XS_SLOT(0001e8a8);
extern "C" void CTitleSubnetMask_StateBody() XS_SLOT(0001f6be);
extern "C" void CToggleItemChanges_Slot0Body() XS_SLOT(000244e2);
extern "C" void CToggleItemChanges_Slot1Body() XS_SLOT(000244e5);
extern "C" void CToggleItemChanges_Slot2Body() XS_SLOT(000244f1);
extern "C" void CToggleValueMenuItem_GetButtonHintBody() XS_SLOT(000240a7);
extern "C" void CToggleValueMenuItem_HandleButtonBody() XS_SLOT(0002402a);
extern "C" void CToggleValueMenuItem_HighlightedBody() XS_SLOT(000240d0);
extern "C" void CToggleValueMenuItem_SetScreenBody() XS_SLOT(00024027);
extern "C" void CUnitActionsHandler_RefreshBody() XS_SLOT(0001d0c3);
extern "C" void CUnitActions_DeletingDestructor() XS_SLOT(0001d69a);
extern "C" void CUnitActions_SelectionChangedBody() XS_SLOT(0001cc7f);
extern "C" void CUnitChooserHandler_GetButtonHintBody() XS_SLOT(0001cab8);
extern "C" void CUnitChooserHandler_HandleButtonBody() XS_SLOT(0001cd9a);
extern "C" void CUnitChooserHandler_RefreshBody() XS_SLOT(0001ceaa);
extern "C" void CUnitChooser_DeletingDestructor() XS_SLOT(0001d64e);
extern "C" void CUnitChooser_HandleInputBody() XS_SLOT(0001d77d);
extern "C" void CUnitChooser_SelectionChangedBody() XS_SLOT(0001cc5c);
extern "C" void CUseDaylightSavings_DeletingDestructor() XS_SLOT(00022e27);
extern "C" void CUseDaylightSavings_GetBody() XS_SLOT(0002223d);
extern "C" void CUseDaylightSavings_ResetBody() XS_SLOT(00022e1a);
extern "C" void CUseDaylightSavings_SetBody() XS_SLOT(0002225b);
extern "C" void CUseDaylightSavings_StateBody() XS_SLOT(00022e17);
extern "C" void CUserChecksum_SumBody() XS_SLOT(00014a50);
extern "C" void CValueItemChanges_Slot0Body() XS_SLOT(00024a82);
extern "C" void CValueItemChanges_Slot1Body() XS_SLOT(00024a85);
extern "C" void CValueItemChanges_Slot2Body() XS_SLOT(00024a91);
extern "C" void CValueItem_CaptionBody() XS_SLOT(00023dcb);
extern "C" void CValueItem_CheckTextBody() XS_SLOT(00014790);
extern "C" void CValueItem_ResetBody() XS_SLOT(00014795);
extern "C" void CValueItem_ShowHelpBody() XS_SLOT(00024507);
extern "C" void CValueItem_TitleBody() XS_SLOT(00023dc0);
extern "C" void CValueMenuItemControl_DrawToggleBody() XS_SLOT(00023f4f);
extern "C" void CValueMenuItemControl_DrawValueBody() XS_SLOT(00023e34);
extern "C" void CValueMenuItem_GetButtonHintBody() XS_SLOT(00023f19);
extern "C" void CValueMenuItem_HandleButtonBody() XS_SLOT(0002464d);
extern "C" void CValueMenuItem_HighlightedBody() XS_SLOT(00023f42);
extern "C" void CValueMenuItem_SetScreenBody() XS_SLOT(00023f0c);
extern "C" void CValueMenuScreen_DrawBody() XS_SLOT(00023e1f);
extern "C" void CValueMenuScreen_GetButtonHintBody() XS_SLOT(00023e08);
extern "C" void CValueMenuScreen_HandleButtonBody() XS_SLOT(00024602);
extern "C" void CValueMenuScreen_HandleInputBody() XS_SLOT(00023de8);
extern "C" void CValueMenuScreen_InitBody() XS_SLOT(00024ec6);
extern "C" void CValueMenuScreen_OnEnterBody() XS_SLOT(000245b1);
extern "C" void CValueMenuScreen_OnLeaveBody() XS_SLOT(00023dfd);
extern "C" void CValueMenuScreen_RefreshBody() XS_SLOT(00023dd6);
extern "C" void CValueMenuScreen_Slot13Body() XS_SLOT(00024462);
extern "C" void CValueMenuScreen_Slot14Body() XS_SLOT(00024476);
extern "C" void CVirtualKeyboard_DeletingDestructor() XS_SLOT(00026505);
extern "C" void ConfirmScreenButton() XS_SLOT(00026b37);
extern "C" void ConfirmScreenDraw() XS_SLOT(00026b41);
extern "C" void ConfirmScreenHint() XS_SLOT(00026b3c);
extern "C" void ConfirmScreenInput() XS_SLOT(00026b44);
extern "C" char Console_86210[] XS_ORIGINAL(00086210);
extern "C" char Console_8621a[] XS_ORIGINAL(0008621a);
extern "C" char Console_86224[] XS_ORIGINAL(00086224);
extern "C" char Console_8622e[] XS_ORIGINAL(0008622e);
extern "C" char Console_86238[] XS_ORIGINAL(00086238);
extern "C" char Console_86242[] XS_ORIGINAL(00086242);
extern "C" char Console_8624c[] XS_ORIGINAL(0008624c);
extern "C" char Console_86256[] XS_ORIGINAL(00086256);
extern "C" char Console_86260[] XS_ORIGINAL(00086260);
extern "C" char Console_8626a[] XS_ORIGINAL(0008626a);
extern "C" char Console_86274[] XS_ORIGINAL(00086274);
extern "C" char Console_8627e[] XS_ORIGINAL(0008627e);
extern "C" char Console_86288[] XS_ORIGINAL(00086288);
extern "C" char Console_86292[] XS_ORIGINAL(00086292);
extern "C" char Console_8629c[] XS_ORIGINAL(0008629c);
extern "C" char Console_862a6[] XS_ORIGINAL(000862a6);
extern "C" void DebugIpConfigToggle_ToggleBody() XS_SLOT(0001ef02);
extern "C" char PureCall[] XS_ORIGINAL(00092459);
extern "C" void RestoreScreenEnter() XS_SLOT(00026b9b);
extern "C" void RestoreScreenResult() XS_SLOT(0002728e);
extern "C" void ScreenClearHelp() XS_SLOT(00012afe);
extern "C" void ScreenNo13() XS_SLOT(00012b1e);
extern "C" void ScreenNo14() XS_SLOT(00012b21);
extern "C" void TitleDNSConfigToggle_ToggleBody() XS_SLOT(0001e98d);
extern "C" void TitleIpConfigToggle_ToggleBody() XS_SLOT(0001e7bc);
extern "C" void TitlePPPOEConfigToggle_ToggleBody() XS_SLOT(0001eb21);
extern "C" void WipeScreenButton() XS_SLOT(00026b17);
extern "C" void WipeScreenDraw() XS_SLOT(00026b21);
extern "C" void WipeScreenEnter() XS_SLOT(00026c86);
extern "C" void WipeScreenHint() XS_SLOT(00026b1c);
extern "C" void WipeScreenInput() XS_SLOT(00026b24);
extern "C" void WipeScreenResult() XS_SLOT(00027247);

#define SLOT(function) reinterpret_cast<void*>(&function)

// 0007b3f0
const VTable<14> CCommonControl_table = {
    CCommonControl_tableType,
    {
        SLOT(CCommonControl_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(PureCall),  // 02
        SLOT(PureCall),  // 03
        SLOT(CCommonControl_HandleInputBody),  // 04
        SLOT(CCommonControl_MoveBody),  // 05
        SLOT(CCommonControl_SetWidthBody),  // 06
        SLOT(CCommonControl_SetHeightBody),  // 07
        SLOT(CCommonControl_SetBoundsBody),  // 08
        SLOT(CCommonControl_SetOriginBody),  // 09
        SLOT(CCommonControl_SetFlag2Body),  // 10
        SLOT(CCommonControl_SetVisibleBody),  // 11
        SLOT(CCommonControl_SetFlag4Body),  // 12
        SLOT(CCommonControl_UpdateScreenRectBody),  // 13
    },
};

// 0007b43c
const VTable<22> CCompositeControl_table = {
    CCompositeControl_tableType,
    {
        SLOT(CCompositeControl_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CCompositeControl_CreateChildrenBody),  // 02
        SLOT(CCompositeControl_DrawBody),  // 03
        SLOT(CCompositeControl_HandleInputBody),  // 04
        SLOT(CCompositeControl_MoveBody),  // 05
        SLOT(CCompositeControl_SetWidthBody),  // 06
        SLOT(CCompositeControl_SetHeightBody),  // 07
        SLOT(CCompositeControl_SetBoundsBody),  // 08
        SLOT(CCompositeControl_SetOriginBody),  // 09
        SLOT(CCompositeControl_SetFlag2Body),  // 10
        SLOT(CCompositeControl_SetVisibleBody),  // 11
        SLOT(CCompositeControl_SetFlag4Body),  // 12
        SLOT(CCommonControl_UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl_FirstChildBody),  // 14
        SLOT(CCompositeControl_LastChildBody),  // 15
        SLOT(CCompositeControl_NextChildBody),  // 16
        SLOT(CCompositeControl_FindChildBody),  // 17
        SLOT(CCompositeControl_InsertChildBody),  // 18
        SLOT(CCompositeControl_RemoveChildBody),  // 19
        SLOT(CCompositeControl_OnChildVisibilityBody),  // 20
        SLOT(CCompositeControl_LayoutChildrenBody),  // 21
    },
};

// 0007b504
const VTable<19> CStdMenuScreen_table = {
    CStdMenuScreen_tableType,
    {
        SLOT(CStdMenuScreen_HandleButtonBody),  // 00
        SLOT(CStdMenuScreen_GetButtonHintBody),  // 01
        SLOT(CStdMenuScreen_DrawBody),  // 02
        SLOT(CStdMenuScreen_HandleInputBody),  // 03
        SLOT(CMenuScreen_SetTitleBody),  // 04
        SLOT(CMenuScreen_TitleBody),  // 05
        SLOT(CMenuScreen_ParentBody),  // 06
        SLOT(CMenuScreen_SetParentBody),  // 07
        SLOT(CMenuScreen_OnEnterBody),  // 08
        SLOT(CMenuScreen_OnLeaveBody),  // 09
        SLOT(CStdMenuScreen_RefreshBody),  // 10
        SLOT(CMenuScreen_Slot11Body),  // 11
        SLOT(CMenuScreen_OnPopupResultBody),  // 12
        SLOT(CStdMenuScreen_Slot13Body),  // 13
        SLOT(CStdMenuScreen_Slot14Body),  // 14
        SLOT(CMenuScreen_Slot15Body),  // 15
        SLOT(CStdMenuScreen_UpdateHighlightBody),  // 16
        SLOT(CStdMenuScreen_DeletingDestructor),  // 17
        SLOT(CStdMenuScreen_InitBody),  // 18
    },
};

// 0007b564
const VTable<9> CPopupHandler_table = {
    CPopupHandler_tableType,
    {
        SLOT(CDefaultPopupHandler_DeletingDestructor),  // 00
        SLOT(PureCall),  // 01
        SLOT(PureCall),  // 02
        SLOT(CDefaultPopupHandler_Slot3Body),  // 03
        SLOT(CDefaultPopupHandler_Slot4Body),  // 04
        SLOT(CDefaultPopupHandler_Slot5Body),  // 05
        SLOT(CDefaultPopupHandler_RefreshBody),  // 06
        SLOT(CDefaultPopupHandler_Slot7Body),  // 07
        SLOT(CDefaultPopupHandler_Slot8Body),  // 08
    },
};

// 0007b594
const VTable<19> CCertToolsMenuScreen_table = {
    CCertToolsMenuScreen_tableType,
    {
        SLOT(CCertToolsMenuScreen_HandleButtonBody),  // 00
        SLOT(CCertToolsMenuScreen_GetButtonHintBody),  // 01
        SLOT(CStdMenuScreen_DrawBody),  // 02
        SLOT(CStdMenuScreen_HandleInputBody),  // 03
        SLOT(CMenuScreen_SetTitleBody),  // 04
        SLOT(CMenuScreen_TitleBody),  // 05
        SLOT(CMenuScreen_ParentBody),  // 06
        SLOT(CMenuScreen_SetParentBody),  // 07
        SLOT(CMenuScreen_OnEnterBody),  // 08
        SLOT(CMenuScreen_OnLeaveBody),  // 09
        SLOT(CCertToolsMenuScreen_RefreshBody),  // 10
        SLOT(CMenuScreen_Slot11Body),  // 11
        SLOT(CCertToolsMenuScreen_OnPopupResultBody),  // 12
        SLOT(CStdMenuScreen_Slot13Body),  // 13
        SLOT(CStdMenuScreen_Slot14Body),  // 14
        SLOT(CMenuScreen_Slot15Body),  // 15
        SLOT(CCertToolsMenuScreen_UpdateHighlightBody),  // 16
        SLOT(CCertToolsMenuScreen_DeletingDestructor),  // 17
        SLOT(CCertToolsMenuScreen_InitBody),  // 18
    },
};

// 0007b5f4
const VTable<9> CModalMessageHandler_table = {
    CModalMessageHandler_tableType,
    {
        SLOT(Console_86210),  // 00
        SLOT(CModalMessageHandler_HandleButtonBody),  // 01
        SLOT(CModalMessageHandler_GetButtonHintBody),  // 02
        SLOT(CModalMessageHandler_Slot3Body),  // 03
        SLOT(CModalMessageHandler_Slot4Body),  // 04
        SLOT(CDefaultPopupHandler_Slot5Body),  // 05
        SLOT(CDefaultPopupHandler_RefreshBody),  // 06
        SLOT(CDefaultPopupHandler_Slot7Body),  // 07
        SLOT(CDefaultPopupHandler_Slot8Body),  // 08
    },
};

// 0007b624
const VTable<23> CModalMessageControl_table = {
    CModalMessageControl_tableType,
    {
        SLOT(CModalMessageControl_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CCompositeControl_CreateChildrenBody),  // 02
        SLOT(CCompositeControl_DrawBody),  // 03
        SLOT(CCompositeControl_HandleInputBody),  // 04
        SLOT(CCompositeControl_MoveBody),  // 05
        SLOT(CCompositeControl_SetWidthBody),  // 06
        SLOT(CCompositeControl_SetHeightBody),  // 07
        SLOT(CCompositeControl_SetBoundsBody),  // 08
        SLOT(CCompositeControl_SetOriginBody),  // 09
        SLOT(CCompositeControl_SetFlag2Body),  // 10
        SLOT(CCompositeControl_SetVisibleBody),  // 11
        SLOT(CCompositeControl_SetFlag4Body),  // 12
        SLOT(CCommonControl_UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl_FirstChildBody),  // 14
        SLOT(CCompositeControl_LastChildBody),  // 15
        SLOT(CCompositeControl_NextChildBody),  // 16
        SLOT(CCompositeControl_FindChildBody),  // 17
        SLOT(CCompositeControl_InsertChildBody),  // 18
        SLOT(CCompositeControl_RemoveChildBody),  // 19
        SLOT(CCompositeControl_OnChildVisibilityBody),  // 20
        SLOT(CCompositeControl_LayoutChildrenBody),  // 21
        SLOT(CModalMessageControl_SelectionChangedBody),  // 22
    },
};

// 0007b698
const VTable<9> CChooseUtilityPartitionHandler_table = {
    CChooseUtilityPartitionHandler_tableType,
    {
        SLOT(Console_8621a),  // 00
        SLOT(CModalMessageHandler_HandleButtonBody),  // 01
        SLOT(CModalMessageHandler_GetButtonHintBody),  // 02
        SLOT(CModalMessageHandler_Slot3Body),  // 03
        SLOT(CModalMessageHandler_Slot4Body),  // 04
        SLOT(CDefaultPopupHandler_Slot5Body),  // 05
        SLOT(CDefaultPopupHandler_RefreshBody),  // 06
        SLOT(CDefaultPopupHandler_Slot7Body),  // 07
        SLOT(CDefaultPopupHandler_Slot8Body),  // 08
    },
};

// 0007b6cc
const VTable<23> CChooseUtilityPartition_table = {
    CChooseUtilityPartition_tableType,
    {
        SLOT(CChooseUtilityPartition_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CCompositeControl_CreateChildrenBody),  // 02
        SLOT(CCompositeControl_DrawBody),  // 03
        SLOT(CCompositeControl_HandleInputBody),  // 04
        SLOT(CCompositeControl_MoveBody),  // 05
        SLOT(CCompositeControl_SetWidthBody),  // 06
        SLOT(CCompositeControl_SetHeightBody),  // 07
        SLOT(CCompositeControl_SetBoundsBody),  // 08
        SLOT(CCompositeControl_SetOriginBody),  // 09
        SLOT(CCompositeControl_SetFlag2Body),  // 10
        SLOT(CCompositeControl_SetVisibleBody),  // 11
        SLOT(CCompositeControl_SetFlag4Body),  // 12
        SLOT(CCommonControl_UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl_FirstChildBody),  // 14
        SLOT(CCompositeControl_LastChildBody),  // 15
        SLOT(CCompositeControl_NextChildBody),  // 16
        SLOT(CCompositeControl_FindChildBody),  // 17
        SLOT(CCompositeControl_InsertChildBody),  // 18
        SLOT(CCompositeControl_RemoveChildBody),  // 19
        SLOT(CCompositeControl_OnChildVisibilityBody),  // 20
        SLOT(CCompositeControl_LayoutChildrenBody),  // 21
        SLOT(CModalMessageControl_SelectionChangedBody),  // 22
    },
};

// 0007b740
const VTable<9> CChooseSavedGameTitleDirHandler_table = {
    CChooseSavedGameTitleDirHandler_tableType,
    {
        SLOT(Console_86224),  // 00
        SLOT(CModalMessageHandler_HandleButtonBody),  // 01
        SLOT(CModalMessageHandler_GetButtonHintBody),  // 02
        SLOT(CModalMessageHandler_Slot3Body),  // 03
        SLOT(CModalMessageHandler_Slot4Body),  // 04
        SLOT(CDefaultPopupHandler_Slot5Body),  // 05
        SLOT(CSavedTitleHandler_RefreshBody),  // 06
        SLOT(CDefaultPopupHandler_Slot7Body),  // 07
        SLOT(CDefaultPopupHandler_Slot8Body),  // 08
    },
};

// 0007b774
const VTable<23> CChooseSavedGameTitleDir_table = {
    CChooseSavedGameTitleDir_tableType,
    {
        SLOT(CChooseSavedGameTitleDir_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CCompositeControl_CreateChildrenBody),  // 02
        SLOT(CCompositeControl_DrawBody),  // 03
        SLOT(CCompositeControl_HandleInputBody),  // 04
        SLOT(CCompositeControl_MoveBody),  // 05
        SLOT(CCompositeControl_SetWidthBody),  // 06
        SLOT(CCompositeControl_SetHeightBody),  // 07
        SLOT(CCompositeControl_SetBoundsBody),  // 08
        SLOT(CCompositeControl_SetOriginBody),  // 09
        SLOT(CCompositeControl_SetFlag2Body),  // 10
        SLOT(CCompositeControl_SetVisibleBody),  // 11
        SLOT(CCompositeControl_SetFlag4Body),  // 12
        SLOT(CCommonControl_UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl_FirstChildBody),  // 14
        SLOT(CCompositeControl_LastChildBody),  // 15
        SLOT(CCompositeControl_NextChildBody),  // 16
        SLOT(CCompositeControl_FindChildBody),  // 17
        SLOT(CCompositeControl_InsertChildBody),  // 18
        SLOT(CCompositeControl_RemoveChildBody),  // 19
        SLOT(CCompositeControl_OnChildVisibilityBody),  // 20
        SLOT(CCompositeControl_LayoutChildrenBody),  // 21
        SLOT(CModalMessageControl_SelectionChangedBody),  // 22
    },
};

// 0007b808
const VTable<9> ValueItem_baseTableData = {
    ValueItem_baseTableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(PureCall),  // 03
        SLOT(PureCall),  // 04
        SLOT(PureCall),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(PureCall),  // 08
    },
};

// 0007b838
const VTable<11> IntegerValue_tableData = {
    IntegerValue_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CIntegerValue_CaptionBody),  // 02
        SLOT(CIntegerValue_FormatBody),  // 03
        SLOT(CIntegerValue_SetTextBody),  // 04
        SLOT(CIntegerValue_StateBody),  // 05
        SLOT(CIntegerValue_CheckTextBody),  // 06
        SLOT(CIntegerValue_ResetBody),  // 07
        SLOT(CIntegerValue_HandlerBody),  // 08
        SLOT(CIntegerValue_ValueBody),  // 09
        SLOT(CIntegerValue_SetBody),  // 10
    },
};

// 0007b874
const VTable<10> ChecksumValue_tableData = {
    ChecksumValue_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CChecksumValue_FormatBody),  // 03
        SLOT(CChecksumValue_SetTextBody),  // 04
        SLOT(CChecksumValue_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CChecksumValue_ResetBody),  // 07
        SLOT(CChecksumValue_HandlerBody),  // 08
        SLOT(PureCall),  // 09
    },
};

// 0007b8a8
const VTable<10> EepromChecksum_tableData = {
    EepromChecksum_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CChecksumValue_FormatBody),  // 03
        SLOT(CChecksumValue_SetTextBody),  // 04
        SLOT(CChecksumValue_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CChecksumValue_ResetBody),  // 07
        SLOT(CChecksumValue_HandlerBody),  // 08
        SLOT(CEEPROMChecksum_SumBody),  // 09
    },
};

// 0007b8dc
const VTable<10> FactoryChecksum_tableData = {
    FactoryChecksum_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CChecksumValue_FormatBody),  // 03
        SLOT(CChecksumValue_SetTextBody),  // 04
        SLOT(CChecksumValue_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CChecksumValue_ResetBody),  // 07
        SLOT(CChecksumValue_HandlerBody),  // 08
        SLOT(CFactoryChecksum_SumBody),  // 09
    },
};

// 0007b910
const VTable<10> UserChecksum_tableData = {
    UserChecksum_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CChecksumValue_FormatBody),  // 03
        SLOT(CChecksumValue_SetTextBody),  // 04
        SLOT(CChecksumValue_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CChecksumValue_ResetBody),  // 07
        SLOT(CChecksumValue_HandlerBody),  // 08
        SLOT(CUserChecksum_SumBody),  // 09
    },
};

// 0007b944
const VTable<10> EncryptedChecksum_tableData = {
    EncryptedChecksum_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CChecksumValue_FormatBody),  // 03
        SLOT(CChecksumValue_SetTextBody),  // 04
        SLOT(CChecksumValue_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CChecksumValue_ResetBody),  // 07
        SLOT(CChecksumValue_HandlerBody),  // 08
        SLOT(CEncryptedChecksum_SumBody),  // 09
    },
};

// 0007b978
const VTable<9> CDateTimeHandler_table = {
    CDateTimeHandler_tableType,
    {
        SLOT(Console_8622e),  // 00
        SLOT(CDateTimeHandler_HandleButtonBody),  // 01
        SLOT(CDateTimeHandler_GetButtonHintBody),  // 02
        SLOT(CDefaultPopupHandler_Slot3Body),  // 03
        SLOT(CDefaultPopupHandler_Slot4Body),  // 04
        SLOT(CDefaultPopupHandler_Slot5Body),  // 05
        SLOT(CDateTimeHandler_RefreshBody),  // 06
        SLOT(CDefaultPopupHandler_Slot7Body),  // 07
        SLOT(CDefaultPopupHandler_Slot8Body),  // 08
    },
};

// 0007b9ac
const VTable<22> CDateTimeControl_table = {
    CDateTimeControl_tableType,
    {
        SLOT(CDateTimeControl_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CCompositeControl_CreateChildrenBody),  // 02
        SLOT(CCompositeControl_DrawBody),  // 03
        SLOT(CCompositeControl_HandleInputBody),  // 04
        SLOT(CCompositeControl_MoveBody),  // 05
        SLOT(CCompositeControl_SetWidthBody),  // 06
        SLOT(CCompositeControl_SetHeightBody),  // 07
        SLOT(CCompositeControl_SetBoundsBody),  // 08
        SLOT(CCompositeControl_SetOriginBody),  // 09
        SLOT(CCompositeControl_SetFlag2Body),  // 10
        SLOT(CCompositeControl_SetVisibleBody),  // 11
        SLOT(CCompositeControl_SetFlag4Body),  // 12
        SLOT(CCommonControl_UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl_FirstChildBody),  // 14
        SLOT(CCompositeControl_LastChildBody),  // 15
        SLOT(CCompositeControl_NextChildBody),  // 16
        SLOT(CCompositeControl_FindChildBody),  // 17
        SLOT(CCompositeControl_InsertChildBody),  // 18
        SLOT(CCompositeControl_RemoveChildBody),  // 19
        SLOT(CCompositeControl_OnChildVisibilityBody),  // 20
        SLOT(CCompositeControl_LayoutChildrenBody),  // 21
    },
};

// 0007ba30
const VTable<3> CEnumListener_table = {
    CEnumListener_tableType,
    {
        SLOT(CEnumListener_ChangedBody),  // 00
        SLOT(CEnumListener_OtherChangedBody),  // 01
        SLOT(CEnumListener_IgnoredBody),  // 02
    },
};

// 0007ba44
const VTable<9> CEnumEditHandler_table = {
    CEnumEditHandler_tableType,
    {
        SLOT(Console_86238),  // 00
        SLOT(CEnumEditHandler_HandleButtonBody),  // 01
        SLOT(CEnumEditHandler_GetButtonHintBody),  // 02
        SLOT(CEnumEditHandler_Slot3Body),  // 03
        SLOT(CEnumEditHandler_Slot4Body),  // 04
        SLOT(CDefaultPopupHandler_Slot5Body),  // 05
        SLOT(CEnumEditHandler_RefreshBody),  // 06
        SLOT(Console_86242),  // 07
        SLOT(CDefaultPopupHandler_Slot8Body),  // 08
    },
};

// 0007ba74
const VTable<22> CEnumEditControl_table = {
    CEnumEditControl_tableType,
    {
        SLOT(CEnumEditControl_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CCompositeControl_CreateChildrenBody),  // 02
        SLOT(CCompositeControl_DrawBody),  // 03
        SLOT(CEnumEditControl_HandleInputBody),  // 04
        SLOT(CCompositeControl_MoveBody),  // 05
        SLOT(CCompositeControl_SetWidthBody),  // 06
        SLOT(CCompositeControl_SetHeightBody),  // 07
        SLOT(CCompositeControl_SetBoundsBody),  // 08
        SLOT(CCompositeControl_SetOriginBody),  // 09
        SLOT(CCompositeControl_SetFlag2Body),  // 10
        SLOT(CCompositeControl_SetVisibleBody),  // 11
        SLOT(CCompositeControl_SetFlag4Body),  // 12
        SLOT(CCommonControl_UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl_FirstChildBody),  // 14
        SLOT(CCompositeControl_LastChildBody),  // 15
        SLOT(CCompositeControl_NextChildBody),  // 16
        SLOT(CCompositeControl_FindChildBody),  // 17
        SLOT(CCompositeControl_InsertChildBody),  // 18
        SLOT(CCompositeControl_RemoveChildBody),  // 19
        SLOT(CCompositeControl_OnChildVisibilityBody),  // 20
        SLOT(CCompositeControl_LayoutChildrenBody),  // 21
    },
};

// 0007bae4
const VTable<12> EnumValue_tableData = {
    EnumValue_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CEnumValueItem_FormatBody),  // 03
        SLOT(CEnumValueItem_SetTextBody),  // 04
        SLOT(PureCall),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CEnumValueItem_HandlerBody),  // 08
        SLOT(CEnumValueItem_DeletingDestructor),  // 09
        SLOT(PureCall),  // 10
        SLOT(PureCall),  // 11
    },
};

// 0007bb24
const VTable<19> CLaunchMenu_table = {
    CLaunchMenu_tableType,
    {
        SLOT(CLaunchMenu_HandleButtonBody),  // 00
        SLOT(CLaunchMenu_GetButtonHintBody),  // 01
        SLOT(CStdMenuScreen_DrawBody),  // 02
        SLOT(CLaunchMenu_HandleInputBody),  // 03
        SLOT(CMenuScreen_SetTitleBody),  // 04
        SLOT(CMenuScreen_TitleBody),  // 05
        SLOT(CMenuScreen_ParentBody),  // 06
        SLOT(CMenuScreen_SetParentBody),  // 07
        SLOT(CLaunchMenu_OnEnterBody),  // 08
        SLOT(CMenuScreen_OnLeaveBody),  // 09
        SLOT(CStdMenuScreen_RefreshBody),  // 10
        SLOT(CMenuScreen_Slot11Body),  // 11
        SLOT(CMenuScreen_OnPopupResultBody),  // 12
        SLOT(CStdMenuScreen_Slot13Body),  // 13
        SLOT(CStdMenuScreen_Slot14Body),  // 14
        SLOT(CLaunchMenu_Slot15Body),  // 15
        SLOT(CStdMenuScreen_UpdateHighlightBody),  // 16
        SLOT(CLaunchMenu_DeletingDestructor),  // 17
        SLOT(CLaunchMenu_InitBody),  // 18
    },
};

// 0007bb84
const VTable<16> CLiveToolsClearConfig_table = {
    CLiveToolsClearConfig_tableType,
    {
        SLOT(CLiveToolsClearConfig_HandleButtonBody),  // 00
        SLOT(CLiveToolsClearConfig_GetButtonHintBody),  // 01
        SLOT(CLiveToolsClearConfig_DrawBody),  // 02
        SLOT(CLiveToolsClearConfig_HandleInputBody),  // 03
        SLOT(CMenuScreen_SetTitleBody),  // 04
        SLOT(CMenuScreen_TitleBody),  // 05
        SLOT(CMenuScreen_ParentBody),  // 06
        SLOT(CMenuScreen_SetParentBody),  // 07
        SLOT(CLiveToolsClearConfig_OnEnterBody),  // 08
        SLOT(CMenuScreen_OnLeaveBody),  // 09
        SLOT(ScreenClearHelp),  // 10
        SLOT(CMenuScreen_Slot11Body),  // 11
        SLOT(CLiveToolsClearConfig_OnPopupResultBody),  // 12
        SLOT(ScreenNo13),  // 13
        SLOT(ScreenNo14),  // 14
        SLOT(CMenuScreen_Slot15Body),  // 15
    },
};

// 0007bbdc
const VTable<16> CLiveToolsCreateAccount_table = {
    CLiveToolsCreateAccount_tableType,
    {
        SLOT(CLiveToolsCreateAccount_HandleButtonBody),  // 00
        SLOT(CLiveToolsCreateAccount_GetButtonHintBody),  // 01
        SLOT(CLiveToolsCreateAccount_DrawBody),  // 02
        SLOT(CLiveToolsCreateAccount_HandleInputBody),  // 03
        SLOT(CMenuScreen_SetTitleBody),  // 04
        SLOT(CMenuScreen_TitleBody),  // 05
        SLOT(CMenuScreen_ParentBody),  // 06
        SLOT(CMenuScreen_SetParentBody),  // 07
        SLOT(CLiveToolsCreateAccount_OnEnterBody),  // 08
        SLOT(CMenuScreen_OnLeaveBody),  // 09
        SLOT(ScreenClearHelp),  // 10
        SLOT(CMenuScreen_Slot11Body),  // 11
        SLOT(CLiveToolsCreateAccount_OnPopupResultBody),  // 12
        SLOT(ScreenNo13),  // 13
        SLOT(ScreenNo14),  // 14
        SLOT(CMenuScreen_Slot15Body),  // 15
    },
};

// 0007bc34
const VTable<19> CLiveToolsManageAccounts_table = {
    CLiveToolsManageAccounts_tableType,
    {
        SLOT(CLiveToolsManageAccounts_HandleButtonBody),  // 00
        SLOT(CLiveToolsManageAccounts_GetButtonHintBody),  // 01
        SLOT(CStdMenuScreen_DrawBody),  // 02
        SLOT(CLiveToolsManageAccounts_HandleInputBody),  // 03
        SLOT(CMenuScreen_SetTitleBody),  // 04
        SLOT(CMenuScreen_TitleBody),  // 05
        SLOT(CMenuScreen_ParentBody),  // 06
        SLOT(CMenuScreen_SetParentBody),  // 07
        SLOT(CLiveToolsManageAccounts_OnEnterBody),  // 08
        SLOT(CLiveToolsManageAccounts_OnLeaveBody),  // 09
        SLOT(CLiveToolsManageAccounts_RefreshBody),  // 10
        SLOT(CMenuScreen_Slot11Body),  // 11
        SLOT(CLiveToolsManageAccounts_OnPopupResultBody),  // 12
        SLOT(CStdMenuScreen_Slot13Body),  // 13
        SLOT(CStdMenuScreen_Slot14Body),  // 14
        SLOT(CMenuScreen_Slot15Body),  // 15
        SLOT(CLiveToolsManageAccounts_UpdateHighlightBody),  // 16
        SLOT(CLiveToolsManageAccounts_DeletingDestructor),  // 17
        SLOT(CLiveToolsManageAccounts_InitBody),  // 18
    },
};

// 0007bc94
const VTable<16> CLiveToolsDeleteAllAccounts_table = {
    CLiveToolsDeleteAllAccounts_tableType,
    {
        SLOT(CLiveToolsDeleteAllAccounts_HandleButtonBody),  // 00
        SLOT(CLiveToolsDeleteAllAccounts_GetButtonHintBody),  // 01
        SLOT(CLiveToolsDeleteAllAccounts_DrawBody),  // 02
        SLOT(CLiveToolsDeleteAllAccounts_HandleInputBody),  // 03
        SLOT(CMenuScreen_SetTitleBody),  // 04
        SLOT(CMenuScreen_TitleBody),  // 05
        SLOT(CMenuScreen_ParentBody),  // 06
        SLOT(CMenuScreen_SetParentBody),  // 07
        SLOT(CLiveToolsDeleteAllAccounts_OnEnterBody),  // 08
        SLOT(CMenuScreen_OnLeaveBody),  // 09
        SLOT(ScreenClearHelp),  // 10
        SLOT(CMenuScreen_Slot11Body),  // 11
        SLOT(CLiveToolsDeleteAllAccounts_OnPopupResultBody),  // 12
        SLOT(ScreenNo13),  // 13
        SLOT(ScreenNo14),  // 14
        SLOT(CMenuScreen_Slot15Body),  // 15
    },
};

// 0007bce8
const VTable<9> CSetUserAccountHandler_table = {
    CSetUserAccountHandler_tableType,
    {
        SLOT(Console_8624c),  // 00
        SLOT(CModalMessageHandler_HandleButtonBody),  // 01
        SLOT(CModalMessageHandler_GetButtonHintBody),  // 02
        SLOT(CModalMessageHandler_Slot3Body),  // 03
        SLOT(CModalMessageHandler_Slot4Body),  // 04
        SLOT(CDefaultPopupHandler_Slot5Body),  // 05
        SLOT(CSetUserAccountHandler_RefreshBody),  // 06
        SLOT(CDefaultPopupHandler_Slot7Body),  // 07
        SLOT(CDefaultPopupHandler_Slot8Body),  // 08
    },
};

// 0007bd1c
const VTable<23> CSetUserAccountCtrl_table = {
    CSetUserAccountCtrl_tableType,
    {
        SLOT(CSetUserAccountCtrl_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CCompositeControl_CreateChildrenBody),  // 02
        SLOT(CCompositeControl_DrawBody),  // 03
        SLOT(CCompositeControl_HandleInputBody),  // 04
        SLOT(CCompositeControl_MoveBody),  // 05
        SLOT(CCompositeControl_SetWidthBody),  // 06
        SLOT(CCompositeControl_SetHeightBody),  // 07
        SLOT(CCompositeControl_SetBoundsBody),  // 08
        SLOT(CCompositeControl_SetOriginBody),  // 09
        SLOT(CCompositeControl_SetFlag2Body),  // 10
        SLOT(CCompositeControl_SetVisibleBody),  // 11
        SLOT(CCompositeControl_SetFlag4Body),  // 12
        SLOT(CCommonControl_UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl_FirstChildBody),  // 14
        SLOT(CCompositeControl_LastChildBody),  // 15
        SLOT(CCompositeControl_NextChildBody),  // 16
        SLOT(CCompositeControl_FindChildBody),  // 17
        SLOT(CCompositeControl_InsertChildBody),  // 18
        SLOT(CCompositeControl_RemoveChildBody),  // 19
        SLOT(CCompositeControl_OnChildVisibilityBody),  // 20
        SLOT(CCompositeControl_LayoutChildrenBody),  // 21
        SLOT(CSetUserAccountCtrl_SelectionChangedBody),  // 22
    },
};

// 0007bd90
const VTable<9> CChooseManageAccountHandler_table = {
    CChooseManageAccountHandler_tableType,
    {
        SLOT(Console_86256),  // 00
        SLOT(CModalMessageHandler_HandleButtonBody),  // 01
        SLOT(CModalMessageHandler_GetButtonHintBody),  // 02
        SLOT(CModalMessageHandler_Slot3Body),  // 03
        SLOT(CModalMessageHandler_Slot4Body),  // 04
        SLOT(CDefaultPopupHandler_Slot5Body),  // 05
        SLOT(CChooseAccountOptionHandler_RefreshBody),  // 06
        SLOT(CDefaultPopupHandler_Slot7Body),  // 07
        SLOT(CDefaultPopupHandler_Slot8Body),  // 08
    },
};

// 0007bdc4
const VTable<23> CChooseManageAccountCtrl_table = {
    CChooseManageAccountCtrl_tableType,
    {
        SLOT(CChooseManageAccountOptionCtrl_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CCompositeControl_CreateChildrenBody),  // 02
        SLOT(CCompositeControl_DrawBody),  // 03
        SLOT(CCompositeControl_HandleInputBody),  // 04
        SLOT(CCompositeControl_MoveBody),  // 05
        SLOT(CCompositeControl_SetWidthBody),  // 06
        SLOT(CCompositeControl_SetHeightBody),  // 07
        SLOT(CCompositeControl_SetBoundsBody),  // 08
        SLOT(CCompositeControl_SetOriginBody),  // 09
        SLOT(CCompositeControl_SetFlag2Body),  // 10
        SLOT(CCompositeControl_SetVisibleBody),  // 11
        SLOT(CCompositeControl_SetFlag4Body),  // 12
        SLOT(CCommonControl_UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl_FirstChildBody),  // 14
        SLOT(CCompositeControl_LastChildBody),  // 15
        SLOT(CCompositeControl_NextChildBody),  // 16
        SLOT(CCompositeControl_FindChildBody),  // 17
        SLOT(CCompositeControl_InsertChildBody),  // 18
        SLOT(CCompositeControl_RemoveChildBody),  // 19
        SLOT(CCompositeControl_OnChildVisibilityBody),  // 20
        SLOT(CCompositeControl_LayoutChildrenBody),  // 21
        SLOT(CModalMessageControl_SelectionChangedBody),  // 22
    },
};

// 0007be38
const VTable<10> PasscodeValue_tableData = {
    PasscodeValue_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CPasscodeValue_FormatBody),  // 03
        SLOT(CPasscodeValue_SetTextBody),  // 04
        SLOT(CPasscodeValue_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CPasscodeValue_ResetBody),  // 07
        SLOT(CPasscodeValue_HandlerBody),  // 08
        SLOT(CPasscodeValue_DeletingDestructor),  // 09
    },
};

// 0007be6c
const VTable<9> StringValue_tableData = {
    StringValue_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CStringValue_FormatBody),  // 03
        SLOT(CStringValue_SetTextBody),  // 04
        SLOT(CStringValue_StateBody),  // 05
        SLOT(CStringValue_CheckTextBody),  // 06
        SLOT(CStringValue_ResetBody),  // 07
        SLOT(CStringValue_HandlerBody),  // 08
    },
};

// 0007be9c
const VTable<7> CMenuSystem_table = {
    CMenuSystem_tableType,
    {
        SLOT(CMenuSystem_HandlePadsBody),  // 00
        SLOT(CMenuSystem_GetButtonHintBody),  // 01
        SLOT(CMenuSystem_HandleButtonBody),  // 02
        SLOT(CMenuSystem_DrawBody),  // 03
        SLOT(CMenuSystem_HandleInputBody),  // 04
        SLOT(CMenuSystem_BackBody),  // 05
        SLOT(CMenuSystem_SetScreenBody),  // 06
    },
};

// 0007bec4
const VTable<9> CProgressHandler_table = {
    CProgressHandler_tableType,
    {
        SLOT(Console_86260),  // 00
        SLOT(CProgressHandler_HandleButtonBody),  // 01
        SLOT(CProgressHandler_GetButtonHintBody),  // 02
        SLOT(CDefaultPopupHandler_Slot3Body),  // 03
        SLOT(CDefaultPopupHandler_Slot4Body),  // 04
        SLOT(CDefaultPopupHandler_Slot5Body),  // 05
        SLOT(CDefaultPopupHandler_RefreshBody),  // 06
        SLOT(CProgressHandler_InputBody),  // 07
        SLOT(CDefaultPopupHandler_Slot8Body),  // 08
    },
};

// 0007bef4
const VTable<22> CProgressControl_table = {
    CProgressControl_tableType,
    {
        SLOT(CProgressControl_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CCompositeControl_CreateChildrenBody),  // 02
        SLOT(CCompositeControl_DrawBody),  // 03
        SLOT(CProgressControl_HandleInputBody),  // 04
        SLOT(CCompositeControl_MoveBody),  // 05
        SLOT(CCompositeControl_SetWidthBody),  // 06
        SLOT(CCompositeControl_SetHeightBody),  // 07
        SLOT(CCompositeControl_SetBoundsBody),  // 08
        SLOT(CCompositeControl_SetOriginBody),  // 09
        SLOT(CCompositeControl_SetFlag2Body),  // 10
        SLOT(CCompositeControl_SetVisibleBody),  // 11
        SLOT(CCompositeControl_SetFlag4Body),  // 12
        SLOT(CCommonControl_UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl_FirstChildBody),  // 14
        SLOT(CCompositeControl_LastChildBody),  // 15
        SLOT(CCompositeControl_NextChildBody),  // 16
        SLOT(CCompositeControl_FindChildBody),  // 17
        SLOT(CCompositeControl_InsertChildBody),  // 18
        SLOT(CCompositeControl_RemoveChildBody),  // 19
        SLOT(CCompositeControl_OnChildVisibilityBody),  // 20
        SLOT(CCompositeControl_LayoutChildrenBody),  // 21
    },
};

// 0007bf64
const VTable<16> CMemoryUnitScreen_table = {
    CMemoryUnitScreen_tableType,
    {
        SLOT(CMemoryUnitScreen_HandleButtonBody),  // 00
        SLOT(CMemoryUnitScreen_GetButtonHintBody),  // 01
        SLOT(CMemoryUnitScreen_DrawBody),  // 02
        SLOT(CMemoryUnitScreen_HandleInputBody),  // 03
        SLOT(CMenuScreen_SetTitleBody),  // 04
        SLOT(CMenuScreen_TitleBody),  // 05
        SLOT(CMenuScreen_ParentBody),  // 06
        SLOT(CMenuScreen_SetParentBody),  // 07
        SLOT(CMemoryUnitScreen_OnEnterBody),  // 08
        SLOT(CMenuScreen_OnLeaveBody),  // 09
        SLOT(ScreenClearHelp),  // 10
        SLOT(CMenuScreen_Slot11Body),  // 11
        SLOT(CMemoryUnitScreen_OnPopupResultBody),  // 12
        SLOT(ScreenNo13),  // 13
        SLOT(ScreenNo14),  // 14
        SLOT(CMenuScreen_Slot15Body),  // 15
    },
};

// 0007bfb8
const VTable<9> CUnitChooserHandler_table = {
    CUnitChooserHandler_tableType,
    {
        SLOT(Console_8626a),  // 00
        SLOT(CUnitChooserHandler_HandleButtonBody),  // 01
        SLOT(CUnitChooserHandler_GetButtonHintBody),  // 02
        SLOT(CModalMessageHandler_Slot3Body),  // 03
        SLOT(CModalMessageHandler_Slot4Body),  // 04
        SLOT(CDefaultPopupHandler_Slot5Body),  // 05
        SLOT(CUnitChooserHandler_RefreshBody),  // 06
        SLOT(Console_8627e),  // 07
        SLOT(CDefaultPopupHandler_Slot8Body),  // 08
    },
};

// 0007bfec
const VTable<23> CUnitChooser_table = {
    CUnitChooser_tableType,
    {
        SLOT(CUnitChooser_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CCompositeControl_CreateChildrenBody),  // 02
        SLOT(CCompositeControl_DrawBody),  // 03
        SLOT(CUnitChooser_HandleInputBody),  // 04
        SLOT(CCompositeControl_MoveBody),  // 05
        SLOT(CCompositeControl_SetWidthBody),  // 06
        SLOT(CCompositeControl_SetHeightBody),  // 07
        SLOT(CCompositeControl_SetBoundsBody),  // 08
        SLOT(CCompositeControl_SetOriginBody),  // 09
        SLOT(CCompositeControl_SetFlag2Body),  // 10
        SLOT(CCompositeControl_SetVisibleBody),  // 11
        SLOT(CCompositeControl_SetFlag4Body),  // 12
        SLOT(CCommonControl_UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl_FirstChildBody),  // 14
        SLOT(CCompositeControl_LastChildBody),  // 15
        SLOT(CCompositeControl_NextChildBody),  // 16
        SLOT(CCompositeControl_FindChildBody),  // 17
        SLOT(CCompositeControl_InsertChildBody),  // 18
        SLOT(CCompositeControl_RemoveChildBody),  // 19
        SLOT(CCompositeControl_OnChildVisibilityBody),  // 20
        SLOT(CCompositeControl_LayoutChildrenBody),  // 21
        SLOT(CUnitChooser_SelectionChangedBody),  // 22
    },
};

// 0007c060
const VTable<9> CUnitActionsHandler_table = {
    CUnitActionsHandler_tableType,
    {
        SLOT(Console_86274),  // 00
        SLOT(CModalMessageHandler_HandleButtonBody),  // 01
        SLOT(CModalMessageHandler_GetButtonHintBody),  // 02
        SLOT(CModalMessageHandler_Slot3Body),  // 03
        SLOT(CModalMessageHandler_Slot4Body),  // 04
        SLOT(CDefaultPopupHandler_Slot5Body),  // 05
        SLOT(CUnitActionsHandler_RefreshBody),  // 06
        SLOT(CDefaultPopupHandler_Slot7Body),  // 07
        SLOT(CDefaultPopupHandler_Slot8Body),  // 08
    },
};

// 0007c094
const VTable<23> CUnitActions_table = {
    CUnitActions_tableType,
    {
        SLOT(CUnitActions_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CCompositeControl_CreateChildrenBody),  // 02
        SLOT(CCompositeControl_DrawBody),  // 03
        SLOT(CCompositeControl_HandleInputBody),  // 04
        SLOT(CCompositeControl_MoveBody),  // 05
        SLOT(CCompositeControl_SetWidthBody),  // 06
        SLOT(CCompositeControl_SetHeightBody),  // 07
        SLOT(CCompositeControl_SetBoundsBody),  // 08
        SLOT(CCompositeControl_SetOriginBody),  // 09
        SLOT(CCompositeControl_SetFlag2Body),  // 10
        SLOT(CCompositeControl_SetVisibleBody),  // 11
        SLOT(CCompositeControl_SetFlag4Body),  // 12
        SLOT(CCommonControl_UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl_FirstChildBody),  // 14
        SLOT(CCompositeControl_LastChildBody),  // 15
        SLOT(CCompositeControl_NextChildBody),  // 16
        SLOT(CCompositeControl_FindChildBody),  // 17
        SLOT(CCompositeControl_InsertChildBody),  // 18
        SLOT(CCompositeControl_RemoveChildBody),  // 19
        SLOT(CCompositeControl_OnChildVisibilityBody),  // 20
        SLOT(CCompositeControl_LayoutChildrenBody),  // 21
        SLOT(CUnitActions_SelectionChangedBody),  // 22
    },
};

// 0007c124
const VTable<9> DebugMachineName_tableData = {
    DebugMachineName_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CDebugMachineName_FormatBody),  // 03
        SLOT(CDebugMachineName_SetTextBody),  // 04
        SLOT(CDebugMachineName_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CDebugMachineName_ResetBody),  // 07
        SLOT(CDebugMachineName_HandlerBody),  // 08
    },
};

// 0007c154
const VTable<1> DebugIpConfig_toggleTableData = {
    DebugIpConfig_toggleTableDataType,
    {
        SLOT(DebugIpConfigToggle_ToggleBody),  // 00
    },
};

// 0007c160
const VTable<9> DebugIpConfig_tableData = {
    DebugIpConfig_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CDebugIpConfig_FormatBody),  // 03
        SLOT(CDebugIpConfig_SetTextBody),  // 04
        SLOT(CDebugIpConfig_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CDebugIpConfig_HandlerBody),  // 08
    },
};

// 0007c190
const VTable<9> DebugIpAddress_tableData = {
    DebugIpAddress_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CDebugIpAddress_FormatBody),  // 03
        SLOT(CDebugIpAddress_SetTextBody),  // 04
        SLOT(CDebugIpAddress_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CDebugIpAddress_HandlerBody),  // 08
    },
};

// 0007c1c0
const VTable<9> DebugSubnetMask_tableData = {
    DebugSubnetMask_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CDebugSubnetMask_FormatBody),  // 03
        SLOT(CDebugSubnetMask_SetTextBody),  // 04
        SLOT(CDebugSubnetMask_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CDebugSubnetMask_HandlerBody),  // 08
    },
};

// 0007c1f0
const VTable<9> DebugGateway_tableData = {
    DebugGateway_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CDebugGateway_FormatBody),  // 03
        SLOT(CDebugGateway_SetTextBody),  // 04
        SLOT(CDebugGateway_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CDebugGateway_HandlerBody),  // 08
    },
};

// 0007c220
const VTable<9> DebugFactoryEA_tableData = {
    DebugFactoryEA_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CDebugFactoryEA_FormatBody),  // 03
        SLOT(CDebugFactoryEA_SetTextBody),  // 04
        SLOT(CDebugFactoryEA_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CDebugFactoryEA_HandlerBody),  // 08
    },
};

// 0007c250
const VTable<1> TitleIpConfig_toggleTableData = {
    TitleIpConfig_toggleTableDataType,
    {
        SLOT(TitleIpConfigToggle_ToggleBody),  // 00
    },
};

// 0007c25c
const VTable<9> TitleIpConfig_tableData = {
    TitleIpConfig_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CTitleIpConfig_FormatBody),  // 03
        SLOT(CTitleIpConfig_SetTextBody),  // 04
        SLOT(CTitleIpConfig_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CTitleIpConfig_HandlerBody),  // 08
    },
};

// 0007c28c
const VTable<9> TitleIpAddress_tableData = {
    TitleIpAddress_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CTitleIpAddress_FormatBody),  // 03
        SLOT(CTitleIpAddress_SetTextBody),  // 04
        SLOT(CTitleIpAddress_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CTitleIpAddress_HandlerBody),  // 08
    },
};

// 0007c2bc
const VTable<9> TitleSubnetMask_tableData = {
    TitleSubnetMask_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CTitleSubnetMask_FormatBody),  // 03
        SLOT(CTitleSubnetMask_SetTextBody),  // 04
        SLOT(CTitleSubnetMask_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CTitleSubnetMask_HandlerBody),  // 08
    },
};

// 0007c2ec
const VTable<9> TitleGateway_tableData = {
    TitleGateway_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CTitleGateway_FormatBody),  // 03
        SLOT(CTitleGateway_SetTextBody),  // 04
        SLOT(CTitleGateway_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CTitleGateway_HandlerBody),  // 08
    },
};

// 0007c31c
const VTable<1> TitleDNSConfig_toggleTableData = {
    TitleDNSConfig_toggleTableDataType,
    {
        SLOT(TitleDNSConfigToggle_ToggleBody),  // 00
    },
};

// 0007c328
const VTable<9> TitleDNSConfig_tableData = {
    TitleDNSConfig_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CTitleDNSConfig_FormatBody),  // 03
        SLOT(CTitleDNSConfig_SetTextBody),  // 04
        SLOT(CTitleDNSConfig_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CTitleDNSConfig_HandlerBody),  // 08
    },
};

// 0007c358
const VTable<9> TitlePrimaryDNS_tableData = {
    TitlePrimaryDNS_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CTitlePrimaryDNS_FormatBody),  // 03
        SLOT(CTitlePrimaryDNS_SetTextBody),  // 04
        SLOT(CTitlePrimaryDNS_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CTitlePrimaryDNS_HandlerBody),  // 08
    },
};

// 0007c388
const VTable<9> TitleSecondaryDNS_tableData = {
    TitleSecondaryDNS_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CTitleSecondaryDNS_FormatBody),  // 03
        SLOT(CTitleSecondaryDNS_SetTextBody),  // 04
        SLOT(CTitleSecondaryDNS_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CTitleSecondaryDNS_HandlerBody),  // 08
    },
};

// 0007c3b8
const VTable<1> TitlePPPOEConfig_toggleTableData = {
    TitlePPPOEConfig_toggleTableDataType,
    {
        SLOT(TitlePPPOEConfigToggle_ToggleBody),  // 00
    },
};

// 0007c3c4
const VTable<9> TitlePPPOEConfig_tableData = {
    TitlePPPOEConfig_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CTitlePPPOEConfig_FormatBody),  // 03
        SLOT(CTitlePPPOEConfig_SetTextBody),  // 04
        SLOT(CTitlePPPOEConfig_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CTitlePPPOEConfig_HandlerBody),  // 08
    },
};

// 0007c3f4
const VTable<9> TitlePPPOEUserName_tableData = {
    TitlePPPOEUserName_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CTitlePPPOEUserName_FormatBody),  // 03
        SLOT(CTitlePPPOEUserName_SetTextBody),  // 04
        SLOT(CTitlePPPOEUserName_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CTitlePPPOEUserName_HandlerBody),  // 08
    },
};

// 0007c424
const VTable<9> TitlePPPOEPassword_tableData = {
    TitlePPPOEPassword_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CTitlePPPOEPassword_FormatBody),  // 03
        SLOT(CTitlePPPOEPassword_SetTextBody),  // 04
        SLOT(CTitlePPPOEPassword_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CTitlePPPOEPassword_HandlerBody),  // 08
    },
};

// 0007c454
const VTable<9> TitlePPPOEServiceName_tableData = {
    TitlePPPOEServiceName_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CTitlePPPOEServiceName_FormatBody),  // 03
        SLOT(CTitlePPPOEServiceName_SetTextBody),  // 04
        SLOT(CTitlePPPOEServiceName_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CTitlePPPOEServiceName_HandlerBody),  // 08
    },
};

// 0007c484
const VTable<9> TitleHostName_tableData = {
    TitleHostName_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CTitleHostName_FormatBody),  // 03
        SLOT(CTitleHostName_SetTextBody),  // 04
        SLOT(CTitleHostName_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CTitleHostName_HandlerBody),  // 08
    },
};

// 0007c4b4
const VTable<9> TitleMACAddress_tableData = {
    TitleMACAddress_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CTitleMACAddress_FormatBody),  // 03
        SLOT(CTitleMACAddress_SetTextBody),  // 04
        SLOT(CTitleMACAddress_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CTitleMACAddress_HandlerBody),  // 08
    },
};

// 0007c4e4
const VTable<9> TitleFactoryEA_tableData = {
    TitleFactoryEA_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CTitleFactoryEA_FormatBody),  // 03
        SLOT(CTitleFactoryEA_SetTextBody),  // 04
        SLOT(CTitleFactoryEA_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CTitleFactoryEA_HandlerBody),  // 08
    },
};

// 0007c514
const VTable<9> CPasscodeHandler_table = {
    CPasscodeHandler_tableType,
    {
        SLOT(Console_86288),  // 00
        SLOT(CPasscodeHandler_HandleButtonBody),  // 01
        SLOT(CPasscodeHandler_GetButtonHintBody),  // 02
        SLOT(CDefaultPopupHandler_Slot3Body),  // 03
        SLOT(CDefaultPopupHandler_Slot4Body),  // 04
        SLOT(CDefaultPopupHandler_Slot5Body),  // 05
        SLOT(CPasscodeHandler_RefreshBody),  // 06
        SLOT(CDefaultPopupHandler_Slot7Body),  // 07
        SLOT(CDefaultPopupHandler_Slot8Body),  // 08
    },
};

// 0007c544
const VTable<22> CPasscodeCtrl_table = {
    CPasscodeCtrl_tableType,
    {
        SLOT(CPasscodeCtrl_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CCompositeControl_CreateChildrenBody),  // 02
        SLOT(CCompositeControl_DrawBody),  // 03
        SLOT(CCompositeControl_HandleInputBody),  // 04
        SLOT(CCompositeControl_MoveBody),  // 05
        SLOT(CCompositeControl_SetWidthBody),  // 06
        SLOT(CCompositeControl_SetHeightBody),  // 07
        SLOT(CCompositeControl_SetBoundsBody),  // 08
        SLOT(CCompositeControl_SetOriginBody),  // 09
        SLOT(CCompositeControl_SetFlag2Body),  // 10
        SLOT(CCompositeControl_SetVisibleBody),  // 11
        SLOT(CCompositeControl_SetFlag4Body),  // 12
        SLOT(CCommonControl_UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl_FirstChildBody),  // 14
        SLOT(CCompositeControl_LastChildBody),  // 15
        SLOT(CCompositeControl_NextChildBody),  // 16
        SLOT(CCompositeControl_FindChildBody),  // 17
        SLOT(CCompositeControl_InsertChildBody),  // 18
        SLOT(CCompositeControl_RemoveChildBody),  // 19
        SLOT(CCompositeControl_OnChildVisibilityBody),  // 20
        SLOT(CCompositeControl_LayoutChildrenBody),  // 21
    },
};

// 0007c5cc
const VTable<4> CProgramItemEntry_table = {
    CProgramItemEntry_tableType,
    {
        SLOT(CProgramItemEntry_SetScreenBody),  // 00
        SLOT(CProgramItemEntry_HandleButtonBody),  // 01
        SLOT(CProgramItemEntry_GetButtonHintBody),  // 02
        SLOT(CProgramItemEntry_HighlightedBody),  // 03
    },
};

// 0007c5e4
const VTable<22> CProgramItem_table = {
    CProgramItem_tableType,
    {
        SLOT(CProgramItem_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CCompositeControl_CreateChildrenBody),  // 02
        SLOT(CCompositeControl_DrawBody),  // 03
        SLOT(CCompositeControl_HandleInputBody),  // 04
        SLOT(CCompositeControl_MoveBody),  // 05
        SLOT(CCompositeControl_SetWidthBody),  // 06
        SLOT(CCompositeControl_SetHeightBody),  // 07
        SLOT(CCompositeControl_SetBoundsBody),  // 08
        SLOT(CCompositeControl_SetOriginBody),  // 09
        SLOT(CCompositeControl_SetFlag2Body),  // 10
        SLOT(CCompositeControl_SetVisibleBody),  // 11
        SLOT(CCompositeControl_SetFlag4Body),  // 12
        SLOT(CCommonControl_UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl_FirstChildBody),  // 14
        SLOT(CCompositeControl_LastChildBody),  // 15
        SLOT(CCompositeControl_NextChildBody),  // 16
        SLOT(CCompositeControl_FindChildBody),  // 17
        SLOT(CCompositeControl_InsertChildBody),  // 18
        SLOT(CCompositeControl_RemoveChildBody),  // 19
        SLOT(CCompositeControl_OnChildVisibilityBody),  // 20
        SLOT(CCompositeControl_LayoutChildrenBody),  // 21
    },
};

// 0007c654
const VTable<4> CSubMenuItem_item_table = {
    CSubMenuItem_item_tableType,
    {
        SLOT(CSubMenuItemEntry_SetScreenBody),  // 00
        SLOT(CSubMenuItemEntry_HandleButtonBody),  // 01
        SLOT(CSubMenuItemEntry_GetButtonHintBody),  // 02
        SLOT(CSubMenuItemEntry_HighlightedBody),  // 03
    },
};

// 0007c66c
const VTable<22> CSubMenuItem_table = {
    CSubMenuItem_tableType,
    {
        SLOT(CSubMenuItem_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CCompositeControl_CreateChildrenBody),  // 02
        SLOT(CCompositeControl_DrawBody),  // 03
        SLOT(CCompositeControl_HandleInputBody),  // 04
        SLOT(CCompositeControl_MoveBody),  // 05
        SLOT(CCompositeControl_SetWidthBody),  // 06
        SLOT(CCompositeControl_SetHeightBody),  // 07
        SLOT(CCompositeControl_SetBoundsBody),  // 08
        SLOT(CCompositeControl_SetOriginBody),  // 09
        SLOT(CCompositeControl_SetFlag2Body),  // 10
        SLOT(CCompositeControl_SetVisibleBody),  // 11
        SLOT(CCompositeControl_SetFlag4Body),  // 12
        SLOT(CCommonControl_UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl_FirstChildBody),  // 14
        SLOT(CCompositeControl_LastChildBody),  // 15
        SLOT(CCompositeControl_NextChildBody),  // 16
        SLOT(CCompositeControl_FindChildBody),  // 17
        SLOT(CCompositeControl_InsertChildBody),  // 18
        SLOT(CCompositeControl_RemoveChildBody),  // 19
        SLOT(CCompositeControl_OnChildVisibilityBody),  // 20
        SLOT(CCompositeControl_LayoutChildrenBody),  // 21
    },
};

// 0007c6dc
const VTable<10> DateTimeValue_tableData = {
    DateTimeValue_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CDateTimeValue_FormatBody),  // 03
        SLOT(CDateTimeValue_SetTextBody),  // 04
        SLOT(CDateTimeValue_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CDateTimeValue_ResetBody),  // 07
        SLOT(CDateTimeValue_HandlerBody),  // 08
        SLOT(CDateTimeValue_DeletingDestructor),  // 09
    },
};

// 0007c710
const VTable<12> TimeZoneValue_tableData = {
    TimeZoneValue_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CEnumValueItem_FormatBody),  // 03
        SLOT(CEnumValueItem_SetTextBody),  // 04
        SLOT(CTimeZoneValue_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CTimeZoneValue_ResetBody),  // 07
        SLOT(CEnumValueItem_HandlerBody),  // 08
        SLOT(CTimeZoneValue_DeletingDestructor),  // 09
        SLOT(CTimeZoneValue_SetBody),  // 10
        SLOT(CTimeZoneValue_GetBody),  // 11
    },
};

// 0007c750
const VTable<12> UseDaylightSavings_tableData = {
    UseDaylightSavings_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CEnumValueItem_FormatBody),  // 03
        SLOT(CEnumValueItem_SetTextBody),  // 04
        SLOT(CUseDaylightSavings_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CUseDaylightSavings_ResetBody),  // 07
        SLOT(CEnumValueItem_HandlerBody),  // 08
        SLOT(CUseDaylightSavings_DeletingDestructor),  // 09
        SLOT(CUseDaylightSavings_SetBody),  // 10
        SLOT(CUseDaylightSavings_GetBody),  // 11
    },
};

// 0007c790
const VTable<12> AutoLogonValue_tableData = {
    AutoLogonValue_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CEnumValueItem_FormatBody),  // 03
        SLOT(CEnumValueItem_SetTextBody),  // 04
        SLOT(CAutoLogonValue_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CEnumValueItem_HandlerBody),  // 08
        SLOT(CAutoLogonValue_DeletingDestructor),  // 09
        SLOT(CAutoLogonValue_SetBody),  // 10
        SLOT(CAutoLogonValue_GetBody),  // 11
    },
};

// 0007c7d0
const VTable<12> LanguageValue_tableData = {
    LanguageValue_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CLanguageValue_FormatBody),  // 03
        SLOT(CEnumValueItem_SetTextBody),  // 04
        SLOT(CLanguageValue_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CLanguageValue_ResetBody),  // 07
        SLOT(CEnumValueItem_HandlerBody),  // 08
        SLOT(CLanguageValue_DeletingDestructor),  // 09
        SLOT(CLanguageValue_SetBody),  // 10
        SLOT(CLanguageValue_GetBody),  // 11
    },
};

// 0007c810
const VTable<12> LauncherLanguageValue_tableData = {
    LauncherLanguageValue_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CLauncherLanguageValue_FormatBody),  // 03
        SLOT(CEnumValueItem_SetTextBody),  // 04
        SLOT(CLauncherLanguageValue_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CLauncherLanguageValue_ResetBody),  // 07
        SLOT(CEnumValueItem_HandlerBody),  // 08
        SLOT(CLauncherLanguageValue_DeletingDestructor),  // 09
        SLOT(CLauncherLanguageValue_SetBody),  // 10
        SLOT(CLauncherLanguageValue_GetBody),  // 11
    },
};

// 0007c850
const VTable<12> LauncherViewValue_tableData = {
    LauncherViewValue_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CLauncherViewValue_FormatBody),  // 03
        SLOT(CEnumValueItem_SetTextBody),  // 04
        SLOT(CLauncherViewValue_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CEnumValueItem_HandlerBody),  // 08
        SLOT(CLauncherViewValue_DeletingDestructor),  // 09
        SLOT(CLauncherViewValue_SetBody),  // 10
        SLOT(CLauncherViewValue_GetBody),  // 11
    },
};

// 0007c890
const VTable<12> GameRegionValue_tableData = {
    GameRegionValue_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CGameRegionValue_FormatBody),  // 03
        SLOT(CEnumValueItem_SetTextBody),  // 04
        SLOT(CGameRegionValue_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CEnumValueItem_HandlerBody),  // 08
        SLOT(CGameRegionValue_DeletingDestructor),  // 09
        SLOT(CGameRegionValue_SetBody),  // 10
        SLOT(CGameRegionValue_GetBody),  // 11
    },
};

// 0007c8d0
const VTable<12> AvRegionValue_tableData = {
    AvRegionValue_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CEnumValueItem_FormatBody),  // 03
        SLOT(CEnumValueItem_SetTextBody),  // 04
        SLOT(CAvRegionValue_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CEnumValueItem_HandlerBody),  // 08
        SLOT(CAvRegionValue_DeletingDestructor),  // 09
        SLOT(CAvRegionValue_SetBody),  // 10
        SLOT(CAvRegionValue_GetBody),  // 11
    },
};

// 0007c910
const VTable<12> ScreenFormatValue_tableData = {
    ScreenFormatValue_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CEnumValueItem_FormatBody),  // 03
        SLOT(CEnumValueItem_SetTextBody),  // 04
        SLOT(CScreenFormatValue_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CEnumValueItem_HandlerBody),  // 08
        SLOT(CScreenFormatValue_DeletingDestructor),  // 09
        SLOT(CScreenFormatValue_SetBody),  // 10
        SLOT(CScreenFormatValue_GetBody),  // 11
    },
};

// 0007c950
const VTable<12> Enable480PValue_tableData = {
    Enable480PValue_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CEnumValueItem_FormatBody),  // 03
        SLOT(CEnumValueItem_SetTextBody),  // 04
        SLOT(CEnable480PValue_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CEnumValueItem_HandlerBody),  // 08
        SLOT(CEnable480PValue_DeletingDestructor),  // 09
        SLOT(CEnable480PValue_SetBody),  // 10
        SLOT(CEnable480PValue_GetBody),  // 11
    },
};

// 0007c990
const VTable<12> Enable720PValue_tableData = {
    Enable720PValue_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CEnumValueItem_FormatBody),  // 03
        SLOT(CEnumValueItem_SetTextBody),  // 04
        SLOT(CEnable720PValue_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CEnumValueItem_HandlerBody),  // 08
        SLOT(CEnable720PValue_DeletingDestructor),  // 09
        SLOT(CEnable720PValue_SetBody),  // 10
        SLOT(CEnable720PValue_GetBody),  // 11
    },
};

// 0007c9d0
const VTable<12> Enable1080IValue_tableData = {
    Enable1080IValue_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CEnumValueItem_FormatBody),  // 03
        SLOT(CEnumValueItem_SetTextBody),  // 04
        SLOT(CEnable1080IValue_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CEnumValueItem_HandlerBody),  // 08
        SLOT(CEnable1080IValue_DeletingDestructor),  // 09
        SLOT(CEnable1080IValue_SetBody),  // 10
        SLOT(CEnable1080IValue_GetBody),  // 11
    },
};

// 0007ca10
const VTable<12> EnablePAL60Value_tableData = {
    EnablePAL60Value_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CEnumValueItem_FormatBody),  // 03
        SLOT(CEnumValueItem_SetTextBody),  // 04
        SLOT(CEnablePAL60Value_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CEnumValueItem_HandlerBody),  // 08
        SLOT(CEnablePAL60Value_DeletingDestructor),  // 09
        SLOT(CEnablePAL60Value_SetBody),  // 10
        SLOT(CEnablePAL60Value_GetBody),  // 11
    },
};

// 0007ca50
const VTable<12> SpeakersValue_tableData = {
    SpeakersValue_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CEnumValueItem_FormatBody),  // 03
        SLOT(CEnumValueItem_SetTextBody),  // 04
        SLOT(CSpeakersValue_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CEnumValueItem_HandlerBody),  // 08
        SLOT(CSpeakersValue_DeletingDestructor),  // 09
        SLOT(CSpeakersValue_SetBody),  // 10
        SLOT(CSpeakersValue_GetBody),  // 11
    },
};

// 0007ca90
const VTable<12> EnableDolbyDigitalValue_tableData = {
    EnableDolbyDigitalValue_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CEnumValueItem_FormatBody),  // 03
        SLOT(CEnumValueItem_SetTextBody),  // 04
        SLOT(CEnableDolbyDigitalValue_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CEnumValueItem_HandlerBody),  // 08
        SLOT(CEnableDolbyDigitalValue_DeletingDestructor),  // 09
        SLOT(CEnableDolbyDigitalValue_SetBody),  // 10
        SLOT(CEnableDolbyDigitalValue_GetBody),  // 11
    },
};

// 0007cad0
const VTable<12> EnableDTSValue_tableData = {
    EnableDTSValue_tableDataType,
    {
        SLOT(CValueItem_TitleBody),  // 00
        SLOT(CValueItem_ShowHelpBody),  // 01
        SLOT(CValueItem_CaptionBody),  // 02
        SLOT(CEnumValueItem_FormatBody),  // 03
        SLOT(CEnumValueItem_SetTextBody),  // 04
        SLOT(CEnableDTSValue_StateBody),  // 05
        SLOT(CValueItem_CheckTextBody),  // 06
        SLOT(CValueItem_ResetBody),  // 07
        SLOT(CEnumValueItem_HandlerBody),  // 08
        SLOT(CEnableDTSValue_DeletingDestructor),  // 09
        SLOT(CEnableDTSValue_SetBody),  // 10
        SLOT(CEnableDTSValue_GetBody),  // 11
    },
};

// 0007cb10
const VTable<4> CQosTest_table = {
    CQosTest_tableType,
    {
        SLOT(CQosTest_UnusedBody),  // 00
        SLOT(CQosTest_HandleButtonBody),  // 01
        SLOT(CQosTest_GetButtonHintBody),  // 02
        SLOT(CQosTest_RefreshBody),  // 03
    },
};

// 0007cb2c
const VTable<22> CQosTestControl_table = {
    CQosTestControl_tableType,
    {
        SLOT(Console_86292),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CCompositeControl_CreateChildrenBody),  // 02
        SLOT(CCompositeControl_DrawBody),  // 03
        SLOT(CCompositeControl_HandleInputBody),  // 04
        SLOT(CCompositeControl_MoveBody),  // 05
        SLOT(CCompositeControl_SetWidthBody),  // 06
        SLOT(CCompositeControl_SetHeightBody),  // 07
        SLOT(CCompositeControl_SetBoundsBody),  // 08
        SLOT(CCompositeControl_SetOriginBody),  // 09
        SLOT(CCompositeControl_SetFlag2Body),  // 10
        SLOT(CCompositeControl_SetVisibleBody),  // 11
        SLOT(CCompositeControl_SetFlag4Body),  // 12
        SLOT(CCommonControl_UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl_FirstChildBody),  // 14
        SLOT(CCompositeControl_LastChildBody),  // 15
        SLOT(CCompositeControl_NextChildBody),  // 16
        SLOT(CCompositeControl_FindChildBody),  // 17
        SLOT(CCompositeControl_InsertChildBody),  // 18
        SLOT(CCompositeControl_RemoveChildBody),  // 19
        SLOT(CCompositeControl_OnChildVisibilityBody),  // 20
        SLOT(CCompositeControl_LayoutChildrenBody),  // 21
    },
};

// 0007cbbc
const VTable<17> CValueMenuScreen_table = {
    CValueMenuScreen_tableType,
    {
        SLOT(CValueMenuScreen_HandleButtonBody),  // 00
        SLOT(CValueMenuScreen_GetButtonHintBody),  // 01
        SLOT(CValueMenuScreen_DrawBody),  // 02
        SLOT(CValueMenuScreen_HandleInputBody),  // 03
        SLOT(CMenuScreen_SetTitleBody),  // 04
        SLOT(CMenuScreen_TitleBody),  // 05
        SLOT(CMenuScreen_ParentBody),  // 06
        SLOT(CMenuScreen_SetParentBody),  // 07
        SLOT(CValueMenuScreen_OnEnterBody),  // 08
        SLOT(CValueMenuScreen_OnLeaveBody),  // 09
        SLOT(CValueMenuScreen_RefreshBody),  // 10
        SLOT(CMenuScreen_Slot11Body),  // 11
        SLOT(CMenuScreen_OnPopupResultBody),  // 12
        SLOT(CValueMenuScreen_Slot13Body),  // 13
        SLOT(CValueMenuScreen_Slot14Body),  // 14
        SLOT(CMenuScreen_Slot15Body),  // 15
        SLOT(CValueMenuScreen_InitBody),  // 16
    },
};

// 0007cc14
const VTable<3> ToggleItem_listenerTableData = {
    ToggleItem_listenerTableDataType,
    {
        SLOT(CToggleItemChanges_Slot0Body),  // 00
        SLOT(CToggleItemChanges_Slot1Body),  // 01
        SLOT(CToggleItemChanges_Slot2Body),  // 02
    },
};

// 0007cc28
const VTable<4> ToggleItem_entryTableData = {
    ToggleItem_entryTableDataType,
    {
        SLOT(CToggleValueMenuItem_SetScreenBody),  // 00
        SLOT(CToggleValueMenuItem_HandleButtonBody),  // 01
        SLOT(CToggleValueMenuItem_GetButtonHintBody),  // 02
        SLOT(CToggleValueMenuItem_HighlightedBody),  // 03
    },
};

// 0007cc44
const VTable<22> ToggleItem_controlTableData = {
    ToggleItem_controlTableDataType,
    {
        SLOT(Console_8629c),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CCompositeControl_CreateChildrenBody),  // 02
        SLOT(CValueMenuItemControl_DrawToggleBody),  // 03
        SLOT(CCompositeControl_HandleInputBody),  // 04
        SLOT(CCompositeControl_MoveBody),  // 05
        SLOT(CCompositeControl_SetWidthBody),  // 06
        SLOT(CCompositeControl_SetHeightBody),  // 07
        SLOT(CCompositeControl_SetBoundsBody),  // 08
        SLOT(CCompositeControl_SetOriginBody),  // 09
        SLOT(CCompositeControl_SetFlag2Body),  // 10
        SLOT(CCompositeControl_SetVisibleBody),  // 11
        SLOT(CCompositeControl_SetFlag4Body),  // 12
        SLOT(CCommonControl_UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl_FirstChildBody),  // 14
        SLOT(CCompositeControl_LastChildBody),  // 15
        SLOT(CCompositeControl_NextChildBody),  // 16
        SLOT(CCompositeControl_FindChildBody),  // 17
        SLOT(CCompositeControl_InsertChildBody),  // 18
        SLOT(CCompositeControl_RemoveChildBody),  // 19
        SLOT(CCompositeControl_OnChildVisibilityBody),  // 20
        SLOT(CCompositeControl_LayoutChildrenBody),  // 21
    },
};

// 0007ccb4
const VTable<3> ValueItem_listenerTableData = {
    ValueItem_listenerTableDataType,
    {
        SLOT(CValueItemChanges_Slot0Body),  // 00
        SLOT(CValueItemChanges_Slot1Body),  // 01
        SLOT(CValueItemChanges_Slot2Body),  // 02
    },
};

// 0007ccc8
const VTable<4> ValueItem_entryTableData = {
    ValueItem_entryTableDataType,
    {
        SLOT(CValueMenuItem_SetScreenBody),  // 00
        SLOT(CValueMenuItem_HandleButtonBody),  // 01
        SLOT(CValueMenuItem_GetButtonHintBody),  // 02
        SLOT(CValueMenuItem_HighlightedBody),  // 03
    },
};

// 0007cce4
const VTable<22> ValueItem_controlTableData = {
    ValueItem_controlTableDataType,
    {
        SLOT(Console_862a6),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CCompositeControl_CreateChildrenBody),  // 02
        SLOT(CValueMenuItemControl_DrawValueBody),  // 03
        SLOT(CCompositeControl_HandleInputBody),  // 04
        SLOT(CCompositeControl_MoveBody),  // 05
        SLOT(CCompositeControl_SetWidthBody),  // 06
        SLOT(CCompositeControl_SetHeightBody),  // 07
        SLOT(CCompositeControl_SetBoundsBody),  // 08
        SLOT(CCompositeControl_SetOriginBody),  // 09
        SLOT(CCompositeControl_SetFlag2Body),  // 10
        SLOT(CCompositeControl_SetVisibleBody),  // 11
        SLOT(CCompositeControl_SetFlag4Body),  // 12
        SLOT(CCommonControl_UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl_FirstChildBody),  // 14
        SLOT(CCompositeControl_LastChildBody),  // 15
        SLOT(CCompositeControl_NextChildBody),  // 16
        SLOT(CCompositeControl_FindChildBody),  // 17
        SLOT(CCompositeControl_InsertChildBody),  // 18
        SLOT(CCompositeControl_RemoveChildBody),  // 19
        SLOT(CCompositeControl_OnChildVisibilityBody),  // 20
        SLOT(CCompositeControl_LayoutChildrenBody),  // 21
    },
};

// 0007cd54
const VTable<9> CKeyboardHandler_table = {
    CKeyboardHandler_tableType,
    {
        SLOT(CKeyboardHandler_DeletingDestructor),  // 00
        SLOT(CKeyboardHandler_HandleButtonBody),  // 01
        SLOT(CKeyboardHandler_GetButtonHintBody),  // 02
        SLOT(CDefaultPopupHandler_Slot3Body),  // 03
        SLOT(CDefaultPopupHandler_Slot4Body),  // 04
        SLOT(CDefaultPopupHandler_Slot5Body),  // 05
        SLOT(CKeyboardHandler_RefreshBody),  // 06
        SLOT(CDefaultPopupHandler_Slot7Body),  // 07
        SLOT(CDefaultPopupHandler_Slot8Body),  // 08
    },
};

// 0007cd84
const VTable<22> CVirtualKeyboard_table = {
    CVirtualKeyboard_tableType,
    {
        SLOT(CVirtualKeyboard_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CCompositeControl_CreateChildrenBody),  // 02
        SLOT(CCompositeControl_DrawBody),  // 03
        SLOT(CCompositeControl_HandleInputBody),  // 04
        SLOT(CCompositeControl_MoveBody),  // 05
        SLOT(CCompositeControl_SetWidthBody),  // 06
        SLOT(CCompositeControl_SetHeightBody),  // 07
        SLOT(CCompositeControl_SetBoundsBody),  // 08
        SLOT(CCompositeControl_SetOriginBody),  // 09
        SLOT(CCompositeControl_SetFlag2Body),  // 10
        SLOT(CCompositeControl_SetVisibleBody),  // 11
        SLOT(CCompositeControl_SetFlag4Body),  // 12
        SLOT(CCommonControl_UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl_FirstChildBody),  // 14
        SLOT(CCompositeControl_LastChildBody),  // 15
        SLOT(CCompositeControl_NextChildBody),  // 16
        SLOT(CCompositeControl_FindChildBody),  // 17
        SLOT(CCompositeControl_InsertChildBody),  // 18
        SLOT(CCompositeControl_RemoveChildBody),  // 19
        SLOT(CCompositeControl_OnChildVisibilityBody),  // 20
        SLOT(CCompositeControl_LayoutChildrenBody),  // 21
    },
};

// 0007cdf4
const VTable<16> CWipeScreen_table = {
    CWipeScreen_tableType,
    {
        SLOT(WipeScreenButton),  // 00
        SLOT(WipeScreenHint),  // 01
        SLOT(WipeScreenDraw),  // 02
        SLOT(WipeScreenInput),  // 03
        SLOT(CMenuScreen_SetTitleBody),  // 04
        SLOT(CMenuScreen_TitleBody),  // 05
        SLOT(CMenuScreen_ParentBody),  // 06
        SLOT(CMenuScreen_SetParentBody),  // 07
        SLOT(WipeScreenEnter),  // 08
        SLOT(CMenuScreen_OnLeaveBody),  // 09
        SLOT(ScreenClearHelp),  // 10
        SLOT(CMenuScreen_Slot11Body),  // 11
        SLOT(WipeScreenResult),  // 12
        SLOT(ScreenNo13),  // 13
        SLOT(ScreenNo14),  // 14
        SLOT(CMenuScreen_Slot15Body),  // 15
    },
};

// 0007ce4c
const VTable<16> CRestoreScreen_table = {
    CRestoreScreen_tableType,
    {
        SLOT(ConfirmScreenButton),  // 00
        SLOT(ConfirmScreenHint),  // 01
        SLOT(ConfirmScreenDraw),  // 02
        SLOT(ConfirmScreenInput),  // 03
        SLOT(CMenuScreen_SetTitleBody),  // 04
        SLOT(CMenuScreen_TitleBody),  // 05
        SLOT(CMenuScreen_ParentBody),  // 06
        SLOT(CMenuScreen_SetParentBody),  // 07
        SLOT(RestoreScreenEnter),  // 08
        SLOT(CMenuScreen_OnLeaveBody),  // 09
        SLOT(ScreenClearHelp),  // 10
        SLOT(CMenuScreen_Slot11Body),  // 11
        SLOT(RestoreScreenResult),  // 12
        SLOT(ScreenNo13),  // 13
        SLOT(ScreenNo14),  // 14
        SLOT(CMenuScreen_Slot15Body),  // 15
    },
};

// 0007ea08
const VTable<35> CHardDisk_table = {
    nullptr,
    {
        SLOT(CHardDisk_DeletingDestructor),  // 00
        SLOT(CStorage_ResizeBody),  // 01
        SLOT(CStorage_CopyImagesBody),  // 02
        SLOT(CStorage_WriteTitleMetaBody),  // 03
        SLOT(CStorage_CreateTitleBody),  // 04
        SLOT(CHardDisk_CreateSaveBody),  // 05
        SLOT(CStorage_CreateEmptyBody),  // 06
        SLOT(CStorage_CreateSizedBody),  // 07
        SLOT(CStorage_CopyTreeBody),  // 08
        SLOT(CStorage_ClearStartBody),  // 09
        SLOT(CStorage_DeleteTreeBody),  // 10
        SLOT(CStorage_DeleteDriveBody),  // 11
        SLOT(CStorage_FileSizeBody),  // 12
        SLOT(CStorage_FreeBlocksBody),  // 13
        SLOT(CStorage_TotalBlocksBody),  // 14
        SLOT(CStorage_DriveBody),  // 15
        SLOT(CStorage_SetDriveBody),  // 16
        SLOT(CStorage_ExistsBody),  // 17
        SLOT(CStorage_FillBody),  // 18
        SLOT(CStorage_FragmentStartBody),  // 19
        SLOT(CStorage_FragmentFolderBody),  // 20
        SLOT(CStorage_FragmentFilesBody),  // 21
        SLOT(CStorage_FragmentFileBody),  // 22
        SLOT(CStorage_MapBody),  // 23
        SLOT(CStorage_UnmapBody),  // 24
        SLOT(CStorage_CopyNameBody),  // 25
        SLOT(CStorage_LabelBody),  // 26
        SLOT(CStorage_ReadSavesBody),  // 27
        SLOT(CStorage_UnmountTitleBody),  // 28
        SLOT(CHardDisk_MountTitleIdBody),  // 29
        SLOT(CHardDisk_MountTitleWideBody),  // 30
        SLOT(CStorage_MountTitleBody),  // 31
        SLOT(CStorage_SetCancelledBody),  // 32
        SLOT(CStorage_CancelledBody),  // 33
        SLOT(CStorage_SetCancelCheckBody),  // 34
    },
};

// 0007ead0
const VTable<35> CStorage_table = {
    nullptr,
    {
        SLOT(CStorage_DeletingDestructor),  // 00
        SLOT(CStorage_ResizeBody),  // 01
        SLOT(CStorage_CopyImagesBody),  // 02
        SLOT(CStorage_WriteTitleMetaBody),  // 03
        SLOT(CStorage_CreateTitleBody),  // 04
        SLOT(CStorage_CreateSaveBody),  // 05
        SLOT(CStorage_CreateEmptyBody),  // 06
        SLOT(CStorage_CreateSizedBody),  // 07
        SLOT(CStorage_CopyTreeBody),  // 08
        SLOT(CStorage_ClearStartBody),  // 09
        SLOT(CStorage_DeleteTreeBody),  // 10
        SLOT(CStorage_DeleteDriveBody),  // 11
        SLOT(CStorage_FileSizeBody),  // 12
        SLOT(CStorage_FreeBlocksBody),  // 13
        SLOT(CStorage_TotalBlocksBody),  // 14
        SLOT(CStorage_DriveBody),  // 15
        SLOT(CStorage_SetDriveBody),  // 16
        SLOT(CStorage_ExistsBody),  // 17
        SLOT(CStorage_FillBody),  // 18
        SLOT(CStorage_FragmentStartBody),  // 19
        SLOT(CStorage_FragmentFolderBody),  // 20
        SLOT(CStorage_FragmentFilesBody),  // 21
        SLOT(CStorage_FragmentFileBody),  // 22
        SLOT(CStorage_MapBody),  // 23
        SLOT(CStorage_UnmapBody),  // 24
        SLOT(CStorage_CopyNameBody),  // 25
        SLOT(CStorage_LabelBody),  // 26
        SLOT(CStorage_ReadSavesBody),  // 27
        SLOT(PureCall),  // 28
        SLOT(PureCall),  // 29
        SLOT(PureCall),  // 30
        SLOT(PureCall),  // 31
        SLOT(CStorage_SetCancelledBody),  // 32
        SLOT(CStorage_CancelledBody),  // 33
        SLOT(CStorage_SetCancelCheckBody),  // 34
    },
};

// 0007ed00
const VTable<35> CMemoryUnit_table = {
    nullptr,
    {
        SLOT(CMemoryUnit_DeletingDestructor),  // 00
        SLOT(CStorage_ResizeBody),  // 01
        SLOT(CStorage_CopyImagesBody),  // 02
        SLOT(CStorage_WriteTitleMetaBody),  // 03
        SLOT(CStorage_CreateTitleBody),  // 04
        SLOT(CStorage_CreateSaveBody),  // 05
        SLOT(CStorage_CreateEmptyBody),  // 06
        SLOT(CStorage_CreateSizedBody),  // 07
        SLOT(CStorage_CopyTreeBody),  // 08
        SLOT(CStorage_ClearStartBody),  // 09
        SLOT(CStorage_DeleteTreeBody),  // 10
        SLOT(CStorage_DeleteDriveBody),  // 11
        SLOT(CStorage_FileSizeBody),  // 12
        SLOT(CMemoryUnit_FreeBlocksIfMounted),  // 13
        SLOT(CMemoryUnit_TotalBlocksIfMounted),  // 14
        SLOT(CStorage_DriveBody),  // 15
        SLOT(CStorage_SetDriveBody),  // 16
        SLOT(CStorage_ExistsBody),  // 17
        SLOT(CStorage_FillBody),  // 18
        SLOT(CStorage_FragmentStartBody),  // 19
        SLOT(CStorage_FragmentFolderBody),  // 20
        SLOT(CStorage_FragmentFilesBody),  // 21
        SLOT(CStorage_FragmentFileBody),  // 22
        SLOT(CStorage_MapBody),  // 23
        SLOT(CStorage_UnmapBody),  // 24
        SLOT(CStorage_CopyNameBody),  // 25
        SLOT(CStorage_LabelBody),  // 26
        SLOT(CStorage_ReadSavesBody),  // 27
        SLOT(CMemoryUnit_Remount),  // 28
        SLOT(CMemoryUnit_MountAsTitleId),  // 29
        SLOT(CMemoryUnit_MountAsTitleWide),  // 30
        SLOT(CMemoryUnit_MountAsTitle),  // 31
        SLOT(CStorage_SetCancelledBody),  // 32
        SLOT(CStorage_CancelledBody),  // 33
        SLOT(CStorage_SetCancelCheckBody),  // 34
    },
};

// 0007f3b4
const VTable<17> CTextControl_table = {
    CTextControl_tableType,
    {
        SLOT(CTextControl_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CTextControl_CreateChildrenBody),  // 02
        SLOT(CTextControl_DrawBody),  // 03
        SLOT(CCommonControl_HandleInputBody),  // 04
        SLOT(CCommonControl_MoveBody),  // 05
        SLOT(CCommonControl_SetWidthBody),  // 06
        SLOT(CCommonControl_SetHeightBody),  // 07
        SLOT(CCommonControl_SetBoundsBody),  // 08
        SLOT(CCommonControl_SetOriginBody),  // 09
        SLOT(CCommonControl_SetFlag2Body),  // 10
        SLOT(CCommonControl_SetVisibleBody),  // 11
        SLOT(CCommonControl_SetFlag4Body),  // 12
        SLOT(CTextControl_UpdateScreenRectBody),  // 13
        SLOT(CTextControl_SetTextBody),  // 14
        SLOT(CTextControl_CopyTextBody),  // 15
        SLOT(CTextControl_SetColourBody),  // 16
    },
};

// 0007f40c
const VTable<22> CListControl_table = {
    CListControl_tableType,
    {
        SLOT(CListControl_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CListControl_CreateChildrenBody),  // 02
        SLOT(CListControl_DrawBody),  // 03
        SLOT(CListControl_HandleInputBody),  // 04
        SLOT(CCompositeControl_MoveBody),  // 05
        SLOT(CCompositeControl_SetWidthBody),  // 06
        SLOT(CCompositeControl_SetHeightBody),  // 07
        SLOT(CCompositeControl_SetBoundsBody),  // 08
        SLOT(CListControl_SetOriginBody),  // 09
        SLOT(CCompositeControl_SetFlag2Body),  // 10
        SLOT(CCompositeControl_SetVisibleBody),  // 11
        SLOT(CCompositeControl_SetFlag4Body),  // 12
        SLOT(CListControl_UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl_FirstChildBody),  // 14
        SLOT(CCompositeControl_LastChildBody),  // 15
        SLOT(CCompositeControl_NextChildBody),  // 16
        SLOT(CCompositeControl_FindChildBody),  // 17
        SLOT(CListControl_InsertChildBody),  // 18
        SLOT(CListControl_RemoveChildBody),  // 19
        SLOT(CListControl_OnChildVisibilityBody),  // 20
        SLOT(CListControl_LayoutChildrenBody),  // 21
    },
};

// 0007f46c
const VTable<22> CGridControl_table = {
    CGridControl_tableType,
    {
        SLOT(CGridControl_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CGridControl_CreateChildrenBody),  // 02
        SLOT(CGridControl_DrawBody),  // 03
        SLOT(CGridControl_HandleInputBody),  // 04
        SLOT(CCompositeControl_MoveBody),  // 05
        SLOT(CCompositeControl_SetWidthBody),  // 06
        SLOT(CCompositeControl_SetHeightBody),  // 07
        SLOT(CCompositeControl_SetBoundsBody),  // 08
        SLOT(CGridControl_SetOriginBody),  // 09
        SLOT(CCompositeControl_SetFlag2Body),  // 10
        SLOT(CCompositeControl_SetVisibleBody),  // 11
        SLOT(CCompositeControl_SetFlag4Body),  // 12
        SLOT(CCommonControl_UpdateScreenRectBody),  // 13
        SLOT(CCompositeControl_FirstChildBody),  // 14
        SLOT(CCompositeControl_LastChildBody),  // 15
        SLOT(CCompositeControl_NextChildBody),  // 16
        SLOT(CCompositeControl_FindChildBody),  // 17
        SLOT(CCompositeControl_InsertChildBody),  // 18
        SLOT(CCompositeControl_RemoveChildBody),  // 19
        SLOT(CCompositeControl_OnChildVisibilityBody),  // 20
        SLOT(CGridControl_LayoutChildrenBody),  // 21
    },
};

// 0007f4cc
const VTable<16> CImageControl_table = {
    CImageControl_tableType,
    {
        SLOT(CImageControl_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(PureCall),  // 02
        SLOT(CImageControl_DrawBody),  // 03
        SLOT(CCommonControl_HandleInputBody),  // 04
        SLOT(CCommonControl_MoveBody),  // 05
        SLOT(CCommonControl_SetWidthBody),  // 06
        SLOT(CCommonControl_SetHeightBody),  // 07
        SLOT(CCommonControl_SetBoundsBody),  // 08
        SLOT(CImageControl_SetOriginBody),  // 09
        SLOT(CCommonControl_SetFlag2Body),  // 10
        SLOT(CCommonControl_SetVisibleBody),  // 11
        SLOT(CCommonControl_SetFlag4Body),  // 12
        SLOT(CImageControl_UpdateScreenRectBody),  // 13
        SLOT(PureCall),  // 14
        SLOT(CImageControl_LayoutBody),  // 15
    },
};

// 0007f514
const VTable<16> CBitmapControl_table = {
    CBitmapControl_tableType,
    {
        SLOT(CBitmapControl_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CBitmapControl_CreateChildrenBody),  // 02
        SLOT(CImageControl_DrawBody),  // 03
        SLOT(CCommonControl_HandleInputBody),  // 04
        SLOT(CCommonControl_MoveBody),  // 05
        SLOT(CCommonControl_SetWidthBody),  // 06
        SLOT(CCommonControl_SetHeightBody),  // 07
        SLOT(CCommonControl_SetBoundsBody),  // 08
        SLOT(CImageControl_SetOriginBody),  // 09
        SLOT(CCommonControl_SetFlag2Body),  // 10
        SLOT(CCommonControl_SetVisibleBody),  // 11
        SLOT(CCommonControl_SetFlag4Body),  // 12
        SLOT(CImageControl_UpdateScreenRectBody),  // 13
        SLOT(CBitmapControl_LoadTextureBody),  // 14
        SLOT(CImageControl_LayoutBody),  // 15
    },
};

// 0007f55c
const VTable<16> CTitleImageControl_table = {
    CTitleImageControl_tableType,
    {
        SLOT(CTitleImageControl_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CTitleImageControl_CreateChildrenBody),  // 02
        SLOT(CImageControl_DrawBody),  // 03
        SLOT(CCommonControl_HandleInputBody),  // 04
        SLOT(CCommonControl_MoveBody),  // 05
        SLOT(CCommonControl_SetWidthBody),  // 06
        SLOT(CCommonControl_SetHeightBody),  // 07
        SLOT(CCommonControl_SetBoundsBody),  // 08
        SLOT(CImageControl_SetOriginBody),  // 09
        SLOT(CCommonControl_SetFlag2Body),  // 10
        SLOT(CCommonControl_SetVisibleBody),  // 11
        SLOT(CCommonControl_SetFlag4Body),  // 12
        SLOT(CImageControl_UpdateScreenRectBody),  // 13
        SLOT(CTitleImageControl_LoadTextureBody),  // 14
        SLOT(CImageControl_LayoutBody),  // 15
    },
};

// 0007f5a4
const VTable<16> CTextureImageControl_table = {
    CTextureImageControl_tableType,
    {
        SLOT(CTextureImageControl_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CTextureImageControl_CreateChildrenBody),  // 02
        SLOT(CImageControl_DrawBody),  // 03
        SLOT(CCommonControl_HandleInputBody),  // 04
        SLOT(CCommonControl_MoveBody),  // 05
        SLOT(CCommonControl_SetWidthBody),  // 06
        SLOT(CCommonControl_SetHeightBody),  // 07
        SLOT(CCommonControl_SetBoundsBody),  // 08
        SLOT(CImageControl_SetOriginBody),  // 09
        SLOT(CCommonControl_SetFlag2Body),  // 10
        SLOT(CCommonControl_SetVisibleBody),  // 11
        SLOT(CCommonControl_SetFlag4Body),  // 12
        SLOT(CImageControl_UpdateScreenRectBody),  // 13
        SLOT(CTextureImageControl_LoadTextureBody),  // 14
        SLOT(CImageControl_LayoutBody),  // 15
    },
};

// 0007f5ec
const VTable<14> CFrameControl_table = {
    CFrameControl_tableType,
    {
        SLOT(CFrameControl_DeletingDestructor),  // 00
        SLOT(CCommonControl_InitBody),  // 01
        SLOT(CFrameControl_CreateChildrenBody),  // 02
        SLOT(CFrameControl_DrawBody),  // 03
        SLOT(CCommonControl_HandleInputBody),  // 04
        SLOT(CCommonControl_MoveBody),  // 05
        SLOT(CCommonControl_SetWidthBody),  // 06
        SLOT(CCommonControl_SetHeightBody),  // 07
        SLOT(CCommonControl_SetBoundsBody),  // 08
        SLOT(CFrameControl_SetOriginBody),  // 09
        SLOT(CCommonControl_SetFlag2Body),  // 10
        SLOT(CCommonControl_SetVisibleBody),  // 11
        SLOT(CCommonControl_SetFlag4Body),  // 12
        SLOT(CFrameControl_UpdateScreenRectBody),  // 13
    },
};
