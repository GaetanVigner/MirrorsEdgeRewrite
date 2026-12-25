# Mirror's Edge: rewrite progress

Generated on 2026-12-25 by [Any360](https://github.com/GaetanVigner/Any360)'s `tools/title_progress.py`. Built and tested with Any360 0.1.1224 (42005da4). What is still missing, step by step: [ROADMAP.md](ROADMAP.md). Every function: [functions.csv](functions.csv). Counts: [progress.json](progress.json).

![Progress](progress.svg)

## Where it stands

| Axis | Done | Of | Share | Notes |
|---|---|---|---|---|
| System calls on `any360::sys` | 261 | 275 | 95% | all eight groups, by default (`--any360_sys_groups=none` for ReXGlue's kernel) |
| Graphics on `any360::gfx` (GPU features Any360 handles) | 285 | 286 | 100% | by default (`--any360_gpu=false` for ReXGlue's GPU); the first level is playable through `any360::gfx`: its depth pre-pass, predicated tiling, shadow maps and HDR lighting drawn right |
| Host (XEX loader, address space, threads, window, input, audio output) | 0 | 2 | 0% | ReXGlue's host runs the title; Any360 steps 13 and 14 |
| Game functions rewritten in C++ | 0 | 42,828 | 0% | 0 more verified against the original in the sandbox |
| Library functions (SDK, middleware) replaced | 58 | 6,066 | 1.0% | replaced as units, not decompiled |
| Middleware functions (third-party physics, AI, scripting, video) | - | 4,938 | - | kept recompiled or relinked from the vendor's library, not rewritten |
| Instructions of rewritten functions | 2,714 | 3,276,176 | 0.08% | PowerPC instructions of the original |

## System calls

The 275 kernel and XAM functions the title imports, by the group a title switches to `any360::sys` at once. **any360**: on any360::sys in this title. **ready**: native in Any360, not switched on in this title yet. **unbound**: native in Any360, bound by nothing yet: ReXGlue's runtime answers it. **runtime**: ReXGlue's runtime, not in Any360. **stub**: a stub in every runtime. **missing**: provided by nothing.

| Group | any360 | ready | unbound | runtime | stub | missing | Total |
|---|---|---|---|---|---|---|---|
| stateless | 37 | 0 | 0 | 0 | 0 | 0 | 37 |
| files | 26 | 0 | 0 | 0 | 0 | 0 | 26 |
| objects | 23 | 0 | 0 | 0 | 0 | 0 | 23 |
| threads | 31 | 0 | 0 | 0 | 0 | 0 | 31 |
| memory | 18 | 0 | 0 | 0 | 0 | 0 | 18 |
| xam | 105 | 0 | 0 | 0 | 3 | 0 | 108 |
| input | 3 | 0 | 0 | 0 | 0 | 0 | 3 |
| audio | 8 | 0 | 0 | 0 | 0 | 0 | 8 |
| video | 10 | 0 | 11 | 0 | 0 | 0 | 21 |

<details><summary>Every call</summary>

| Group | Library | Function | State |
|---|---|---|---|
| stateless | xboxkrnl | `DbgBreakPoint` | any360 |
| stateless | xboxkrnl | `DbgPrint` | any360 |
| stateless | xboxkrnl | `ExGetXConfigSetting` | any360 |
| stateless | xboxkrnl | `KeBugCheck` | any360 |
| stateless | xboxkrnl | `KeBugCheckEx` | any360 |
| stateless | xboxkrnl | `KeEnableFpuExceptions` | any360 |
| stateless | xboxkrnl | `RtlCaptureContext` | any360 |
| stateless | xboxkrnl | `RtlCompareMemoryUlong` | any360 |
| stateless | xboxkrnl | `RtlCompareStringN` | any360 |
| stateless | xboxkrnl | `RtlFillMemoryUlong` | any360 |
| stateless | xboxkrnl | `RtlImageXexHeaderField` | any360 |
| stateless | xboxkrnl | `RtlInitAnsiString` | any360 |
| stateless | xboxkrnl | `RtlInitUnicodeString` | any360 |
| stateless | xboxkrnl | `RtlMultiByteToUnicodeN` | any360 |
| stateless | xboxkrnl | `RtlNtStatusToDosError` | any360 |
| stateless | xboxkrnl | `RtlRaiseException` | any360 |
| stateless | xboxkrnl | `RtlTimeFieldsToTime` | any360 |
| stateless | xboxkrnl | `RtlTimeToTimeFields` | any360 |
| stateless | xboxkrnl | `RtlUnicodeToMultiByteN` | any360 |
| stateless | xboxkrnl | `RtlUnwind` | any360 |
| stateless | xboxkrnl | `RtlUpcaseUnicodeChar` | any360 |
| stateless | xam | `XGetAVPack` | any360 |
| stateless | xam | `XGetGameRegion` | any360 |
| stateless | xam | `XGetLanguage` | any360 |
| stateless | xam | `XamGetExecutionId` | any360 |
| stateless | xam | `XamGetSystemVersion` | any360 |
| stateless | xam | `XamVoiceClose` | any360 |
| stateless | xam | `XamVoiceCreate` | any360 |
| stateless | xam | `XamVoiceHeadsetPresent` | any360 |
| stateless | xam | `XamVoiceSubmitPacket` | any360 |
| stateless | xboxkrnl | `XeCryptSha` | any360 |
| stateless | xboxkrnl | `XeKeysConsolePrivateKeySign` | any360 |
| stateless | xboxkrnl | `XeKeysConsoleSignatureVerification` | any360 |
| stateless | xboxkrnl | `__C_specific_handler` | any360 |
| stateless | xboxkrnl | `_snprintf` | any360 |
| stateless | xboxkrnl | `_vsnprintf` | any360 |
| stateless | xboxkrnl | `sprintf` | any360 |
| files | xboxkrnl | `FscSetCacheElementCount` | any360 |
| files | xboxkrnl | `IoCheckShareAccess` | any360 |
| files | xboxkrnl | `IoCompleteRequest` | any360 |
| files | xboxkrnl | `IoCreateDevice` | any360 |
| files | xboxkrnl | `IoDeleteDevice` | any360 |
| files | xboxkrnl | `IoDismountVolume` | any360 |
| files | xboxkrnl | `IoDismountVolumeByFileHandle` | any360 |
| files | xboxkrnl | `IoInvalidDeviceRequest` | any360 |
| files | xboxkrnl | `IoRemoveShareAccess` | any360 |
| files | xboxkrnl | `IoSetShareAccess` | any360 |
| files | xboxkrnl | `NtCreateFile` | any360 |
| files | xboxkrnl | `NtDeviceIoControlFile` | any360 |
| files | xboxkrnl | `NtFlushBuffersFile` | any360 |
| files | xboxkrnl | `NtOpenFile` | any360 |
| files | xboxkrnl | `NtQueryDirectoryFile` | any360 |
| files | xboxkrnl | `NtQueryFullAttributesFile` | any360 |
| files | xboxkrnl | `NtQueryInformationFile` | any360 |
| files | xboxkrnl | `NtQueryVolumeInformationFile` | any360 |
| files | xboxkrnl | `NtReadFile` | any360 |
| files | xboxkrnl | `NtReadFileScatter` | any360 |
| files | xboxkrnl | `NtSetInformationFile` | any360 |
| files | xboxkrnl | `NtWriteFile` | any360 |
| files | xboxkrnl | `ObCreateSymbolicLink` | any360 |
| files | xboxkrnl | `ObDeleteSymbolicLink` | any360 |
| files | xboxkrnl | `StfsControlDevice` | any360 |
| files | xboxkrnl | `StfsCreateDevice` | any360 |
| objects | xboxkrnl | `KeInitializeSemaphore` | any360 |
| objects | xboxkrnl | `KeReleaseSemaphore` | any360 |
| objects | xboxkrnl | `KeResetEvent` | any360 |
| objects | xboxkrnl | `KeSetEvent` | any360 |
| objects | xboxkrnl | `KeWaitForMultipleObjects` | any360 |
| objects | xboxkrnl | `KeWaitForSingleObject` | any360 |
| objects | xboxkrnl | `NtCancelTimer` | any360 |
| objects | xboxkrnl | `NtClearEvent` | any360 |
| objects | xboxkrnl | `NtClose` | any360 |
| objects | xboxkrnl | `NtCreateEvent` | any360 |
| objects | xboxkrnl | `NtCreateMutant` | any360 |
| objects | xboxkrnl | `NtCreateTimer` | any360 |
| objects | xboxkrnl | `NtDuplicateObject` | any360 |
| objects | xboxkrnl | `NtPulseEvent` | any360 |
| objects | xboxkrnl | `NtReleaseMutant` | any360 |
| objects | xboxkrnl | `NtSetEvent` | any360 |
| objects | xboxkrnl | `NtSetTimerEx` | any360 |
| objects | xboxkrnl | `NtWaitForMultipleObjectsEx` | any360 |
| objects | xboxkrnl | `NtWaitForSingleObjectEx` | any360 |
| objects | xboxkrnl | `ObDereferenceObject` | any360 |
| objects | xboxkrnl | `ObIsTitleObject` | any360 |
| objects | xboxkrnl | `ObReferenceObject` | any360 |
| objects | xboxkrnl | `ObReferenceObjectByHandle` | any360 |
| threads | xboxkrnl | `ExCreateThread` | any360 |
| threads | xboxkrnl | `ExTerminateThread` | any360 |
| threads | xboxkrnl | `HalReturnToFirmware` | any360 |
| threads | xboxkrnl | `InterlockedFlushSList` | any360 |
| threads | xboxkrnl | `InterlockedPopEntrySList` | any360 |
| threads | xboxkrnl | `KeAcquireSpinLockAtRaisedIrql` | any360 |
| threads | xboxkrnl | `KeDelayExecutionThread` | any360 |
| threads | xboxkrnl | `KeEnterCriticalRegion` | any360 |
| threads | xboxkrnl | `KeGetCurrentProcessType` | any360 |
| threads | xboxkrnl | `KeLeaveCriticalRegion` | any360 |
| threads | xboxkrnl | `KeQueryPerformanceFrequency` | any360 |
| threads | xboxkrnl | `KeQuerySystemTime` | any360 |
| threads | xboxkrnl | `KeRaiseIrqlToDpcLevel` | any360 |
| threads | xboxkrnl | `KeReleaseSpinLockFromRaisedIrql` | any360 |
| threads | xboxkrnl | `KeResumeThread` | any360 |
| threads | xboxkrnl | `KeSetAffinityThread` | any360 |
| threads | xboxkrnl | `KeSetBasePriorityThread` | any360 |
| threads | xboxkrnl | `KeTlsAlloc` | any360 |
| threads | xboxkrnl | `KeTlsFree` | any360 |
| threads | xboxkrnl | `KeTlsGetValue` | any360 |
| threads | xboxkrnl | `KeTlsSetValue` | any360 |
| threads | xboxkrnl | `KfAcquireSpinLock` | any360 |
| threads | xboxkrnl | `KfLowerIrql` | any360 |
| threads | xboxkrnl | `KfReleaseSpinLock` | any360 |
| threads | xboxkrnl | `KiApcNormalRoutineNop` | any360 |
| threads | xboxkrnl | `NtResumeThread` | any360 |
| threads | xboxkrnl | `NtSuspendThread` | any360 |
| threads | xboxkrnl | `RtlEnterCriticalSection` | any360 |
| threads | xboxkrnl | `RtlInitializeCriticalSection` | any360 |
| threads | xboxkrnl | `RtlLeaveCriticalSection` | any360 |
| threads | xboxkrnl | `RtlTryEnterCriticalSection` | any360 |
| memory | xboxkrnl | `ExAllocatePool` | any360 |
| memory | xboxkrnl | `ExAllocatePoolTypeWithTag` | any360 |
| memory | xboxkrnl | `ExFreePool` | any360 |
| memory | xboxkrnl | `KeLockL2` | any360 |
| memory | xboxkrnl | `KeUnlockL2` | any360 |
| memory | xboxkrnl | `MmAllocatePhysicalMemoryEx` | any360 |
| memory | xboxkrnl | `MmFreePhysicalMemory` | any360 |
| memory | xboxkrnl | `MmGetPhysicalAddress` | any360 |
| memory | xboxkrnl | `MmQueryAddressProtect` | any360 |
| memory | xboxkrnl | `MmQueryStatistics` | any360 |
| memory | xboxkrnl | `MmSetAddressProtect` | any360 |
| memory | xboxkrnl | `NtAllocateVirtualMemory` | any360 |
| memory | xboxkrnl | `NtFreeVirtualMemory` | any360 |
| memory | xboxkrnl | `NtQueryVirtualMemory` | any360 |
| memory | xboxkrnl | `RtlFreeAnsiString` | any360 |
| memory | xboxkrnl | `RtlUnicodeStringToAnsiString` | any360 |
| memory | xam | `XamAlloc` | any360 |
| memory | xam | `XamFree` | any360 |
| xam | xboxkrnl | `ExRegisterTitleTerminateNotification` | any360 |
| xam | xam | `NetDll_WSACleanup` | any360 |
| xam | xam | `NetDll_WSACloseEvent` | any360 |
| xam | xam | `NetDll_WSACreateEvent` | any360 |
| xam | xam | `NetDll_WSAGetLastError` | any360 |
| xam | xam | `NetDll_WSAGetOverlappedResult` | any360 |
| xam | xam | `NetDll_WSARecv` | any360 |
| xam | xam | `NetDll_WSARecvFrom` | any360 |
| xam | xam | `NetDll_WSAResetEvent` | any360 |
| xam | xam | `NetDll_WSASetEvent` | any360 |
| xam | xam | `NetDll_WSAStartup` | any360 |
| xam | xam | `NetDll_WSAWaitForMultipleEvents` | any360 |
| xam | xam | `NetDll_XNetCleanup` | any360 |
| xam | xam | `NetDll_XNetConnect` | any360 |
| xam | xam | `NetDll_XNetCreateKey` | any360 |
| xam | xam | `NetDll_XNetDnsLookup` | any360 |
| xam | xam | `NetDll_XNetDnsRelease` | any360 |
| xam | xam | `NetDll_XNetGetConnectStatus` | stub |
| xam | xam | `NetDll_XNetGetEthernetLinkStatus` | any360 |
| xam | xam | `NetDll_XNetGetTitleXnAddr` | any360 |
| xam | xam | `NetDll_XNetInAddrToXnAddr` | any360 |
| xam | xam | `NetDll_XNetQosListen` | any360 |
| xam | xam | `NetDll_XNetQosLookup` | any360 |
| xam | xam | `NetDll_XNetQosRelease` | any360 |
| xam | xam | `NetDll_XNetQosServiceLookup` | any360 |
| xam | xam | `NetDll_XNetRandom` | any360 |
| xam | xam | `NetDll_XNetRegisterKey` | stub |
| xam | xam | `NetDll_XNetServerToInAddr` | any360 |
| xam | xam | `NetDll_XNetStartup` | any360 |
| xam | xam | `NetDll_XNetUnregisterKey` | stub |
| xam | xam | `NetDll_XNetXnAddrToInAddr` | any360 |
| xam | xam | `NetDll_accept` | any360 |
| xam | xam | `NetDll_bind` | any360 |
| xam | xam | `NetDll_closesocket` | any360 |
| xam | xam | `NetDll_connect` | any360 |
| xam | xam | `NetDll_getpeername` | any360 |
| xam | xam | `NetDll_getsockname` | any360 |
| xam | xam | `NetDll_getsockopt` | any360 |
| xam | xam | `NetDll_inet_addr` | any360 |
| xam | xam | `NetDll_ioctlsocket` | any360 |
| xam | xam | `NetDll_listen` | any360 |
| xam | xam | `NetDll_recv` | any360 |
| xam | xam | `NetDll_recvfrom` | any360 |
| xam | xam | `NetDll_select` | any360 |
| xam | xam | `NetDll_send` | any360 |
| xam | xam | `NetDll_sendto` | any360 |
| xam | xam | `NetDll_setsockopt` | any360 |
| xam | xam | `NetDll_shutdown` | any360 |
| xam | xam | `NetDll_socket` | any360 |
| xam | xam | `XMsgCancelIORequest` | any360 |
| xam | xam | `XMsgInProcessCall` | any360 |
| xam | xam | `XMsgStartIORequest` | any360 |
| xam | xam | `XMsgStartIORequestEx` | any360 |
| xam | xam | `XNetLogonGetMachineID` | any360 |
| xam | xam | `XNetLogonGetTitleID` | any360 |
| xam | xam | `XNotifyGetNext` | any360 |
| xam | xam | `XNotifyPositionUI` | any360 |
| xam | xam | `XamContentClose` | any360 |
| xam | xam | `XamContentCreateEnumerator` | any360 |
| xam | xam | `XamContentCreateEx` | any360 |
| xam | xam | `XamContentDelete` | any360 |
| xam | xam | `XamContentFlush` | any360 |
| xam | xam | `XamContentGetCreator` | any360 |
| xam | xam | `XamContentGetDeviceData` | any360 |
| xam | xam | `XamContentGetDeviceState` | any360 |
| xam | xam | `XamCreateEnumeratorHandle` | any360 |
| xam | xam | `XamEnumerate` | any360 |
| xam | xam | `XamGetPrivateEnumStructureFromHandle` | any360 |
| xam | xam | `XamLoaderGetLaunchData` | any360 |
| xam | xam | `XamLoaderGetLaunchDataSize` | any360 |
| xam | xam | `XamLoaderLaunchTitle` | any360 |
| xam | xam | `XamLoaderTerminateTitle` | any360 |
| xam | xam | `XamNotifyCreateListener` | any360 |
| xam | xam | `XamSessionCreateHandle` | any360 |
| xam | xam | `XamSessionRefObjByHandle` | any360 |
| xam | xam | `XamShowAchievementsUI` | any360 |
| xam | xam | `XamShowDeviceSelectorUI` | any360 |
| xam | xam | `XamShowDirtyDiscErrorUI` | any360 |
| xam | xam | `XamShowFriendRequestUI` | any360 |
| xam | xam | `XamShowFriendsUI` | any360 |
| xam | xam | `XamShowGameInviteUI` | any360 |
| xam | xam | `XamShowGamerCardUIForXUID` | any360 |
| xam | xam | `XamShowKeyboardUI` | any360 |
| xam | xam | `XamShowMarketplaceUI` | any360 |
| xam | xam | `XamShowMessageBoxUIEx` | any360 |
| xam | xam | `XamShowMessageComposeUI` | any360 |
| xam | xam | `XamShowMessagesUI` | any360 |
| xam | xam | `XamShowPlayerReviewUI` | any360 |
| xam | xam | `XamShowPlayersUI` | any360 |
| xam | xam | `XamShowSigninUI` | any360 |
| xam | xam | `XamTaskCloseHandle` | any360 |
| xam | xam | `XamTaskSchedule` | any360 |
| xam | xam | `XamTaskShouldExit` | any360 |
| xam | xam | `XamUserAreUsersFriends` | any360 |
| xam | xam | `XamUserCheckPrivilege` | any360 |
| xam | xam | `XamUserCreateAchievementEnumerator` | any360 |
| xam | xam | `XamUserCreateStatsEnumerator` | any360 |
| xam | xam | `XamUserGetName` | any360 |
| xam | xam | `XamUserGetSigninInfo` | any360 |
| xam | xam | `XamUserGetSigninState` | any360 |
| xam | xam | `XamUserGetXUID` | any360 |
| xam | xam | `XamUserReadProfileSettings` | any360 |
| xam | xam | `XamUserWriteProfileSettings` | any360 |
| xam | xam | `XamWriteGamerTile` | any360 |
| xam | xboxkrnl | `XexCheckExecutablePrivilege` | any360 |
| xam | xboxkrnl | `XexGetModuleHandle` | any360 |
| xam | xboxkrnl | `XexGetModuleSection` | any360 |
| xam | xboxkrnl | `XexGetProcedureAddress` | any360 |
| input | xam | `XamInputGetCapabilities` | any360 |
| input | xam | `XamInputGetState` | any360 |
| input | xam | `XamInputSetState` | any360 |
| audio | xboxkrnl | `XAudioGetSpeakerConfig` | any360 |
| audio | xboxkrnl | `XAudioGetVoiceCategoryVolume` | any360 |
| audio | xboxkrnl | `XAudioGetVoiceCategoryVolumeChangeMask` | any360 |
| audio | xboxkrnl | `XAudioRegisterRenderDriverClient` | any360 |
| audio | xboxkrnl | `XAudioSubmitRenderDriverFrame` | any360 |
| audio | xboxkrnl | `XAudioUnregisterRenderDriverClient` | any360 |
| audio | xboxkrnl | `XMACreateContext` | any360 |
| audio | xboxkrnl | `XMAReleaseContext` | any360 |
| video | xboxkrnl | `VdCallGraphicsNotificationRoutines` | any360 |
| video | xboxkrnl | `VdEnableDisableClockGating` | unbound |
| video | xboxkrnl | `VdEnableRingBufferRPtrWriteBack` | any360 |
| video | xboxkrnl | `VdGetCurrentDisplayGamma` | unbound |
| video | xboxkrnl | `VdGetCurrentDisplayInformation` | unbound |
| video | xboxkrnl | `VdGetSystemCommandBuffer` | any360 |
| video | xboxkrnl | `VdInitializeEngines` | any360 |
| video | xboxkrnl | `VdInitializeRingBuffer` | any360 |
| video | xboxkrnl | `VdInitializeScalerCommandBuffer` | any360 |
| video | xboxkrnl | `VdIsHSIOTrainingSucceeded` | unbound |
| video | xboxkrnl | `VdPersistDisplay` | unbound |
| video | xboxkrnl | `VdQueryVideoFlags` | unbound |
| video | xboxkrnl | `VdQueryVideoMode` | unbound |
| video | xboxkrnl | `VdRetrainEDRAM` | unbound |
| video | xboxkrnl | `VdRetrainEDRAMWorker` | unbound |
| video | xboxkrnl | `VdSetDisplayMode` | unbound |
| video | xboxkrnl | `VdSetGraphicsInterruptCallback` | any360 |
| video | xboxkrnl | `VdSetSystemCommandBufferGpuIdentifierAddress` | any360 |
| video | xboxkrnl | `VdShutdownEngines` | any360 |
| video | xboxkrnl | `VdSwap` | any360 |
| video | xam | `XGetVideoMode` | unbound |

</details>

## Graphics

What `any360::gfx` handles of the Xbox 360 GPU (the same for every title; a title uses a part of it). In this title: by default (`--any360_gpu=false` for ReXGlue's GPU); the first level is playable through `any360::gfx`: its depth pre-pass, predicated tiling, shadow maps and HDR lighting drawn right.

| Family | Native | Not yet | Total |
|---|---|---|---|
| command processor | 43 | 0 | 43 |
| primitive types | 11 | 0 | 11 |
| render features | 55 | 0 | 55 |
| render target formats | 14 | 0 | 14 |
| shader ALU scalar | 50 | 0 | 50 |
| shader ALU vector | 30 | 0 | 30 |
| shader control flow | 16 | 0 | 16 |
| shader fetch | 9 | 0 | 9 |
| texture formats | 42 | 1 | 43 |
| vertex formats | 15 | 0 | 15 |

## Game code

Every function of the executable by module (named address ranges; the rest by 1 MB area until symbol recovery names them). **native**: rewritten: bound to C++. **verified**: checked against the original in the sandbox. **library**: SDK code, replaced as a unit by Any360. **middleware**: third-party engine code (physics, AI, video ...): kept or relinked, not rewritten. **recompiled**: recompiled PowerPC, still to rewrite.

| Module | Kind | Functions | Instructions | Native | Verified | Still recompiled | Native share |
|---|---|---|---|---|---|---|---|
| XDK D3DX and XGraphics (shader compiler) | library | 4,134 | 501,612 | 0 | 0 | 4,134 | 0% |
| PhysX (NVIDIA physics) | middleware | 4,831 | 462,575 | 0 | 0 | 4,831 | 0% |
| code 824xxxxx | game | 3,452 | 260,875 | 0 | 0 | 3,452 | 0% |
| code 825xxxxx | game | 3,842 | 259,962 | 0 | 0 | 3,842 | 0% |
| code 826xxxxx | game | 4,122 | 259,913 | 0 | 0 | 4,122 | 0% |
| code 823xxxxx | game | 4,236 | 259,859 | 0 | 0 | 4,236 | 0% |
| code 827xxxxx | game | 3,151 | 251,341 | 0 | 0 | 3,151 | 0% |
| code 829xxxxx | game | 8,454 | 228,343 | 0 | 0 | 8,454 | 0% |
| code 822xxxxx | game | 3,816 | 210,738 | 0 | 0 | 3,816 | 0% |
| code 828xxxxx | game | 5,234 | 206,296 | 0 | 0 | 5,234 | 0% |
| code 82Axxxxx | game | 1,545 | 106,729 | 0 | 0 | 1,545 | 0% |
| code 82Exxxxx | game | 4,563 | 81,438 | 0 | 0 | 4,563 | 0% |
| XDK D3D runtime | library | 538 | 34,277 | 39 | 0 | 499 | 7.2% |
| code 82Dxxxxx | game | 142 | 31,471 | 0 | 0 | 142 | 0% |
| C runtime (CRT) | library | 389 | 21,853 | 15 | 0 | 374 | 3.9% |
| XDK Xbox Live and voice (XOnline, XHV) | library | 333 | 20,808 | 0 | 0 | 333 | 0% |
| XDK audio (XAudio, XMA) | library | 331 | 19,221 | 2 | 0 | 329 | 0.6% |
| code 82Bxxxxx | game | 271 | 16,839 | 0 | 0 | 271 | 0% |
| Bink video | middleware | 107 | 15,305 | 0 | 0 | 107 | 0% |
| XAPI (Win32 layer over the kernel and XAM) | library | 195 | 8,410 | 2 | 0 | 193 | 1.0% |
| libpng 1.0.5 and zlib 1.1.4 | library | 84 | 6,713 | 0 | 0 | 84 | 0% |
| zlib 1.2.3 | library | 34 | 6,635 | 0 | 0 | 34 | 0% |
| zlib 1.1.x | library | 28 | 4,963 | 0 | 0 | 28 | 0% |

<details><summary>The 58 rewritten functions</summary>

| Address | Module | Instructions | Handler | File |
|---|---|---|---|---|
| `827FEAE0` | XDK D3D runtime | 29 | `ResourceAddRefOrOriginal` | xdk_natives.cpp |
| `827FEB58` | XDK D3D runtime | 32 | `ResourceReleaseOrOriginal` | xdk_natives.cpp |
| `827FEC40` | XDK D3D runtime | 35 | `D3dState` | xdk_natives.cpp |
| `827FF5D0` | XDK D3D runtime | 45 | `D3dGpuWaitStep` | xdk_natives.cpp |
| `82800338` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82800368` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82800398` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `828003D0` | XDK D3D runtime | 32 | `D3dState` | xdk_natives.cpp |
| `82800760` | XDK D3D runtime | 33 | `D3dState` | xdk_natives.cpp |
| `82800858` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82800AA0` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82800AD0` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `82800B48` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `82800B80` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82800BB0` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `82800BE8` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `82800C20` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82800C50` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82800C80` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `82800CB8` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `82800CF0` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82800FB8` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82801210` | XDK D3D runtime | 8 | `D3dState` | xdk_natives.cpp |
| `82801320` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82801570` | XDK D3D runtime | 16 | `D3dState` | xdk_natives.cpp |
| `82801900` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82801930` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82801958` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82801988` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82801B10` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82801B40` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82801B70` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82801BA0` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `82804DD0` | XDK D3D runtime | 18 | `D3dState` | xdk_natives.cpp |
| `82806CE8` | XDK D3D runtime | 33 | `D3dBufferAppend` | xdk_natives.cpp |
| `828106A0` | XDK D3D runtime | 38 | `D3dState` | xdk_natives.cpp |
| `82810C50` | XDK D3D runtime | 38 | `D3dState` | xdk_natives.cpp |
| `82815D78` | XDK D3D runtime | 48 | `D3dDirtyWords` | xdk_natives.cpp |
| `82816A00` | XDK D3D runtime | 80 | `LinkShadersOrOriginal` | xdk_natives.cpp |
| `82824990` | XDK audio (XAudio, XMA) | 223 | `ANY360_XDK_BIND_XAUDIO_MIX` | xdk_natives.cpp |
| `82826620` | XDK audio (XAudio, XMA) | 1501 | `ANY360_XDK_BIND_XAUDIO_I3DL2` | xdk_natives.cpp |
| `829E3C48` | C runtime (CRT) | 42 | `CrtCopyForward` | xdk_natives.cpp |
| `829E3F18` | C runtime (CRT) | 8 | `CrtWcscpy` | xdk_natives.cpp |
| `829E3F38` | C runtime (CRT) | 9 | `CrtWcslen` | xdk_natives.cpp |
| `829E55B0` | C runtime (CRT) | 40 | `CrtMemset` | xdk_natives.cpp |
| `829E5DD0` | C runtime (CRT) | 17 | `CrtWcscmp` | xdk_natives.cpp |
| `829E6738` | C runtime (CRT) | 23 | `CrtStrncpy` | xdk_natives.cpp |
| `829E7000` | C runtime (CRT) | 31 | `CrtStrstr` | xdk_natives.cpp |
| `829E7E60` | C runtime (CRT) | 19 | `CrtStrncmp` | xdk_natives.cpp |
| `829E8940` | C runtime (CRT) | 23 | `CrtWcsncpy` | xdk_natives.cpp |
| `829E8DB8` | C runtime (CRT) | 8 | `CrtFinite` | xdk_natives.cpp |
| `829E8DD8` | C runtime (CRT) | 17 | `CrtIsnan` | xdk_natives.cpp |
| `829E9650` | C runtime (CRT) | 21 | `CrtStricmp` | xdk_natives.cpp |
| `829EE070` | C runtime (CRT) | 6 | `CrtGetExp` | xdk_natives.cpp |
| `829F40C0` | C runtime (CRT) | 22 | `CrtStrrchr` | xdk_natives.cpp |
| `829F4F48` | C runtime (CRT) | 18 | `CrtMbtowc` | xdk_natives.cpp |
| `82A01278` | XAPI (Win32 layer over the kernel and XAM) | 6 | `XapiSetLastError` | xdk_natives.cpp |
| `82A012C8` | XAPI (Win32 layer over the kernel and XAM) | 8 | `XapiGetLastError` | xdk_natives.cpp |

</details>

## Host

Any360's own steps towards hosting a title without ReXGlue's runtime ([Any360 README](https://github.com/GaetanVigner/Any360#state)).

| Step | What | State |
|---|---|---|
| 9 | no call reaching the runtime: every path, the raw hard drive devices, the profile defaults on `any360::sys` | done (Crackdown; the host stays ReXGlue's until step 13) |
| 10 | a second title (The Simpsons Game) on the full system binding | done (all groups, levels, saves, sound, gamepad) |
| 11 | third and fourth titles (Test Drive Unlimited, Sonic 06) | partial: Test Drive Unlimited boots to its title screen with all eight groups on `any360::sys` and no call reaching the runtime; gameplay, saves and sound not checked yet; Sonic 06 not started |
| 12 | paths no title took yet: `XMA*` decoding, STFS packages, several users, guide UIs, Live offline, xbdm | partial: 850 of 2,914 exports native with scenario tests; the reference stubs sorted ([docs/SYS_STUBS.md](https://github.com/GaetanVigner/Any360/blob/main/docs/SYS_STUBS.md)): none left to implement, all 114 Xenia stubs too answered natively (avatars, media, profile and user, content, information, Kinect, settings and others, guide screens, modules, input, network and notifications, the SMC and the last ones) (2 object and module calls, 10 content, network, callback and thread look-up calls, 9 language, memory, Xapi, IPTV and LZX decompression calls, 24 cryptography and key calls, 14 Win32 forms, 19 XAM information calls, 11 kernel calls, 16 guide and Kinect calls and 17 profile calls done), 255 debug only, 1,799 never seen |
| 13 | Any360's own host: XEX loader, address space, threads, guest dispatch, MMIO, devices | not started |
| 14 | the platform layer: window, input, audio, presenter on Windows and Linux (Steam Deck) | partial: SDL3 audio output only |
| 15 | graphics through `any360::gfx` only, no `rexgpu-xenos` | partial: three titles draw through `any360::gfx`, the GPU session's plan in [docs/GFX.md](https://github.com/GaetanVigner/Any360/blob/main/docs/GFX.md) |
| 16 | porting a new title: a converter served from GitHub (as AnyPS5) and built into the cross-platform launcher, from a XEX to a running build with no title-specific code in Any360 | not started |
