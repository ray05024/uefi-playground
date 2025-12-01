#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/UefiLib.h>
#include <Library/DebugLib.h>

#include <MyConfigProtocol.h>

STATIC UINTN mCurrentValue = 42;   // Driver 內部變數（可讓 APP 讀寫）

EFI_STATUS
EFIAPI
MyGetValue(
    IN MY_CONFIG_PROTOCOL *This,
    OUT UINTN *Value
    )
{
    *Value = mCurrentValue;
    return EFI_SUCCESS;
}

EFI_STATUS
EFIAPI
MySetValue(
    IN MY_CONFIG_PROTOCOL *This,
    IN UINTN Value
    )
{
    mCurrentValue = Value;
    return EFI_SUCCESS;
}

STATIC MY_CONFIG_PROTOCOL mMyConfigProtocol = {
    MyGetValue,
    MySetValue
};

EFI_STATUS
EFIAPI
MySimpleDriverEntry(
    IN EFI_HANDLE        ImageHandle,
    IN EFI_SYSTEM_TABLE  *SystemTable
    )
{
    EFI_STATUS Status;

    Status = gBS->InstallProtocolInterface(
        &ImageHandle,
        &gMyConfigProtocolGuid,
        EFI_NATIVE_INTERFACE,
        &mMyConfigProtocol
    );

    if (!EFI_ERROR(Status)) {
        DEBUG((EFI_D_INFO, "MySimpleDriver: Protocol installed!\n"));
    } else {
        DEBUG((EFI_D_ERROR, "MySimpleDriver: Failed: %r\n", Status));
    }

    return Status;
}

