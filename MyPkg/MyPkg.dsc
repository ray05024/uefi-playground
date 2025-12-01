[Defines]
  PLATFORM_NAME           = MyPkg
  PLATFORM_GUID           = 87654321-4321-4321-4321-abcdefabcdef
  PLATFORM_VERSION        = 0.1
  DSC_SPECIFICATION       = 0x00010017
  OUTPUT_DIRECTORY        = Build/MyPkg
  SUPPORTED_ARCHITECTURES = X64
  BUILD_TARGETS           = DEBUG|RELEASE
  SKUID_IDENTIFIER        = DEFAULT

[LibraryClasses.common]
  UefiApplicationEntryPoint|MdePkg/Library/UefiApplicationEntryPoint/UefiApplicationEntryPoint.inf
  UefiLib                  |MdePkg/Library/UefiLib/UefiLib.inf
  UefiBootServicesTableLib |MdePkg/Library/UefiBootServicesTableLib/UefiBootServicesTableLib.inf
  UefiRuntimeServicesTableLib | MdePkg/Library/UefiRuntimeServicesTableLib/UefiRuntimeServicesTableLib.inf
  PrintLib                 |MdePkg/Library/BasePrintLib/BasePrintLib.inf
  BaseLib                  |MdePkg/Library/BaseLib/BaseLib.inf
  BaseMemoryLib            |MdePkg/Library/BaseMemoryLib/BaseMemoryLib.inf  
  MemoryAllocationLib      |MdePkg/Library/UefiMemoryAllocationLib/UefiMemoryAllocationLib.inf
  DevicePathLib            |MdePkg/Library/UefiDevicePathLib/UefiDevicePathLib.inf
  DebugLib                 |MdePkg/Library/BaseDebugLibNull/BaseDebugLibNull.inf
  PcdLib                   |MdePkg/Library/BasePcdLibNull/BasePcdLibNull.inf
  RegisterFilterLib | MdePkg/Library/RegisterFilterLibNull/RegisterFilterLibNull.inf
  StackCheckLib            | MdePkg/Library/StackCheckLib/StackCheckLib.inf
  StackCheckFailureHookLib | MdePkg/Library/StackCheckFailureHookLibNull/StackCheckFailureHookLibNull.inf
  UefiDriverEntryPoint | MdePkg/Library/UefiDriverEntryPoint/UefiDriverEntryPoint.inf
  MyConfigProtocolGuidLib|MyPkg/Guid/MyConfigProtocolGuid.inf

[Packages]
  MdePkg/MdePkg.dec
  MdeModulePkg/MdeModulePkg.dec
  MyPkg/MyPkg.dec

[Components]
  MyPkg/Application/MyApp.inf
  MyPkg/Driver/MySimpleDriver.inf
