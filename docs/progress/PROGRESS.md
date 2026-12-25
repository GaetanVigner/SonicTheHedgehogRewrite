# Sonic the Hedgehog (2006): rewrite progress

Generated on 2026-12-25 by [Any360](https://github.com/GaetanVigner/Any360)'s `tools/title_progress.py`. Built and tested with Any360 0.1.1391 (20f18942). What is still missing, step by step: [ROADMAP.md](ROADMAP.md). Every function: [functions.csv](functions.csv). Counts: [progress.json](progress.json).

![Progress](progress.svg)

## Where it stands

| Axis | Done | Of | Share | Notes |
|---|---|---|---|---|
| System calls on `any360::sys` | 145 | 156 | 93% | all eight groups, by default (`--any360_sys_groups=none` for ReXGlue's kernel) |
| Graphics on `any360::gfx` (GPU features Any360 handles) | 285 | 286 | 100% | by default (`--any360_gpu=false` for ReXGlue's GPU) |
| Host (XEX loader, address space, threads, window, input, audio output) | 0 | 2 | 0% | ReXGlue's host runs the title; Any360 steps 13 and 14 |
| Game functions rewritten in C++ | 0 | 26,155 | 0% | 0 more verified against the original in the sandbox |
| Library functions (SDK, middleware) replaced | 74 | 5,958 | 1.2% | replaced as units, not decompiled |
| Middleware functions (third-party physics, AI, scripting, video) | - | 4,742 | - | kept recompiled or relinked from the vendor's library, not rewritten |
| Instructions of rewritten functions | 4,650 | 2,515,907 | 0.2% | PowerPC instructions of the original |

## System calls

The 156 kernel and XAM functions the title imports, by the group a title switches to `any360::sys` at once. **any360**: on any360::sys in this title. **opt-in**: bound to any360::sys behind a flag that is off by default: ReXGlue's runtime answers it. **ready**: native in Any360, its binding not in this title yet. **unbound**: native in Any360, bound by nothing yet: ReXGlue's runtime answers it. **runtime**: ReXGlue's runtime, not in Any360. **stub**: a stub in every runtime. **missing**: provided by nothing.

| Group | any360 | opt-in | ready | unbound | runtime | stub | missing | Total |
|---|---|---|---|---|---|---|---|---|
| stateless | 27 | 0 | 0 | 0 | 0 | 0 | 0 | 27 |
| files | 14 | 0 | 0 | 0 | 0 | 0 | 0 | 14 |
| objects | 15 | 0 | 0 | 0 | 0 | 0 | 0 | 15 |
| threads | 30 | 0 | 0 | 0 | 0 | 0 | 0 | 30 |
| memory | 11 | 0 | 0 | 0 | 0 | 0 | 0 | 11 |
| xam | 29 | 0 | 0 | 0 | 0 | 0 | 0 | 29 |
| input | 2 | 0 | 0 | 0 | 0 | 0 | 0 | 2 |
| audio | 7 | 0 | 0 | 0 | 0 | 0 | 0 | 7 |
| video | 10 | 0 | 0 | 11 | 0 | 0 | 0 | 21 |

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
| stateless | xam | `XGetAVPack` | any360 |
| stateless | xam | `XGetGameRegion` | any360 |
| stateless | xam | `XGetLanguage` | any360 |
| stateless | xam | `XamGetExecutionId` | any360 |
| stateless | xam | `XamGetSystemVersion` | any360 |
| stateless | xboxkrnl | `__C_specific_handler` | any360 |
| stateless | xboxkrnl | `_vsnprintf` | any360 |
| stateless | xboxkrnl | `sprintf` | any360 |
| files | xboxkrnl | `FscGetCacheElementCount` | any360 |
| files | xboxkrnl | `FscSetCacheElementCount` | any360 |
| files | xboxkrnl | `NtCreateFile` | any360 |
| files | xboxkrnl | `NtFlushBuffersFile` | any360 |
| files | xboxkrnl | `NtOpenFile` | any360 |
| files | xboxkrnl | `NtQueryDirectoryFile` | any360 |
| files | xboxkrnl | `NtQueryFullAttributesFile` | any360 |
| files | xboxkrnl | `NtQueryInformationFile` | any360 |
| files | xboxkrnl | `NtQueryVolumeInformationFile` | any360 |
| files | xboxkrnl | `NtReadFile` | any360 |
| files | xboxkrnl | `NtSetInformationFile` | any360 |
| files | xboxkrnl | `NtWriteFile` | any360 |
| files | xboxkrnl | `ObCreateSymbolicLink` | any360 |
| files | xboxkrnl | `ObDeleteSymbolicLink` | any360 |
| objects | xboxkrnl | `KeInitializeSemaphore` | any360 |
| objects | xboxkrnl | `KeReleaseSemaphore` | any360 |
| objects | xboxkrnl | `KeResetEvent` | any360 |
| objects | xboxkrnl | `KeSetEvent` | any360 |
| objects | xboxkrnl | `KeWaitForMultipleObjects` | any360 |
| objects | xboxkrnl | `KeWaitForSingleObject` | any360 |
| objects | xboxkrnl | `NtClose` | any360 |
| objects | xboxkrnl | `NtCreateEvent` | any360 |
| objects | xboxkrnl | `NtCreateSemaphore` | any360 |
| objects | xboxkrnl | `NtDuplicateObject` | any360 |
| objects | xboxkrnl | `NtReleaseSemaphore` | any360 |
| objects | xboxkrnl | `NtSetEvent` | any360 |
| objects | xboxkrnl | `NtWaitForSingleObjectEx` | any360 |
| objects | xboxkrnl | `ObDereferenceObject` | any360 |
| objects | xboxkrnl | `ObReferenceObjectByHandle` | any360 |
| threads | xboxkrnl | `ExCreateThread` | any360 |
| threads | xboxkrnl | `ExTerminateThread` | any360 |
| threads | xboxkrnl | `HalReturnToFirmware` | any360 |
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
| threads | xboxkrnl | `RtlInitializeCriticalSectionAndSpinCount` | any360 |
| threads | xboxkrnl | `RtlLeaveCriticalSection` | any360 |
| threads | xboxkrnl | `RtlTryEnterCriticalSection` | any360 |
| memory | xboxkrnl | `KeLockL2` | any360 |
| memory | xboxkrnl | `KeUnlockL2` | any360 |
| memory | xboxkrnl | `MmAllocatePhysicalMemoryEx` | any360 |
| memory | xboxkrnl | `MmFreePhysicalMemory` | any360 |
| memory | xboxkrnl | `MmGetPhysicalAddress` | any360 |
| memory | xboxkrnl | `MmQueryAddressProtect` | any360 |
| memory | xboxkrnl | `NtAllocateVirtualMemory` | any360 |
| memory | xboxkrnl | `NtFreeVirtualMemory` | any360 |
| memory | xboxkrnl | `NtQueryVirtualMemory` | any360 |
| memory | xboxkrnl | `RtlFreeAnsiString` | any360 |
| memory | xboxkrnl | `RtlUnicodeStringToAnsiString` | any360 |
| xam | xboxkrnl | `ExRegisterTitleTerminateNotification` | any360 |
| xam | xam | `NetDll_WSACleanup` | any360 |
| xam | xam | `NetDll_WSAStartup` | any360 |
| xam | xam | `XMsgInProcessCall` | any360 |
| xam | xam | `XMsgStartIORequest` | any360 |
| xam | xam | `XMsgStartIORequestEx` | any360 |
| xam | xam | `XNotifyGetNext` | any360 |
| xam | xam | `XamContentClose` | any360 |
| xam | xam | `XamContentCreateEnumerator` | any360 |
| xam | xam | `XamContentCreateEx` | any360 |
| xam | xam | `XamContentGetCreator` | any360 |
| xam | xam | `XamContentGetDeviceState` | any360 |
| xam | xam | `XamEnumerate` | any360 |
| xam | xam | `XamLoaderGetLaunchData` | any360 |
| xam | xam | `XamLoaderGetLaunchDataSize` | any360 |
| xam | xam | `XamLoaderLaunchTitle` | any360 |
| xam | xam | `XamLoaderSetLaunchData` | any360 |
| xam | xam | `XamLoaderTerminateTitle` | any360 |
| xam | xam | `XamNotifyCreateListener` | any360 |
| xam | xam | `XamShowDeviceSelectorUI` | any360 |
| xam | xam | `XamShowDirtyDiscErrorUI` | any360 |
| xam | xam | `XamShowMessageBoxUI` | any360 |
| xam | xam | `XamShowMessageBoxUIEx` | any360 |
| xam | xam | `XamShowSigninUI` | any360 |
| xam | xam | `XamUserGetSigninState` | any360 |
| xam | xam | `XamUserReadProfileSettings` | any360 |
| xam | xboxkrnl | `XexCheckExecutablePrivilege` | any360 |
| xam | xboxkrnl | `XexGetModuleHandle` | any360 |
| xam | xboxkrnl | `XexGetProcedureAddress` | any360 |
| input | xam | `XamInputGetCapabilities` | any360 |
| input | xam | `XamInputGetState` | any360 |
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

What `any360::gfx` handles of the Xbox 360 GPU (the same for every title; a title uses a part of it). In this title: by default (`--any360_gpu=false` for ReXGlue's GPU).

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
| XDK D3DX and XGraphics (shader compiler) | library | 4,179 | 477,244 | 2 | 0 | 4,177 | 0.05% |
| code 824xxxxx | game | 4,658 | 264,042 | 0 | 0 | 4,658 | 0% |
| code 823xxxxx | game | 3,826 | 259,320 | 0 | 0 | 3,826 | 0% |
| code 822xxxxx | game | 4,093 | 256,902 | 0 | 0 | 4,093 | 0% |
| code 827xxxxx | game | 1,169 | 200,465 | 0 | 0 | 1,169 | 0% |
| code 825xxxxx | game | 3,261 | 161,722 | 0 | 0 | 3,261 | 0% |
| code 821xxxxx | game | 3,366 | 161,474 | 0 | 0 | 3,366 | 0% |
| Havok Physics (3.x) | middleware | 2,147 | 158,423 | 0 | 0 | 2,147 | 0% |
| code 828xxxxx | game | 2,164 | 141,869 | 0 | 0 | 2,164 | 0% |
| code 826xxxxx | game | 2,559 | 124,188 | 0 | 0 | 2,559 | 0% |
| Kynapse (AI) (version not established) | middleware | 1,679 | 106,383 | 0 | 0 | 1,679 | 0% |
| code 82Axxxxx | game | 1,015 | 39,176 | 0 | 0 | 1,015 | 0% |
| XDK audio (XAudio, XMA) | library | 474 | 36,513 | 10 | 0 | 464 | 2.1% |
| C runtime (CRT) | library | 513 | 33,359 | 16 | 0 | 497 | 3.1% |
| XDK D3D runtime | library | 626 | 33,350 | 42 | 0 | 584 | 6.7% |
| CRI Audio 2.02.11, criHeap 0.84.01 and CRI Base 1.00.04 (CRIWARE) | middleware | 541 | 22,065 | 0 | 0 | 541 | 0% |
| Lua 5.0 | middleware | 375 | 17,799 | 0 | 0 | 375 | 0% |
| code 82Bxxxxx | game | 22 | 10,668 | 0 | 0 | 22 | 0% |
| XAPI (Win32 layer over the kernel and XAM) | library | 134 | 6,728 | 3 | 0 | 131 | 2.2% |
| zlib 1.2.3 | library | 8 | 2,690 | 0 | 0 | 8 | 0% |
| code 829xxxxx | game | 22 | 639 | 0 | 0 | 22 | 0% |
| library functions among the game code | library | 13 | 563 | 1 | 0 | 12 | 7.7% |
| XDK Xbox Live and voice (XOnline, XHV) | library | 11 | 325 | 0 | 0 | 11 | 0% |

<details><summary>The 74 rewritten functions</summary>

| Address | Module | Instructions | Handler | File |
|---|---|---|---|---|
| `82537D48` | XAPI (Win32 layer over the kernel and XAM) | 6 | `XapiSetLastError` | xdk_natives.cpp |
| `82537D98` | XAPI (Win32 layer over the kernel and XAM) | 8 | `XapiGetLastError` | xdk_natives.cpp |
| `82538C98` | XDK D3D runtime | 38 | `D3dState` | xdk_natives.cpp |
| `82538DD0` | XDK D3D runtime | 38 | `D3dState` | xdk_natives.cpp |
| `82538F78` | XDK D3D runtime | 71 | `D3dState` | xdk_natives.cpp |
| `8253AE08` | XDK D3D runtime | 35 | `D3dState` | xdk_natives.cpp |
| `8253B3C0` | XDK D3D runtime | 29 | `ResourceAddRefOrOriginal` | xdk_natives.cpp |
| `8253B438` | XDK D3D runtime | 32 | `ResourceReleaseOrOriginal` | xdk_natives.cpp |
| `8253E260` | XDK D3D runtime | 26 | `D3dState` | xdk_natives.cpp |
| `8253E798` | XDK D3D runtime | 37 | `D3dState` | xdk_natives.cpp |
| `8253F218` | XDK D3D runtime | 48 | `D3dDirtyWords` | xdk_natives.cpp |
| `8253F5B8` | XDK D3D runtime | 91 | `D3dDirtyConstants` | xdk_natives.cpp |
| `82541400` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82541430` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `825414A0` | XDK D3D runtime | 32 | `D3dState` | xdk_natives.cpp |
| `82541530` | XDK D3D runtime | 31 | `D3dState` | xdk_natives.cpp |
| `825415C0` | XDK D3D runtime | 31 | `D3dState` | xdk_natives.cpp |
| `82541650` | XDK D3D runtime | 31 | `D3dState` | xdk_natives.cpp |
| `825416E0` | XDK D3D runtime | 23 | `D3dState` | xdk_natives.cpp |
| `82541750` | XDK D3D runtime | 23 | `D3dState` | xdk_natives.cpp |
| `825417C0` | XDK D3D runtime | 23 | `D3dState` | xdk_natives.cpp |
| `82541830` | XDK D3D runtime | 33 | `D3dState` | xdk_natives.cpp |
| `82541930` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82541AC0` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82541BB8` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82541C68` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82541C98` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82541D48` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82541E90` | XDK D3D runtime | 41 | `D3dState` | xdk_natives.cpp |
| `82541F58` | XDK D3D runtime | 38 | `D3dState` | xdk_natives.cpp |
| `82542000` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `825425D0` | XDK D3D runtime | 16 | `D3dState` | xdk_natives.cpp |
| `825429C0` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82542A10` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82542A40` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82542B68` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82542B98` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82542BC8` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82542BF8` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `82543AC8` | XDK D3D runtime | 36 | `D3dState` | xdk_natives.cpp |
| `82543CF0` | XDK D3D runtime | 20 | `D3dState` | xdk_natives.cpp |
| `825455F0` | XDK D3D runtime | 33 | `D3dBufferAppend` | xdk_natives.cpp |
| `825466E8` | XDK D3D runtime | 75 | `D3dState` | xdk_natives.cpp |
| `82546818` | XDK D3D runtime | 64 | `D3dSetShaderConstants` | xdk_natives.cpp |
| `8255CF10` | XDK audio (XAudio, XMA) | 77 | `ANY360_XDK_BIND_XAUDIO_XMA_SUBMIT` | xdk_natives.cpp |
| `82562E70` | XDK audio (XAudio, XMA) | 1453 | `ANY360_XDK_BIND_XAUDIO_I3DL2` | xdk_natives.cpp |
| `82564590` | XDK audio (XAudio, XMA) | 80 | `ANY360_XDK_BIND_XAUDIO_I3DL2_PROCESS` | xdk_natives.cpp |
| `82565638` | XDK audio (XAudio, XMA) | 63 | `ANY360_XDK_BIND_XAUDIO_MIX_RAMP` | xdk_natives.cpp |
| `82565760` | XDK audio (XAudio, XMA) | 255 | `ANY360_XDK_BIND_XAUDIO_MIX` | xdk_natives.cpp |
| `82566A88` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `82566B58` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `82566BC0` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `82566C28` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `82566C90` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `826DF680` | C runtime (CRT) | 251 | `CrtMemcpy` | xdk_natives.cpp |
| `826DFBF0` | C runtime (CRT) | 105 | `CrtStrrchr` | xdk_natives.cpp |
| `826DFCE0` | C runtime (CRT) | 102 | `CrtStrncpy` | xdk_natives.cpp |
| `826E02A8` | C runtime (CRT) | 144 | `CrtAsin` | xdk_natives.cpp |
| `826E0460` | C runtime (CRT) | 117 | `CrtAtan2` | xdk_natives.cpp |
| `826E2100` | C runtime (CRT) | 9 | `CrtWcslen` | xdk_natives.cpp |
| `826E42E0` | C runtime (CRT) | 5 | `CrtTolower` | xdk_natives.cpp |
| `826E44B8` | C runtime (CRT) | 5 | `CrtToupper` | xdk_natives.cpp |
| `826E49D0` | C runtime (CRT) | 15 | `CrtStrchr` | xdk_natives.cpp |
| `826E54B8` | C runtime (CRT) | 19 | `CrtStrncat` | xdk_natives.cpp |
| `826E7CC8` | C runtime (CRT) | 10 | `CrtSetExp` | xdk_natives.cpp |
| `826E7CF0` | C runtime (CRT) | 6 | `CrtGetExp` | xdk_natives.cpp |
| `826E7D40` | C runtime (CRT) | 33 | `CrtSptype` | xdk_natives.cpp |
| `826F1330` | C runtime (CRT) | 8 | `CrtFinite` | xdk_natives.cpp |
| `826F1350` | C runtime (CRT) | 17 | `CrtIsnan` | xdk_natives.cpp |
| `826FC568` | XAPI (Win32 layer over the kernel and XAM) | 204 | `XMemCpy` | xdk_natives.cpp |
| `826FE5C0` | library functions among the game code | 23 | `D3dState` | xdk_natives.cpp |
| `82723230` | XDK D3DX and XGraphics (shader compiler) | 137 | `PngReadFilterRow` | xdk_natives.cpp |
| `8272F088` | XDK D3DX and XGraphics (shader compiler) | 245 | `ZlibInflateFast` | xdk_natives.cpp |
| `82914C78` | C runtime (CRT) | 23 | `CrtWcsncpy` | xdk_natives.cpp |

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
