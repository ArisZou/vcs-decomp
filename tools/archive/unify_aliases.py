#!/usr/bin/env python3
import argparse
import difflib
import re
from collections import Counter, defaultdict
from pathlib import Path

EXTS = {".c", ".cpp", ".cc", ".cxx", ".h", ".hpp"}

# Maps canonical C++ name -> (raw linker symbol, [known duplicate aliases])
# Only confirmed, unambiguous symbols are enabled by default.
CANONICAL_MAP: dict[str, tuple[str, list[str]]] = {
    # --- Globals ---
    "m_snTimeInMilliseconds": ("D_004CD104", []),
    "ms_fTimeStep": ("D_004CD110", ["gTimeStep"]),
    # NOTE: "gModelInfo" is intentionally omitted (collides with D_00481960).
    "ms_modelInfoPtrs": ("D_00486518", ["gModelInfoPtrs"]),
    "PlayerInFocus": ("D_004CD128", []),
    "ms_numModelInfos": ("D_004CD10C", ["gModelInfoCount", "gNumModelInfos"]),
    "gPlayers": ("D_004E4910", ["g_Players", "D_004E4910_Players", "D_004E4910_PlayerInfo"]),
    "TheCamera": ("D_006F44D0", []),
    "DMAudio": ("D_00520D60", ["gAudioManager"]),
    "AudioManager": ("D_00514A90", []),
    "ScriptParams": ("D_0050DEF8", []),
    "m_FrameCounter": ("D_004CD124", []),
    "gGameState": ("D_0048F820", []),
    "gTextObject": ("D_0048A2A0", []),
    "ms_pVehiclePool": ("D_00487A98", []),
    "ms_pPedPool": ("D_00487A94", []),
    "ms_pObjectPool": ("D_00487AA4", []),
    "TheHud": ("D_0048F374", ["gHud"]),
    "gAnimManager": ("D_0048F048", ["gPedAnimGroup"]),
    "TheZones": ("D_00488C60", ["gTheZones"]),
    "gTimeCycle": ("D_00486838", []),
    "gThePaths": ("D_00487490", ["g_pThePaths"]),
    "gRadar": ("D_0048F548", ["gWeapon2State1AF0"]),
    # --- Functions ---
    "FindPlayerPed": ("FUN_0024a430", []),
    "GetRandomNumber": ("FUN_00408058", ["ParkMillerRand"]),
    "AllocMemory": ("FUN_002bd148", ["OperatorNew"]),
    "FreeMemory": ("FUN_002bd1a8", ["OperatorDelete"]),
    "GetPad": ("FUN_002852a8", []),
    "FloatToInt": ("FUN_0030c984", ["TruncateFloatToInt"]),
    "FindPlayerVehicle": ("FUN_0024a2d0", []),
    "RandFloat01": ("FUN_004080b8", []),
    "CWorld_Remove": ("FUN_0018fa50", []),
    "CWorld_Add": ("FUN_0018f8f8", ["AddEntityToWorld", "World_Add"]),
    "SetFrictionMoveSpeed": ("FUN_003562c0", []),
    "ZeroMemory": ("FUN_0045cfb8", []),
    "CEntity_RegisterReference": (
        "FUN_0036d480",
        ["CEntityRegisterReference", "RegisterEntityReference", "RegisterReference"],
    ),
    "SetRGBA": ("FUN_003287d8", ["RGBA_Set"]),
    "IsPedInVehicle": ("FUN_00219d50", ["IsInVehicle"]),
    "CRunningScript_CollectParameters": ("FUN_00254b90", ["Weapon2CollectParams"]),
    "CRunningScript_StoreParameters": ("FUN_00254f70", []),
    "Text_Get": ("FUN_003fb1a8", []),
    "CText_Construct": ("FUN_003fb340", ["Text_Alloc"]),
    "DestroyRwMatrix": ("FUN_002c04c8", []),
    "RwRenderStateSet": ("FUN_00175198", []),
    "FormatString": ("FUN_0045f378", []),
    "DMAudio_PlayOneShot": ("FUN_002fa458", ["FUN_002fa458_Play", "PlayOneShot"]),
    # --- Batch 2 ---
    "TempBufferRenderVertices": ("D_00709650", []),
    "ms_nGameClockHours": ("D_004CD148", []),
    "ms_nGameClockMinutes": ("D_004CD149", []),
    "GameSin": ("FUN_0044a2d0", ["CamSin"]),
    "GameCos": ("FUN_0044a0e0", ["CamCos"]),
    "CVectorAtan2": ("FUN_0044a648", ["CamATan2"]),
    "CAnimManager_Alloc": ("FUN_0046fe00", ["EnsurePedAnimGroup"]),
    "CMenuManager_GetInstance": ("FUN_00471400", []),
    "CHud_Alloc": ("FUN_00470cf8", []),
    "CRect_Init": ("FUN_002bf1d8", []),
    "GetWeaponInfoForType": ("FUN_00407120", ["GetWeaponInfoByType"]),
    "IsPedPlayer": ("FUN_0020c310", ["IsPlayer"]),
    "CVehicle_GetPassenger": ("FUN_003f3968", ["GetPassenger"]),
    "SetPedObjective": ("FUN_003bb670", ["SetObjective", "SetPedObjectiveWithTarget"]),
    "FindPlayerCoors": ("FUN_0024a150", []),
    "NormaliseAngle": ("FUN_00369178", ["LimitRadianAngle"]),
    "GetMainHeap": ("FUN_002bb658", []),
    "CWorld_GetIsLineOfSightClear": ("FUN_0018fc88", ["GetIsLineOfSightClear"]),
    "CWorld_FindGroundZFor3DCoord": ("FUN_001967f8", ["FindGroundZFor3DCoord"]),
    # --- Batch 3 ---
    "TempBufferRenderIndexList": ("D_0070C650", []),
    "CWorld_pIgnoreEntity": ("D_004CD184", []),
    "m_CodePause": ("D_004CD11C", []),
    "m_UserPause": ("D_004CD2AC", []),
    "gpShadowExplosionTex": ("D_0048917C", []),
    "CGameState_Alloc": ("FUN_00472cf8", ["InitialiseCutsceneMgr"]),
    "CRadar_Alloc": ("FUN_00471a48", ["CRadar_Init", "Weapon2EnsureState1AF0"]),
    "CStreaming_RequestModel": ("FUN_003cb900", ["CStreaming_RequestModelWithFlags", "RequestModel"]),
    "RGBA_Make": ("FUN_00470e40", []),
    "Rect_Set": ("FUN_0017a818", []),
    "StlPoolFree": ("FUN_0046fcf0", []),
    "StlPoolAlloc": ("FUN_0046fc98", []),
    "PowF": ("FUN_0044aa28", ["Pow"]),
    "CWorld_ProcessLineOfSight": ("FUN_001908c0", ["ProcessLineOfSight"]),
    "CWorld_TestSphereAgainstWorld": ("FUN_00197908", ["TestSphereAgainstWorld"]),
    "Font_SetStyle": ("FUN_003f4000", []),
    "Font_SetColor": ("FUN_003f4020", []),
    "HeapFree": ("FUN_002bc9f8", []),
    "IsPedInControl": ("FUN_001fd9e0", []),
    "SetMoveState": ("FUN_001ef918", []),
    "SetPedState": ("FUN_00219340", ["SetPedTaskState"]),
    "GetVehicleAppearance": ("FUN_003e6938", []),
    # --- Batch 4 ---
    "Rain": ("D_004CD144", []),
    "CParticle_AddParticle": ("FUN_001e9040", []),
    "CWorld_FindGroundZForCoord": ("FUN_00196778", []),
    "Font_PrintString": ("FUN_003f3d10", []),
    "CPhysical_ApplyMoveForce": ("FUN_00347d20", ["ApplyMoveForce"]),
    "Font_SetJustify": ("FUN_003f41e0", []),
    "CVehicle_NewFromPool": ("FUN_003e68e0", ["AllocateVehicleSlot"]),
    "CleanUpOldReference": ("FUN_0036d4f8", []),
    "HeapAlloc": ("FUN_002bc730", []),
    "CWaterLevel_GetWaterLevel": ("FUN_0026ee50", ["GetWaterLevel"]),
    "CWorld_ProcessVerticalLine": ("FUN_001921a0", ["ProcessVerticalLine", "World_ProcessVerticalLineSimple"]),
    "QuitEnteringCar": ("FUN_003021c0", ["ClearPedEnterCarState"]),
    # --- Batch 5 ---
    "gUString": ("D_004FF3C8", []),
    "gString": ("D_004FF1C8", []),
    "m_snTimeInMillisecondsPauseMode": ("D_00488280", []),
    "CCarCtrl_NumAmbulancesOnDuty": ("D_0048A980", []),
    "CCarCtrl_NumFiretrucksOnDuty": ("D_0048A984", []),
    "CVehiclePool_GetAt": ("FUN_004717d0", []),
    "CObjectPool_GetAt": ("FUN_00471818", []),
    "CPedPool_GetAt": ("FUN_00471788", ["Weapon2GetPedFromPool"]),
    # --- Batch 6 ---
    "WetRoads": ("D_004CD13C", []),
    "ms_fTimeScale": ("D_004CD168", []),
    "m_snPreviousTimeInMilliseconds": ("D_004CD16C", []),
    "mod_Buoyancy": ("D_006F3F20", []),
    "FindPlayerPed": ("FUN_0024a430", []),
    "FindPlayerVehicle": ("FUN_0024a2d0", []),
    "ClearNextPathNode": ("FUN_00218750", []),
    "CWorld_ClearScanCodes": ("FUN_001943b8", ["ClearScanCodes"]),
    "CAnimBlendAssociation_SetCurrentTime": ("FUN_0018eb70", []),
    "CPed_SetWanderPath": ("FUN_00206568", ["CPedSetWanderPath", "SetWanderPath"]),
    "Asin": ("FUN_0044a548", []),
    "Acos": ("FUN_0044a448", []),
    "CTheScripts_IsPlayerOnAMission": ("FUN_00255da8", ["IsPlayerOnAMission"]),
    "CPed_ResetPedState": ("FUN_00201ef0", ["SetIdle", "SetPedIdle"]),
    # --- Batch 7 ---
    "RwTextureRead": ("FUN_00346c80", []),
    "TempBufferIndicesStored": ("D_0070CE50", []),
    "TempBufferVerticesStored": ("D_0070CE54", []),
    "bHasPlayerCheated": ("D_00487A54", []),
    "ms_fTimeStepNonClipped": ("D_004CD300", []),
    "FindPlayerSpeed": ("FUN_0024a238", []),
    "GetAnimHierarchyFromSkinClump": ("FUN_0019b478", []),
    "FindNodeClosestToCoors": ("FUN_00268880", []),
    "SetInVehicle": ("FUN_00219cb8", []),
    "CWorld_FindObjectsInRange": ("FUN_00194858", ["FindObjectsInRange"]),
    "CPed_Say": ("FUN_00174a90", ["CPedSay", "Say"]),
    "CPhysical_AddToMovingList": ("FUN_00347c28", ["AddToMovingList"]),
    "CPhysical_SetFrictionMoveSpeed": ("FUN_00356288", []),
    "CWorld_GetSector": ("FUN_00472698", ["GetSector"]),
    "MenuPrefs_GetWidescreen": ("FUN_002af658", []),
    "CAnimBlendAssociation_SetFinishCallback": ("FUN_0018ece8", []),
    "PlayFrontEndSound": ("FUN_002fa808", []),
    "MemMoveBytes": ("FUN_0045cebc", []),
    "CPed_GiveWeapon": ("FUN_001ffe90", ["GiveWeapon"]),
    "CPhysical_ApplyTurnForce": ("FUN_00347e78", ["ApplyTurnForce"]),
    "Font_DrawRect": ("FUN_003f4050", []),
    "UpdateRwFrame": ("FUN_003c3208", []),
    # --- Batch 8 ---
    "ms_nCurrentScanCode": ("D_00486468", []),
    "gpMenuPrefs": ("D_0048F3D0", []),
    "MenuPrefs_Initialise": ("FUN_00470fa8", []),
    "CGame_currArea": ("D_00489F7C", []),
    "CGame_currLevel": ("D_004CD118", []),
    "CTheScripts_ScriptSpace": ("D_0048741C", []),
    "CClock_ms_nLastClockTick": ("D_004CD348", []),
    "CClock_ms_nMillisecondsPerGameMinute": ("D_004CD344", []),
    "gbFastTime": ("D_0048A618", []),
    "CPlaceable_SetPosn": ("FUN_00472688", []),
    "CStreaming_HasModelLoaded": ("FUN_003cba78", []),
    "CStreaming_LoadAllRequestedModels": ("FUN_003cba50", []),
    # --- Batch 9 ---
    "StrLen": ("FUN_0045d680", []),
    "StrCpy": ("FUN_0045d568", []),
    "StrCmp": ("FUN_0045d41c", []),
    "MemCpy": ("FUN_0045ce10", []),
    "CTxdStore_FindTxdSlot": ("FUN_003a5830", []),
    "CTxdStore_PushCurrentTxd": ("FUN_003a5b40", []),
    "CTxdStore_SetCurrentTxd": ("FUN_003a5ad8", []),
    "CTxdStore_PopCurrentTxd": ("FUN_003a5b68", []),
    "Font_Reset": ("FUN_003f3c30", []),
    "Font_SetScale": ("FUN_003f40b0", []),
    "CSprite_CalcScreenCoors": ("FUN_0039fc48", []),
    "CSprite2d_DrawRect": ("FUN_003e0b10", []),
    "CSprite2d_ctor": ("FUN_003dfb58", []),
    "TheCamera_m_WideScreenOn": ("D_006F4D14", []),
    # --- Batch 10 ---
    "CCarCtrl_NumRandomCars": ("D_0048A96C", []),
    "CCarCtrl_NumMissionCars": ("D_0048A974", []),
    "CCarCtrl_NumParkedCars": ("D_0048A978", []),
    "CTheScripts_UsedObjectArray": ("D_0072A990", []),
    "CParticle_m_CosTable": ("D_0072E658", []),
    "SampleManager": ("D_004CDA08", []),
    "MusicManager": ("D_004E41E0", []),
    "pWorldLevel": ("D_0048F4F8", []),
    "CParticle_AddParticleColor": ("FUN_001e9078", []),
    "CMenuManager_GetIsMenuActive": ("FUN_003b5130", []),
    "InitFXString": ("FUN_00471070", []),
    "CWeapon_IsTypeMelee": ("FUN_002cea70", []),
    "CGeneral_GetAngleBetweenPoints": ("FUN_003690b0", []),
    "CPad_GetSteeringLeftRight": ("FUN_002852c0", []),
    "CAutomobile_Construct": ("FUN_001337f0", []),
    # --- Batch 11 ---
    "CDraw_ms_fFOV": ("D_00487484", []),
    "CDraw_ms_fAspectRatio": ("D_00487488", []),
    "CCarCtrl_CarDensityMultiplier": ("D_0048A968", []),
    "gFireManager": ("D_0051D7D0", []),
    "CTheScripts_MissionCleanUp": ("D_0050C970", []),
    "TheCamera_ActiveCam": ("D_006F4520", []),
    "TheCamera_Cams": ("D_006F4540", []),
    "CTxdStore_ms_pTxdPool": ("D_00489ECC", []),
    "CPickups_aPickUps": ("D_004EA740", []),
    "CPedType_ms_apPedType": ("D_0048A038", []),
    "OperatorNewArray": ("FUN_002bd178", []),
    "OperatorDeleteArray": ("FUN_002bd1d8", []),
    "CPed_InflictDamage": ("FUN_001d7940", ["CPed_InflictDamageFromDriveBy"]),
    "CCoronas_RegisterCorona": ("FUN_0027dd10", []),
    "CPed_GetAnimAssociation": ("FUN_002159a8", []),
    "RpAnimBlendClumpGetAssociation": ("FUN_001787e8", ["GetAnimBlendAssociation"]),
    "CCarCtrl_JoinCarWithRoadSystem": ("FUN_0043b580", ["InitialiseAutoPilotPath"]),
    # --- Batch 12 ---
    "Wind": ("D_004CD2A4", []),
    "Foggyness": ("D_004CD14C", []),
    "CloudCoverage": ("D_004CD2C8", []),
    "NewWeatherType": ("D_004CD2A0", []),
    "OldWeatherType": ("D_004CD29E", []),
    "CParticle_m_SinTable": ("D_0072D658", []),
    "TheCamera_LODDistMultiplier": ("D_006F4CAC", []),
    "TheCamera_m_matrix_up_x": ("D_006F44E0", []),
    "TheCamera_m_matrix_up_y": ("D_006F44E4", []),
    "TheCamera_m_matrix_up_z": ("D_006F44E8", []),
    "bIsRecording": ("D_004CD138", []),
    "gDummyPool": ("D_00487AAC", []),
    "CTheScripts_pActiveScripts": ("D_004CD3C4", []),
    "CTheScripts_pIdleScripts": ("D_004CD3C8", []),
    "FloorF": ("FUN_0044a1e8", []),
    "GsBuffer_GetFreeSpace": ("FUN_00478628", []),
    "StrCaseCmp": ("FUN_00461b00", []),
    "RwIm3DTransform": ("FUN_002fbfa8", []),
    "RwIm3DRenderIndexedPrimitive": ("FUN_002fc2e8", []),
    "RwIm3DEnd": ("FUN_002fc1f0", []),
    # --- Batch 13 ---
    "TheCamera_m_matrix_pos_y": ("D_006F4504", []),
    "TheCamera_m_matrix_pos_z": ("D_006F4508", []),
    "CPopulation_m_AllRandomPedsThisType": ("D_00487FFC", []),
    "bGripCheat": ("D_0048A15C", []),
    "CTimer_Update": ("FUN_002f4960", []),
    "CTimer_Stop": ("FUN_002f4d30", []),
    "CVehicle_SetHandbrake": ("FUN_003f3718", []),
    "CVehicle_SetDriver": ("FUN_003f3918", []),
    "CVehicle_DeleteFromPool": ("FUN_003e6910", ["FreeVehicleMemory"]),
    "CEntity_GetIsOnScreen": ("FUN_003c4318", ["FUN_003c4318_ret"]),
    "CExplosion_AddExplosion": ("FUN_002e1140", []),
    "CEventList_RegisterEvent": ("FUN_002792c0", []),
    "CPointLights_AddLight": ("FUN_0040e1d0", ["AddPointLight"]),
    "CPed_SetCurrentWeapon": ("FUN_00200238", []),
    "CPed_SetLookFlag": ("FUN_001f0d68", []),
    # --- Batch 14 ---
    "TheCamera_m_matrix_pos_x": ("D_006F4500", []),
    "ms_nGameClockSeconds": ("D_004CD2C4", []),
    "CGame_nastyGame": ("D_00489F80", []),
    "gpEmpireMgr": ("D_0048F050", []),
    "gpEmpireHudList": ("D_0048F370", []),
    "gStreamingHeap": ("D_0051F420", []),
    "GsRegQueueCount": ("D_00488308", []),
    "CCamera_IsSphereVisible": ("FUN_003816f8", []),
    "CPed_ClearLookFlag": ("FUN_001f0e48", []),
    "CPed_RestorePreviousState": ("FUN_00392f10", []),
    "CDarkel_FrenzyOnGoing": ("FUN_002a9e08", []),
    "CPed_SetWaitState": ("FUN_0020ed50", []),
    "CTheZones_GetLevelFromPosition": ("FUN_00367880", []),
    "AsciiToUnicode": ("FUN_001a7660", []),
    "CPool_GetIndex": ("FUN_00478928", []),
    "Tan": ("FUN_0044a3c0", []),
    # --- Batch 15 ---
    "CCarCtrl_NumLawEnforcerCars": ("D_0048A970", []),
    "CVehicle_ChangeLawEnforcerState": ("FUN_003ea0e0", []),
    "Font_GetHeight": ("FUN_003f4138", []),
    "CCamera_GetLookDirection": ("FUN_003774a8", []),
    "CCullZones_CamNoRain": ("FUN_0040d478", []),
    "CCullZones_PlayerNoRain": ("FUN_0040d490", []),
    "CStats_CheatedCount": ("D_004CD43C", []),
    "CHud_SetHelpMessage": ("FUN_0031c180", []),
    "WeaponInfoHasFlag": ("FUN_00476098", []),
    "CSurfaceTable_GetAdhesionGroup": ("FUN_0036c558", []),
    "GetThreatEntity": ("FUN_00218b38", []),
    "CPed_GetWeaponSlot": ("FUN_00200148", []),
    "CPed_RemoveWeaponModel": ("FUN_001ffc90", []),
    "CDamageManager_SetDoorStatus": ("FUN_003f47b0", []),
    "OnEnterCarTaskComplete": ("FUN_002fd838", []),
    # --- Batch 16 ---
    "RpAnimBlendClumpGetFirstAssociation": ("FUN_00178828", []),
    "RpAnimBlendGetNextAssociation": ("FUN_00178868", []),
    "cDMAudio_ChangeMusicMode": ("FUN_002fa908", []),
    "CFileMgr_OpenFile": ("FUN_002206f0", []),
    "CRect_Ctor": ("FUN_002bf1a8", []),
    "CCarCtrl_SwitchVehicleToRealPhysics": ("FUN_0043b558", []),
    "CPed_SetLastPedState": ("FUN_002190c0", []),
    "CPed_GetSeekTarget": ("FUN_00218990", []),
    "CPed_GetPositionToOpenCarDoor": ("FUN_00303800", []),
    "CSprite2d_Draw": ("FUN_003dff20", []),
    "aCoronaSpriteNames": ("D_00487780", []),
    "CCoronas_aCoronas": ("D_00512560", []),
    # --- Batch 17 ---
    "CPed_SetFall": ("FUN_002022f0", ["AddPedEvent"]),
    "CPed_BlendAnimation": ("FUN_00215868", ["BlendPedAnimation"]),
    "CPed_AddAnimation": ("FUN_00215928", []),
    "CPed_SetTaskTargetEntity": (
        "FUN_00218478",
        ["SetLookTarget", "SetPedSeekEntity", "SetPedTaskTargetEntity", "SetSeekTarget"],
    ),
    "CPed_SetVehicleAnim": ("FUN_00219418", ["SetPedCurrentAnimAssoc", "SetPedPrimaryTask"]),
    "CPed_GetVehicleAnim": ("FUN_00219438", ["GetPedEntryAnimAssoc", "GetPedPrimaryTask"]),
    "CPed_SetMyVehicle": ("FUN_002195d8", ["SetPedVehicle"]),
    "CAnimManager_AddAnimation": ("FUN_00224fd0", ["CreateEnterCarTask"]),
    "CAnimManager_BlendAnimation": ("FUN_00225148", ["CreateEnterCarTaskWithTimeout"]),
    "CPlayerPed_GetPlayerInfoForThisPlayerPed": ("FUN_00237fb0", []),
    "RpClumpForAllAtomics": ("FUN_002c01f8", ["ClumpForAllAtomics"]),
    "RpHAnimHierarchyGetMatrixArray": ("FUN_0024e878", []),
    "RpHAnimIDGetIndex": ("FUN_0024e880", []),
    "CPlaceable_SetHeading": ("FUN_003a60c8", []),
    "CPad_GetAccelerate": ("FUN_002861d0", []),
    "ParseIntStr": ("FUN_004605f0", []),
    # --- Batch 18 ---
    "gpCoronaTexture": ("D_00487758", []),
    "CPad_UpdatePads": ("FUN_00284390", []),
    "CEmpireMgr_Alloc": ("FUN_0046ffb8", []),
    "CWorldLevel_Alloc": ("FUN_00471458", []),
    "CSimpleAllocator_GetFreeSpace": ("FUN_002bc1a8", []),
    "CSimpleAllocator_SetNodeLock": ("FUN_002bcf88", []),
    "CPed_GetLocalDirectionOffset": ("FUN_001fbbf0", []),
    "gNetworkSession": ("D_006EDF34", []),
    "gParticleData": ("D_0070F318", []),
    "gWorldLists": ("D_0048646C", []),
    "gAnimGroups": ("D_004860E0", []),
    "CWeather_InterpolationValue": ("D_004CD2F0", []),
    "CWeather_SunGlare": ("D_004CD434", []),
    "CStats_FavoriteRadioStationList": ("D_00741B70", []),
    "CPad_bInvertLook4Pad": ("D_00487A5C", []),
    "gWeaponModels": ("D_00486560", []),
    # --- Batch 19 ---
    "RwFrameGetLTM": ("FUN_001b50b0", []),
    "RwFrameUpdateObjects": ("FUN_001b4688", []),
    "CPed_TransformToNode": ("FUN_001d8e20", []),
    "Font_PrintStringInternal": ("FUN_003f3d88", []),
    "CShadows_StoreStaticShadow": ("FUN_003899b0", []),
    "Init2DRenderState": ("FUN_0019b118", []),
    "CVehicle_PreRenderNoOp": ("FUN_003ef900", []),
    "SetModelIsDeletable": ("FUN_003cbeb8", []),
    "CPed_SetWantedLevelNoDrop": ("FUN_002379e0", []),
    "GetPedAttractorManager": ("FUN_003fe718", []),
    "CTheZones_GetZoneInfoForTimeOfDay": ("FUN_00368260", []),
    "GaragesNode_Destroy": ("FUN_00410448", []),
    "AnimPlugin_GetAnimDataFirstWord": ("FUN_001566e0", []),
    "SetPedSeekPos": ("FUN_00218500", []),
    "CPed_SetObjectiveTimer": ("FUN_003bb3d8", []),
    # --- Batch 20 ---
    "CMissionCleanup_RemoveEntityFromList": ("FUN_00253de0", []),
    "CBaseModelInfo_AddRef": ("FUN_001ceb00", []),
    "CBaseModelInfo_RemoveRef": ("FUN_001ceb28", []),
    "FindPlayerCentreOfWorld": ("FUN_0024a4d0", []),
    "CPed_ReactToAttack": ("FUN_002201a0", []),
    "CPed_SetDuck": ("FUN_0030a150", []),
    "CPed_ClearDuck": ("FUN_0030a468", []),
    "CDamageManager_GetWheelStatus": ("FUN_003f47a0", []),
    "CDamageManager_SetWheelStatus": ("FUN_003f4790", []),
    "CDamageManager_GetDoorStatus": ("FUN_003f4818", []),
    "CVisibilityPlugins_GetClumpAlpha": ("FUN_0036ed68", []),
    "CVisibilityPlugins_SetClumpAlpha": ("FUN_0036ed60", []),
    "CCamera_ClearPlayerWeaponMode": ("FUN_00376b98", []),
    "CPed_RestoreHeadingRate": ("FUN_00210720", []),
    "CPed_ResetPathNodes": ("FUN_002097b8", []),
    # --- Batch 21 ---
    "Scene_camera": ("D_0051E490", []),
    "TheMemoryCard": ("D_00510480", []),
    "CGameLogic_pShortCutTaxi": ("D_004CD358", []),
    "CGangs_Gang": ("D_006F3CA8", []),
    "CPedStats_ms_apPedStats": ("D_004CD320", []),
    "CPool_GetPedIndex": ("FUN_004701b8", []),
    "CPool_GetObjectIndex": ("FUN_00472e20", []),
    "CShadows_AddPermanentShadow": ("FUN_003898e8", []),
    "CMatrix_ResetOrientation": ("FUN_004037e8", []),
    "CClumpModelInfo_FillFrameArray": ("FUN_001072b8", []),
    "CMenuManager_GetFocusPage": ("FUN_003b5ba8", []),
    "RwV3dTransformPoints": ("FUN_00175280", []),
    "CStreaming_MakeSpaceFor": ("FUN_003cc030", []),
    "CFont_CountLines": ("FUN_003f4308", []),
    # --- Batch 22 ---
    "CPed_SetLookTimer": ("FUN_00203a70", []),
    "CPed_ClearObjective": ("FUN_003bc778", []),
    "CPed_RestorePreviousObjective": ("FUN_003bc8f8", []),
    "CPad_StartShake": ("FUN_00283908", []),
    "CAutomobile_GetNumPassengers": ("FUN_003f39f0", []),
    "CAutomobile_CanPedOpenLocks": ("FUN_003e9930", []),
    "CStreaming_RegisterPointer": ("FUN_002e5e88", []),
    "CStreaming_UnregisterPointer": ("FUN_002e5f50", []),
    "CCollision_ProcessColModels": ("FUN_002b8ed0", []),
    "NotifyTargetPedJacked": ("FUN_00307550", []),
    "WaterLevel_GetDisplayWidth": ("FUN_00370b70", []),
    "WaterLevel_GetDisplayHeight": ("FUN_00370b80", []),
    "WaterLevel_GetDisplayXOffset": ("FUN_00370b60", []),
    "CStats_DaysPassed": ("D_004CD354", []),
    "pHeadlightShadowTexture": ("D_00489180", []),
    # --- Batch 23 ---
    "CPlayerInfo_m_nMoney": ("D_004E49CC", []),
    "CWeapon_bPhotographHasBeenTaken": ("D_00481CF8", []),
    "CWeapon_PhotographFrameCounter": ("D_00481CF4", []),
    "CSprite2d_dtor": ("FUN_003dfb68", []),
    "CSprite2d_SetTexture": ("FUN_003dfbc8", []),
    "CSprite2d_InitPerFrame": ("FUN_003dfc50", []),
    "CMissionCleanup_AddEntityToList": ("FUN_00253d80", []),
    "CSimpleAllocator_GetLargestFreeBlock": ("FUN_002bbb00", []),
    "CMenuPrefs_GetInstance": ("FUN_004769a0", []),
    "CColPoint_Assign": ("FUN_00108d58", []),
    "RwFrameCreate": ("FUN_001b46b0", []),
    "RwFrameForAllObjects": ("FUN_001b47a0", []),
    "RwFrameForAllChildren": ("FUN_001b4618", []),
    "AtomicDefaultRenderCallBack": ("FUN_0039ec18", []),
    "Timer2_FlushTexGsRegs": ("FUN_002f7908", []),
    # --- Batch 24 ---
    "GaragesNode_Init": ("FUN_00410380", []),
    "CAnimManager_GetAnimationBlockIndex": ("FUN_00224e48", []),
    "IsPosInCurrentZone": ("FUN_0010d458", []),
    "CVehicle_UpdateVisualDamage": ("FUN_0038a118", []),
    "FileClose": ("FUN_00220710", []),
    "AudioManager_SetEntityStatus": ("FUN_002fa430", []),
    "CVehicle_RemovePassenger": ("FUN_003e8ab8", []),
    "CPed_ClearAimFlag": ("FUN_001f13d0", []),
    "PlayOneShotScriptObject": ("FUN_00154c38", []),
    "RwCameraSetNearClipPlane": ("FUN_0018f3b0", []),
    "CTimer_Suspend": ("FUN_002f4ca8", []),
    "CTimer_Resume": ("FUN_002f4cc0", []),
    "CTimer_StartHardwareTimer": ("FUN_002f47c0", []),
    "CTimer_ResumeHardwareTimer": ("FUN_002f4818", []),
    "CTimer_Initialise": ("FUN_002f4858", []),
    # --- Batch 25 ---
    "gpModelIndices": ("D_0048A040", ["gSpecialModels", "gScriptModelIds", "g_pPlayerModelIndices"]),
    "ms_pBuildingPool": ("D_00487A9C", ["gBuildingPool"]),
    "bForceProcessControl": ("D_004CD140", []),
    "CPad_bObsoleteControllerMessage": ("D_004CD33C", []),
    "CPad_bDisplayNoControllerMessage": ("D_004CD338", []),
    "CObject_nNoTempObjects": ("D_004819E8", []),
    "CStats_BulletsThatHit": ("D_004CD474", []),
    "CTheScripts_IntroTextLines": ("D_0050D010", []),
    "CTheScripts_NumberOfIntroTextLinesThisFrame": ("D_004CD3F8", []),
    "CPed_SetFlee": ("FUN_00205c20", []),
    "CPed_SetFleePos": ("FUN_00205a68", ["SetFleePos"]),
    "CPed_SetDie": ("FUN_0020a3b8", []),
    "CPed_ClearWeapons": ("FUN_00200440", []),
    "CCamera_Fade": ("FUN_00376d90", ["CameraFade"]),
    "CCamera_SetFadeColour": ("FUN_0037c3f8", ["CameraSetFadeColour"]),
    "Font_GetStringWidth": ("FUN_003f4280", []),
    "RwCameraGetNearClipPlane": ("FUN_0018f448", []),
    "FileGetSize": ("FUN_00220750", []),
    "FileRead": ("FUN_00220778", []),
    "AudioManager_CreateEntity": ("FUN_002fa3f0", []),
    "Timer2_SetZBuffer": ("FUN_002f72c8", []),
    # --- Batch 26 ---
    "CObject_Construct": ("FUN_00130f40", ["ConstructObject"]),
    "CPad_GetSteeringUpDown": ("FUN_00285460", ["GetHeliThrottleInput"]),
    "CPad_GetLookLeft": ("FUN_00285940", []),
    "CPad_GetLookRight": ("FUN_00285ab0", []),
    "CPad_GetBrake": ("FUN_00286030", []),
    "CPed_IsGangMember": ("FUN_0020c320", ["IsPedTargetValid"]),
    "CPed_GetSeekPosition": ("FUN_002189e0", ["GetSeekPosition", "GetPedSeekPos", "GetPedSeekPosition"]),
    "CPed_HasNextPathNode": ("FUN_00218758", ["HasPedMoveTarget", "HasNextPathNode"]),
    "CPhysical_ProcessControl": ("FUN_00348988", []),
    "CEntity_Render": ("FUN_003c3e58", []),
    "CColSphere_Set": ("FUN_0031a1e0", []),
    "DPRINT": ("FUN_00473dc8", ["Error"]),
    "CPed_SetWeaponSlot": ("FUN_00200168", []),
    "CPed_ClearPointGunAt": ("FUN_001d0820", ["ClearPointGunAt", "CPed_ResetWeaponAnimState"]),
    "b_FoundRecentSavedGameWantToLoad": ("D_00489F24", []),
    "CMenuManager_m_bWantToLoad": ("D_0048A650", []),
    "CHud_m_HideRadar": ("D_004CD121", []),
    # --- Batch 27 ---
    "gaExplosion": ("D_0051E510", []),
    "gaEvent": ("D_00511960", []),
    "gEmptyString": ("D_004CD030", []),
    "gVolatileHeap": ("D_0051C660", []),
    "TheCamera_Orientation": ("D_006F4CB8", []),
    "TheCamera_m_matrix_pos_w": ("D_006F450C", []),
    "TheCamera_pToGarageWeAreIn": ("D_006F4CCC", []),
    "TheCamera_pToGarageWeAreInForHackAvoidFirstPerson": ("D_006F4CD0", []),
    "fmodf": ("FUN_0044a8e8", []),
    "CVehicle_CanBeDeleted": ("FUN_003e69f0", []),
    "CPlayerInfo_GetPos": ("FUN_0024a0d8", []),
    "CPlayerInfo_MakePlayerSafe": ("FUN_0024a940", []),
    "CPed_RestartNonPartialAnims": ("FUN_001eff60", []),
    "CPed_OurPedCanSeeThisOne": ("FUN_001ef4c0", []),
    "CVehicle_IsLawEnforcementVehicle": ("FUN_003ea160", []),
    "CColModel_Construct": ("FUN_00288440", []),
    # --- Batch 28 ---
    "lua_type": ("FUN_00109970", []),
    "lua_tonumber": ("FUN_00109b90", []),
    "lua_toboolean": ("FUN_00109be8", []),
    "lua_tostring": ("FUN_00109c38", []),
    "lua_isnumber": ("FUN_00109a20", []),
    "lua_pushnumber": ("FUN_00109e80", []),
    "lua_pushboolean": ("FUN_0010a148", []),
    "lua_pushstring": ("FUN_00109f28", []),
    "lua_setmetatable": ("FUN_0010a520", []),
    "luaM_realloc_": ("FUN_003906e0", []),
    "luaG_runerror": ("FUN_002dd2e8", []),
    "strncpy": ("FUN_0045db48", []),
    "strcat": ("FUN_0045d14c", []),
    "strncat": ("FUN_0045d7c8", []),
    "strchr": ("FUN_0045d27c", []),
    # --- Batch 29 ---
    "lua_gettop": ("FUN_00109770", []),
    "lua_settop": ("FUN_00109788", []),
    "lua_pushvalue": ("FUN_00109928", []),
    "lua_pushlstring": ("FUN_00109ea0", []),
    "lua_pushcclosure": ("FUN_0010a068", []),
    "lua_newuserdata": ("FUN_0010a980", []),
    "luaL_error": ("FUN_00199ea8", []),
    "luaL_getmetatable": ("FUN_0019a058", []),
    "luaL_checkudata": ("FUN_0019a088", []),
    "luaL_checkstack": ("FUN_0019a128", []),
    "luaL_checktype": ("FUN_0019a178", []),
    "luaL_checklstring": ("FUN_0019a218", []),
    "luaL_checknumber": ("FUN_0019a318", []),
    "luaL_buffinit": ("FUN_0019aca8", []),
    "fptodp": ("FUN_00445600", []),
    # --- Batch 30 ---
    "lua_rawget": ("FUN_0010a1e0", []),
    "lua_rawset": ("FUN_0010a448", []),
    "lua_rawgeti": ("FUN_0010a228", []),
    "lua_insert": ("FUN_00109860", []),
    "lua_newtable": ("FUN_0010a288", []),
    "lua_pushnil": ("FUN_00109e68", []),
    "lua_gettable": ("FUN_0010a190", []),
    "lua_call": ("FUN_0010a620", []),
    "lua_pushfstring": ("FUN_00109fe8", []),
    "lua_concat": ("FUN_0010a8c0", []),
    "lua_rawseti": ("FUN_0010a4b0", []),
    "lua_touserdata": ("FUN_00109d48", []),
    "lua_settable": ("FUN_0010a400", []),
    "lua_getmetatable": ("FUN_0010a300", []),
    "CFileMgr_Read": ("FUN_001791a8", []),
    # --- Batch 31 ---
    "CTheScripts_ClearSpaceForMissionEntity": ("FUN_0025a428", []),
    "CEntity_IsVisible": ("FUN_003c42c0", []),
    "CEntity_UpdateRpHAnim": ("FUN_003c3250", []),
    "CVehicle_IsUpsideDown": ("FUN_003e9878", []),
    "CEntity_PruneReferences": ("FUN_0036d5e8", ["CPhysical_PruneReferences"]),
    "CCamera_Restore": ("FUN_0037bf30", []),
    "GetWaterLevelNoWaves": ("FUN_0026f108", ["GetWaterZAtXY"]),
    "WaterLevel_GetCurrentDisplayXOffset": ("FUN_00370b18", []),
    "WaterLevel_GetDisplayField58": ("FUN_00370b90", []),
    "WaterLevel_GetDisplayFlags": ("FUN_00370ba0", []),
    "CFire_Extinguish": ("FUN_002be8d0", []),
    "CBike_Construct": ("FUN_00335298", ["CBike_Create"]),
    "CBmx_Construct": ("FUN_0024ebc8", ["CBmx_Create"]),
    "SetPedMoveSpeedRatio": ("FUN_00218400", []),
    # --- Batch 32 ---
    "GsBuffer": ("D_00520F90", []),
    "GsState": ("D_006EDCA0", []),
    "CUserDisplay_OnscnTimer": ("D_0050AA18", []),
    "CMenuManager_m_bWantToRestart": ("D_0048A654", []),
    "TheCamera_m_PlayerWeaponMode_Mode": ("D_006F4CC0", []),
    "CWorld_bIncludeDeadPeds": ("D_004CD180", []),
    "gMoviePlayerBuffer": ("D_00486B08", []),
    "gSfxSampleCount": ("D_00481910", []),
    "CPed_bUseNewPathFinding": ("D_0048A638", []),
    "gTempColPoint": ("D_004E52B0", []),
    "GsState_SetFlags": ("FUN_00317e20", []),
    "TransformPoints4f": ("FUN_00175338", []),
    "Timer2_SetScissorRect": ("FUN_00175408", []),
    "String_Assign": ("FUN_0046fe48", []),
    "CPed_IsFacingEntity": ("FUN_002fce00", []),
    # --- Batch 33 ---
    "gpShadowCarTex": ("D_00489168", []),
    "gpShadowPedTex": ("D_0048916C", []),
    "gpShadowHeliTex": ("D_00489170", []),
    "gpShadowBikeTex": ("D_00489174", []),
    "gpShadowBaronTex": ("D_00489178", []),
    "gpOutline1Tex": ("D_00489184", []),
    "gpOutline2Tex": ("D_00489188", []),
    "gpOutline3Tex": ("D_0048918C", []),
    "gpBloodPoolTex": ("D_00489190", []),
    "gpFootprintTex": ("D_00489194", []),
    "gpWalkDontTex": ("D_0048919C", []),
    "gpPostShadowTex": ("D_004891A0", []),
    "gpFightRingTex": ("D_004891A4", []),
    "gpFrontendSource": ("D_0048FCB0", []),
    "CKeyGen_GetUppercaseKey": ("FUN_00366480", []),
    "CStreaming_GetModelFlags": ("FUN_003cbdc8", []),
    "CPad_GetLeftStickX": ("FUN_00287640", []),
    "CPad_GetLeftStickY": ("FUN_00287678", []),
    "CEmpireHud_Alloc": ("FUN_00470cb0", []),
    "FrontendSource_Alloc": ("FUN_00473e30", []),
    "CMessages_AddBigMessage": ("FUN_003af508", []),
    "DelayThread": ("FUN_00468318", []),
    "ceilf": ("FUN_0044a008", []),
    # --- Batch 34 ---
    "Timer2_SetTextureMatrix": ("FUN_002f7090", []),
    "MenuWidget_IsFocused": ("FUN_004109a0", []),
    "CFireManager_StartFireOnEntity": ("FUN_002bd7c8", []),
    "CRadar_ClearBlipForEntity": ("FUN_001152e8", []),
    "IsClumpSkinned": ("FUN_0019b320", []),
    "FindPlayerEntity": ("FUN_0024a350", []),
    "GetCarPathLinkCentrePosition": ("FUN_00266bc0", []),
    "GetCarPathLinkDirection": ("FUN_00266cf0", []),
    "CWorld_RemoveReferencesToDeletedObject": ("FUN_00196940", []),
    "CPopulation_AddPedInCar": ("FUN_002b3ca0", []),
    "CSurfaceTable_GetAdhesiveLimit": ("FUN_0036c4f8", []),
    "CSurfaceTable_GetWetMultiplier": ("FUN_0036c5b8", []),
    "CTheZones_FindSmallestNavigationZoneForPosition": ("FUN_00367c98", []),
    "IsVehicleDriver": ("FUN_003e9520", []),
    # --- Batch 35 ---
    "gScriptGarages": ("D_0050DF80", []),
    "CStats_WantedStarsAttained": ("D_004CD470", []),
    "CStats_WantedStarsEvaded": ("D_004CD478", []),
    "gTrafficLightBrightness": ("D_004CD584", []),
    "CDarkel_Status": ("D_004CD4CA", []),
    "CPed_ms_vec2DFleePosition": ("D_004FE998", []),
    "gpWaterRaster": ("D_004874C8", []),
    "bHoverCheat": ("D_0048A16C", []),
    "gScriptTextState": ("D_00487450", []),
    "bWheelsOnlyCheat": ("D_0048A154", []),
    "gGarageMessageStartTime": ("D_00487434", []),
    "gGarageMessageEndTime": ("D_00487438", []),
    "gStreamingInfo": ("D_0048A9A0", []),
    "Font_GetColor": ("FUN_003f4040", []),
    "CSprite_RenderBufferedOneXLUSprite": ("FUN_003a03a8", []),
    # --- Commented out (tentative / ambiguous / short names) ---
    # "GameSin": ("FUN_0044a2d0", ["CamSin"]),   # "Sin" omitted (short-name collision risk)
    # "GameCos": ("FUN_0044a0e0", ["CamCos"]),   # "Cos" omitted (short-name collision risk)
    # "GetRandomNumberInRange": ("FUN_00443bc8", ["Mul64", "MultiplyRandomHigh", "FUN_00443bc8_Ret"]),
}

PROTECTED_RE = re.compile(
    r"//[^\n]*"
    r"|/\*.*?\*/"
    r'|"(?:\\.|[^"\\])*"'
    r"|'(?:\\.|[^'\\])*'"
    r"|\bINCLUDE_ASM\s*\([^;)]*\)"
    r"|\b(?:__asm__|__asm|asm)\s*(?:(?:__volatile__|volatile)\s*)?\([^)]*\)",
    re.DOTALL,
)

EXTERN_VAR_RE = re.compile(
    r"^(?P<prefix>[ \t]*extern[ \t]+(?:\"C\"[ \t]+)?"
    r"(?:(?:const|volatile|struct|class|enum|unsigned|signed)[ \t]+)*"
    r"[A-Za-z_][A-Za-z0-9_:<>]*[\s\*&]+)"
    r"(?P<sym>D_[0-9A-Fa-f]{8})"
    r"(?P<suffix>(?:\s*\[[^\]]*\])*)\s*;\s*$"
)

FUNC_PROTO_RE = re.compile(
    r"^(?P<prefix>[ \t]*(?:extern[ \t]+(?:\"C\"[ \t]+)?)?(?:static[ \t]+)?(?:inline[ \t]+)?"
    r"(?:(?:const|volatile|struct|class|enum|unsigned|signed)[ \t]+)*"
    r"[A-Za-z_][A-Za-z0-9_:<>]*[\s\*&]+)"
    r"(?P<sym>FUN_[0-9A-Fa-f]{8})"
    r"(?P<params>\s*\([^;{}]*\))\s*;\s*$"
)

FUNC_DEF_OR_ML_RE = re.compile(
    r"^[ \t]*(?:extern[ \t]+(?:\"C\"[ \t]+)?)?(?:static[ \t]+)?(?:inline[ \t]+)?"
    r"(?:(?:const|volatile|struct|class|enum|unsigned|signed)[ \t]+)*"
    r"[A-Za-z_][A-Za-z0-9_:<>]*[\s\*&]+"
    r"(?P<sym>FUN_[0-9A-Fa-f]{8})\s*\("
)


def build_lookup(only: set[str] | None):
    old_to_canon: dict[str, str] = {}
    raw_to_canon: dict[str, str] = {}

    for canon, (raw, aliases) in CANONICAL_MAP.items():
        if only and canon not in only and raw not in only:
            continue
        for name in [raw, *aliases]:
            if name in old_to_canon and old_to_canon[name] != canon:
                raise ValueError(f"Mapping collision: {name} -> {old_to_canon[name]} vs {canon}")
            old_to_canon[name] = canon
        raw_to_canon[raw] = canon

    return old_to_canon, raw_to_canon


def process_line(
    line: str,
    old_to_canon: dict[str, str],
    raw_to_canon: dict[str, str],
    ident_re: re.Pattern,
    counts: Counter,
    warnings: list[str],
    filepath: str,
    lineno: int,
    decls_seen: dict[str, int],
) -> str:
    newline = "\n" if line.endswith("\n") else ""
    body = line[:-1] if newline else line

    code_part = body
    trailing_comment = ""
    if "//" in body and '"' not in body and "'" not in body:
        idx = body.index("//")
        code_part, trailing_comment = body[:idx].rstrip(), body[idx:]
        comment_gap = body[len(code_part) : idx]
    else:
        comment_gap = ""

    if "__asm__" not in code_part and "INCLUDE_ASM" not in code_part:
        m = EXTERN_VAR_RE.match(code_part)
        if m and m.group("sym") in raw_to_canon:
            raw = m.group("sym")
            canon = raw_to_canon[raw]
            counts[canon] += 1
            decls_seen[canon] += 1
            new_code = f'{m.group("prefix")}{canon}{m.group("suffix")} __asm__("{raw}");'
            return new_code + comment_gap + trailing_comment + newline

        m = FUNC_PROTO_RE.match(code_part)
        if m and m.group("sym") in raw_to_canon:
            raw = m.group("sym")
            canon = raw_to_canon[raw]
            counts[canon] += 1
            decls_seen[canon] += 1
            new_code = f'{m.group("prefix")}{canon}{m.group("params")} __asm__("{raw}");'
            return new_code + comment_gap + trailing_comment + newline

        m = FUNC_DEF_OR_ML_RE.match(code_part)
        if m and m.group("sym") in raw_to_canon and ";" not in code_part:
            raw = m.group("sym")
            warnings.append(
                f"{filepath}:{lineno}: skipped definition/multi-line proto for {raw} -> {raw_to_canon[raw]}"
            )
            return line

    for raw, canon in raw_to_canon.items():
        if f'__asm__("{raw}")' in code_part:
            decls_seen[canon] += 1

    out: list[str] = []
    pos = 0
    for pm in PROTECTED_RE.finditer(body):
        seg = body[pos : pm.start()]
        out.append(replace_code_segment(seg, old_to_canon, ident_re, counts))
        out.append(pm.group(0))
        pos = pm.end()
    out.append(replace_code_segment(body[pos:], old_to_canon, ident_re, counts))
    return "".join(out) + newline


def replace_code_segment(
    seg: str, old_to_canon: dict[str, str], ident_re: re.Pattern, counts: Counter
) -> str:
    if not seg:
        return seg

    def repl(m: re.Match) -> str:
        name = m.group(0)
        canon = old_to_canon.get(name)
        if not canon or canon == name:
            return name
        counts[canon] += 1
        return canon

    return ident_re.sub(repl, seg)


SCOPE_TOKEN_RE = re.compile(
    r"::"
    r"|__attribute__\s*\(\([^)]*\)\)"
    r"|[{}();=:]"
    r"|\b(?:class|struct|union|enum|typedef|extern|namespace)\b"
    r"|[A-Za-z_]\w*"
)


def _strip_comments_and_strings(line: str) -> str:
    s = re.sub(r'"(?:\\.|[^"\\])*"', '""', line)
    s = re.sub(r"'(?:\\.|[^'\\])*'", "''", s)
    s = re.sub(r"/\*.*?\*/", " ", s)
    if "//" in s:
        s = s[: s.index("//")]
    return s


def _update_scope_state(
    code: str, brace_stack: list[str], paren_depth: int, pending_type: bool
) -> tuple[list[str], int, bool, bool]:
    saw_type_body = False
    for tok in SCOPE_TOKEN_RE.findall(code):
        if tok.startswith("__attribute__"):
            continue
        if tok == "(":
            paren_depth += 1
            if paren_depth == 1:
                pending_type = False
        elif tok == ")":
            paren_depth = max(0, paren_depth - 1)
        elif paren_depth > 0:
            continue
        elif tok in ("class", "struct", "union"):
            pending_type = True
        elif tok in ("enum", "extern", "namespace"):
            pending_type = False
        elif tok in (";", "="):
            pending_type = False
        elif tok == "{":
            if pending_type:
                brace_stack.append("type")
                saw_type_body = True
            else:
                brace_stack.append("other")
            pending_type = False
        elif tok == "}":
            if brace_stack:
                brace_stack.pop()
            pending_type = False
    return brace_stack, paren_depth, pending_type, saw_type_body


def run_pass(orig_lines, old_to_canon, raw_to_canon, ident_re, warnings, filepath):
    new_lines: list[str] = []
    in_block_comment = False
    brace_stack: list[str] = []
    paren_depth = 0
    pending_type = False
    decls_seen: dict[str, int] = defaultdict(int)
    file_counts: Counter = Counter()

    for lineno, line in enumerate(orig_lines, 1):
        if in_block_comment:
            new_lines.append(line)
            if "*/" in line:
                in_block_comment = False
            continue

        stripped = re.sub(r'"(?:\\.|[^"\\])*"', "", line)
        if "/*" in stripped and "*/" not in stripped[stripped.index("/*") + 2 :]:
            in_block_comment = True
            new_lines.append(line)
            continue

        in_type_body = bool(brace_stack) and brace_stack[-1] == "type"
        code_for_scope = _strip_comments_and_strings(line)
        brace_stack, paren_depth, pending_type, saw_type_body = _update_scope_state(
            code_for_scope, brace_stack, paren_depth, pending_type
        )
        if in_type_body or saw_type_body:
            if ident_re.search(code_for_scope) or any(raw in code_for_scope for raw in raw_to_canon):
                warnings.append(
                    f"{filepath}:{lineno}: skipped line inside class/struct/union scope"
                )
            new_lines.append(line)
            continue

        new_lines.append(
            process_line(
                line, old_to_canon, raw_to_canon, ident_re,
                file_counts, warnings, filepath, lineno, decls_seen,
            )
        )

    return new_lines, file_counts, decls_seen


def main():
    ap = argparse.ArgumentParser(description="Safely unify canonical symbol aliases (dry-run by default).")
    ap.add_argument("paths", nargs="*", default=["src", "include"], help="Directories to scan (default: src include)")
    ap.add_argument("--apply", action="store_true", help="Write changes to disk (default: dry-run)")
    ap.add_argument("--diff", action="store_true", help="Print unified diffs for changed files")
    ap.add_argument("--only", help="Comma-separated canonical names or raw symbols to process")
    ap.add_argument("--skip-conflicts", action="store_true", help="Skip symbols declared more than once in the same file")
    args = ap.parse_args()

    only = {s.strip() for s in args.only.split(",") if s.strip()} if args.only else None
    old_to_canon, raw_to_canon = build_lookup(only)
    if not old_to_canon:
        print("No matching symbols in CANONICAL_MAP.")
        return

    alts = "|".join(re.escape(k) for k in sorted(old_to_canon, key=len, reverse=True))
    ident_re = re.compile(rf"(?<!\.)(?<!->)(?<!::)\b(?:{alts})\b(?!::)")

    total_counts: Counter = Counter()
    warnings: list[str] = []
    changed_files = 0
    total_files = 0

    for root in map(Path, args.paths):
        if not root.exists():
            continue
        for p in ([root] if root.is_file() else sorted(root.rglob("*"))): 
            if p.suffix not in EXTS or not p.is_file():
                continue
            total_files += 1
            orig_lines = p.read_text(errors="ignore").splitlines(keepends=True)
            new_lines, file_counts, decls_seen = run_pass(
                orig_lines, old_to_canon, raw_to_canon, ident_re, warnings, str(p)
            )

            conflicting = {canon for canon, n in decls_seen.items() if n > 1}
            if args.skip_conflicts and conflicting:
                filtered_old = {k: v for k, v in old_to_canon.items() if v not in conflicting}
                filtered_raw = {k: v for k, v in raw_to_canon.items() if v not in conflicting}
                for canon in sorted(conflicting):
                    warnings.append(f"{p}: skipped {canon} ({decls_seen[canon]} declarations in file)")
                if not filtered_old:
                    continue
                f_alts = "|".join(re.escape(k) for k in sorted(filtered_old, key=len, reverse=True))
                f_ident_re = re.compile(rf"(?<!\.)(?<!->)(?<!::)\b(?:{f_alts})\b(?!::)")
                new_lines, file_counts, _ = run_pass(
                    orig_lines, filtered_old, filtered_raw, f_ident_re, warnings, str(p)
                )

            if new_lines != orig_lines:
                changed_files += 1
                total_counts.update(file_counts)
                if not args.skip_conflicts:
                    for canon, n in sorted(decls_seen.items()):
                        if n > 1 and file_counts[canon] > 0:
                            warnings.append(f"{p}: {n} declarations of {canon} (check for duplicates/mismatches)")

                if args.diff:
                    diff = difflib.unified_diff(orig_lines, new_lines, fromfile=str(p), tofile=str(p), n=2)
                    print("".join(diff), end="")

                if args.apply:
                    p.write_text("".join(new_lines))

    mode = "APPLIED" if args.apply else "DRY RUN (no files modified)"
    print(f"\n=== {mode} ===")
    print(f"Scanned {total_files} files | {changed_files} would change" if not args.apply else f"Scanned {total_files} files | {changed_files} updated")
    print(f"Total replacements: {sum(total_counts.values()):,}\n")

    if total_counts:
        print(f"{'Canonical Name':<34} {'Raw Symbol':<14} {'Hits':>6}")
        print("-" * 56)
        for canon, n in total_counts.most_common():
            print(f"{canon:<34} {CANONICAL_MAP[canon][0]:<14} {n:>6}")

    if warnings:
        print(f"\n=== Warnings ({len(warnings)}) ===")
        for w in warnings[:40]:
            print(f"  ! {w}")
        if len(warnings) > 40:
            print(f"  ... and {len(warnings) - 40} more")


if __name__ == "__main__":
    main()
