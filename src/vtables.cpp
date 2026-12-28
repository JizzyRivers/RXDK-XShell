// XShell's virtual tables, in the console's order. Objects still have their
// table stored by hand, so the order of the slots is what calls rely on.
//
// XS_SLOT names a function src/ defines, by the console address it replaces.
// XS_ORIGINAL names a function or data item that is still the console's.
#include "vtables.h"

#include "xshell_original.h"

#define XS_SLOT(address) __asm__("_xs_new_" #address)

// Run-time type information, still in the console's data.
extern "C" const char CCommonControl_typeInfo[] XS_ORIGINAL(00082d40);
extern "C" const char CCompositeControl_typeInfo[] XS_ORIGINAL(00082d94);
extern "C" const char CStdMenuScreen_typeInfo[] XS_ORIGINAL(00082e38);
extern "C" const char CPopupHandler_typeInfo[] XS_ORIGINAL(00082e88);
extern "C" const char CCertToolsMenuScreen_typeInfo[] XS_ORIGINAL(00082ee0);
extern "C" const char CModalMessageHandler_typeInfo[] XS_ORIGINAL(00082ef8);
extern "C" const char CModalMessageControl_typeInfo[] XS_ORIGINAL(00082f70);
extern "C" const char CChooseUtilityPartitionHandler_typeInfo[] XS_ORIGINAL(00082f88);
extern "C" const char CChooseUtilityPartition_typeInfo[] XS_ORIGINAL(00082fec);
extern "C" const char CChooseSavedGameTitleDirHandler_typeInfo[] XS_ORIGINAL(00083004);
extern "C" const char CChooseSavedGameTitleDir_typeInfo[] XS_ORIGINAL(00083068);
extern "C" const char CDateTimeHandler_typeInfo[] XS_ORIGINAL(000833a0);
extern "C" const char CDateTimeControl_typeInfo[] XS_ORIGINAL(000833fc);
extern "C" const char CEnumListener_typeInfo[] XS_ORIGINAL(00083464);
extern "C" const char CEnumEditHandler_typeInfo[] XS_ORIGINAL(0008347c);
extern "C" const char CEnumEditControl_typeInfo[] XS_ORIGINAL(000834fc);
extern "C" const char CLaunchMenu_typeInfo[] XS_ORIGINAL(000835a8);
extern "C" const char CLiveToolsClearConfig_typeInfo[] XS_ORIGINAL(000835fc);
extern "C" const char CLiveToolsCreateAccount_typeInfo[] XS_ORIGINAL(00083650);
extern "C" const char CLiveToolsManageAccounts_typeInfo[] XS_ORIGINAL(000836a8);
extern "C" const char CLiveToolsDeleteAllAccounts_typeInfo[] XS_ORIGINAL(000836fc);
extern "C" const char CSetUserAccountHandler_typeInfo[] XS_ORIGINAL(00083714);
extern "C" const char CSetUserAccountCtrl_typeInfo[] XS_ORIGINAL(00083778);
extern "C" const char CChooseManageAccountHandler_typeInfo[] XS_ORIGINAL(00083790);
extern "C" const char CChooseManageAccountCtrl_typeInfo[] XS_ORIGINAL(000837f4);
extern "C" const char CMenuSystem_typeInfo[] XS_ORIGINAL(000838ec);
extern "C" const char CProgressHandler_typeInfo[] XS_ORIGINAL(00083904);
extern "C" const char CProgressControl_typeInfo[] XS_ORIGINAL(00083960);
extern "C" const char CMemoryUnitScreen_typeInfo[] XS_ORIGINAL(000839b4);
extern "C" const char CUnitChooserHandler_typeInfo[] XS_ORIGINAL(000839cc);
extern "C" const char CUnitChooser_typeInfo[] XS_ORIGINAL(00083a30);
extern "C" const char CUnitActionsHandler_typeInfo[] XS_ORIGINAL(00083a48);
extern "C" const char CUnitActions_typeInfo[] XS_ORIGINAL(00083aac);
extern "C" const char CPasscodeHandler_typeInfo[] XS_ORIGINAL(00084230);
extern "C" const char CPasscodeCtrl_typeInfo[] XS_ORIGINAL(0008428c);
extern "C" const char CProgramItemEntry_typeInfo[] XS_ORIGINAL(000842f4);
extern "C" const char CProgramItem_typeInfo[] XS_ORIGINAL(0008436c);
extern "C" const char CSubMenuItem_item_typeInfo[] XS_ORIGINAL(00084384);
extern "C" const char CSubMenuItem_typeInfo[] XS_ORIGINAL(000843e0);
extern "C" const char CQosTest_typeInfo[] XS_ORIGINAL(000849cc);
extern "C" const char CQosTestControl_typeInfo[] XS_ORIGINAL(00084a60);
extern "C" const char CValueMenuScreen_typeInfo[] XS_ORIGINAL(00084ab4);
extern "C" const char CKeyboardHandler_typeInfo[] XS_ORIGINAL(00084bf4);
extern "C" const char CVirtualKeyboard_typeInfo[] XS_ORIGINAL(00084c50);
extern "C" const char CWipeScreen_typeInfo[] XS_ORIGINAL(00084ca4);
extern "C" const char CRestoreScreen_typeInfo[] XS_ORIGINAL(00084cf8);
extern "C" const char CTextControl_typeInfo[] XS_ORIGINAL(00084d44);
extern "C" const char CListControl_typeInfo[] XS_ORIGINAL(00084d90);
extern "C" const char CGridControl_typeInfo[] XS_ORIGINAL(00084ddc);
extern "C" const char CImageControl_typeInfo[] XS_ORIGINAL(00084e24);
extern "C" const char CBitmapControl_typeInfo[] XS_ORIGINAL(00084e70);
extern "C" const char CTitleImageControl_typeInfo[] XS_ORIGINAL(00084ebc);
extern "C" const char CTextureImageControl_typeInfo[] XS_ORIGINAL(00084f08);
extern "C" const char CFrameControl_typeInfo[] XS_ORIGINAL(00084f50);

// The addresses are only taken, never called through these declarations.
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
extern "C" void CDefaultPopupHandler_DeletingDestructor() XS_SLOT(00012bae);
extern "C" void CDefaultPopupHandler_RefreshBody() XS_SLOT(00012b8e);
extern "C" void CDefaultPopupHandler_Slot3Body() XS_SLOT(00012b84);
extern "C" void CDefaultPopupHandler_Slot4Body() XS_SLOT(00012b87);
extern "C" void CDefaultPopupHandler_Slot5Body() XS_SLOT(00012b8a);
extern "C" void CDefaultPopupHandler_Slot7Body() XS_SLOT(00012ba8);
extern "C" void CDefaultPopupHandler_Slot8Body() XS_SLOT(00012bab);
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
extern "C" void CFrameControl_CreateChildrenBody() XS_SLOT(000a3a70);
extern "C" void CFrameControl_DeletingDestructor() XS_SLOT(000a8960);
extern "C" void CFrameControl_DrawBody() XS_SLOT(000a3f20);
extern "C" void CFrameControl_SetOriginBody() XS_SLOT(000a3b00);
extern "C" void CFrameControl_UpdateScreenRectBody() XS_SLOT(000a3f00);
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
extern "C" void CKeyboardHandler_DeletingDestructor() XS_SLOT(000862b0);
extern "C" void CKeyboardHandler_GetButtonHintBody() XS_SLOT(00026308);
extern "C" void CKeyboardHandler_HandleButtonBody() XS_SLOT(0002680d);
extern "C" void CKeyboardHandler_RefreshBody() XS_SLOT(0002638b);
extern "C" void CLaunchMenu_DeletingDestructor() XS_SLOT(00016b46);
extern "C" void CLaunchMenu_GetButtonHintBody() XS_SLOT(00016656);
extern "C" void CLaunchMenu_HandleButtonBody() XS_SLOT(00016fe7);
extern "C" void CLaunchMenu_HandleInputBody() XS_SLOT(000165e0);
extern "C" void CLaunchMenu_InitBody() XS_SLOT(00016f14);
extern "C" void CLaunchMenu_OnEnterBody() XS_SLOT(00016aa5);
extern "C" void CLaunchMenu_Slot15Body() XS_SLOT(000168ac);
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
extern "C" void CSetUserAccountCtrl_DeletingDestructor() XS_SLOT(00019b76);
extern "C" void CSetUserAccountCtrl_SelectionChangedBody() XS_SLOT(00018064);
extern "C" void CSetUserAccountHandler_RefreshBody() XS_SLOT(00018cc1);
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
extern "C" void CTitleImageControl_CreateChildrenBody() XS_SLOT(000a66b0);
extern "C" void CTitleImageControl_DeletingDestructor() XS_SLOT(000a6680);
extern "C" void CTitleImageControl_LoadTextureBody() XS_SLOT(000a6840);
extern "C" void CUnitActionsHandler_RefreshBody() XS_SLOT(0001d0c3);
extern "C" void CUnitActions_DeletingDestructor() XS_SLOT(0001d69a);
extern "C" void CUnitActions_SelectionChangedBody() XS_SLOT(0001cc7f);
extern "C" void CUnitChooserHandler_GetButtonHintBody() XS_SLOT(0001cab8);
extern "C" void CUnitChooserHandler_HandleButtonBody() XS_SLOT(0001cd9a);
extern "C" void CUnitChooserHandler_RefreshBody() XS_SLOT(0001ceaa);
extern "C" void CUnitChooser_DeletingDestructor() XS_SLOT(0001d64e);
extern "C" void CUnitChooser_HandleInputBody() XS_SLOT(0001d77d);
extern "C" void CUnitChooser_SelectionChangedBody() XS_SLOT(0001cc5c);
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
extern "C" char PureCall[] XS_ORIGINAL(00092459);
extern "C" void RestoreScreenEnter() XS_SLOT(00026b9b);
extern "C" void RestoreScreenResult() XS_SLOT(0002728e);
extern "C" void ScreenClearHelp() XS_SLOT(00012afe);
extern "C" void ScreenNo13() XS_SLOT(00012b1e);
extern "C" void ScreenNo14() XS_SLOT(00012b21);
extern "C" void WipeScreenButton() XS_SLOT(00026b17);
extern "C" void WipeScreenDraw() XS_SLOT(00026b21);
extern "C" void WipeScreenEnter() XS_SLOT(00026c86);
extern "C" void WipeScreenHint() XS_SLOT(00026b1c);
extern "C" void WipeScreenInput() XS_SLOT(00026b24);
extern "C" void WipeScreenResult() XS_SLOT(00027247);

#define SLOT(function) reinterpret_cast<void*>(&function)

// 0007b3f0
const VTable<14> CCommonControl_table = {
    CCommonControl_typeInfo,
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
    CCompositeControl_typeInfo,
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
    CStdMenuScreen_typeInfo,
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
    CPopupHandler_typeInfo,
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
    CCertToolsMenuScreen_typeInfo,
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
    CModalMessageHandler_typeInfo,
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
    CModalMessageControl_typeInfo,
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
    CChooseUtilityPartitionHandler_typeInfo,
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
    CChooseUtilityPartition_typeInfo,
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
    CChooseSavedGameTitleDirHandler_typeInfo,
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
    CChooseSavedGameTitleDir_typeInfo,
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

// 0007b978
const VTable<9> CDateTimeHandler_table = {
    CDateTimeHandler_typeInfo,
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
    CDateTimeControl_typeInfo,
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
    CEnumListener_typeInfo,
    {
        SLOT(CEnumListener_ChangedBody),  // 00
        SLOT(CEnumListener_OtherChangedBody),  // 01
        SLOT(CEnumListener_IgnoredBody),  // 02
    },
};

// 0007ba44
const VTable<9> CEnumEditHandler_table = {
    CEnumEditHandler_typeInfo,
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
    CEnumEditControl_typeInfo,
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

// 0007bb24
const VTable<19> CLaunchMenu_table = {
    CLaunchMenu_typeInfo,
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
    CLiveToolsClearConfig_typeInfo,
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
    CLiveToolsCreateAccount_typeInfo,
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
    CLiveToolsManageAccounts_typeInfo,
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
    CLiveToolsDeleteAllAccounts_typeInfo,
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
    CSetUserAccountHandler_typeInfo,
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
    CSetUserAccountCtrl_typeInfo,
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
    CChooseManageAccountHandler_typeInfo,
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
    CChooseManageAccountCtrl_typeInfo,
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

// 0007be9c
const VTable<7> CMenuSystem_table = {
    CMenuSystem_typeInfo,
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
    CProgressHandler_typeInfo,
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
    CProgressControl_typeInfo,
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
    CMemoryUnitScreen_typeInfo,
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
    CUnitChooserHandler_typeInfo,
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
    CUnitChooser_typeInfo,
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
    CUnitActionsHandler_typeInfo,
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
    CUnitActions_typeInfo,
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

// 0007c514
const VTable<9> CPasscodeHandler_table = {
    CPasscodeHandler_typeInfo,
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
    CPasscodeCtrl_typeInfo,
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
    CProgramItemEntry_typeInfo,
    {
        SLOT(CProgramItemEntry_SetScreenBody),  // 00
        SLOT(CProgramItemEntry_HandleButtonBody),  // 01
        SLOT(CProgramItemEntry_GetButtonHintBody),  // 02
        SLOT(CProgramItemEntry_HighlightedBody),  // 03
    },
};

// 0007c5e4
const VTable<22> CProgramItem_table = {
    CProgramItem_typeInfo,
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
    CSubMenuItem_item_typeInfo,
    {
        SLOT(CSubMenuItemEntry_SetScreenBody),  // 00
        SLOT(CSubMenuItemEntry_HandleButtonBody),  // 01
        SLOT(CSubMenuItemEntry_GetButtonHintBody),  // 02
        SLOT(CSubMenuItemEntry_HighlightedBody),  // 03
    },
};

// 0007c66c
const VTable<22> CSubMenuItem_table = {
    CSubMenuItem_typeInfo,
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

// 0007cb10
const VTable<4> CQosTest_table = {
    CQosTest_typeInfo,
    {
        SLOT(CQosTest_UnusedBody),  // 00
        SLOT(CQosTest_HandleButtonBody),  // 01
        SLOT(CQosTest_GetButtonHintBody),  // 02
        SLOT(CQosTest_RefreshBody),  // 03
    },
};

// 0007cb2c
const VTable<22> CQosTestControl_table = {
    CQosTestControl_typeInfo,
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
    CValueMenuScreen_typeInfo,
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

// 0007cd54
const VTable<9> CKeyboardHandler_table = {
    CKeyboardHandler_typeInfo,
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
    CVirtualKeyboard_typeInfo,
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
    CWipeScreen_typeInfo,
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
    CRestoreScreen_typeInfo,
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
    CTextControl_typeInfo,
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
    CListControl_typeInfo,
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
    CGridControl_typeInfo,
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
    CImageControl_typeInfo,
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
    CBitmapControl_typeInfo,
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
    CTitleImageControl_typeInfo,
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
    CTextureImageControl_typeInfo,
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
    CFrameControl_typeInfo,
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
