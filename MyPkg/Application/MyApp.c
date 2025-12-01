#include <Uefi.h>
#include <Library/UefiLib.h>
#include <Library/PrintLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DevicePathLib.h>
#include <Protocol/LoadedImage.h>
#include <MyConfigProtocol.h>

VOID WaitKey() {
    EFI_INPUT_KEY Key;
    Print(L"\nPress any key to continue...\n");
    gBS->WaitForEvent(1, &gST->ConIn->WaitForKey, NULL);
    gST->ConIn->ReadKeyStroke(gST->ConIn, &Key);
}

VOID DrawMenu() {
    gST->ConOut->ClearScreen(gST->ConOut);

    Print(L"========================================\n");
    Print(L"         My UEFI Demo Application       \n");
    Print(L"========================================\n\n");

    Print(L" Select an option:\n\n");
    Print(L"   1. Show System Info\n");
    Print(L"   2. Show Memory Map\n");
    Print(L"   3. Reboot System\n");
    Print(L"   4. Test Custom Protocol\n");
    Print(L"   0. Exit to Shell\n\n");

    Print(L"----------------------------------------\n");
    Print(L" Enter choice: ");
}

//
// ========== System Info ===========
//
VOID ShowSystemInfo(IN EFI_HANDLE ImageHandle) {
    gST->ConOut->ClearScreen(gST->ConOut);

    Print(L"==== System Information ====\n\n");

    // Firmware Info
    Print(L"Firmware Vendor   : %s\n", gST->FirmwareVendor);
    Print(L"Firmware Revision : %d\n\n", gST->FirmwareRevision);

    // UEFI Spec Version
    UINT32 Ver = gST->Hdr.Revision;
    Print(L"UEFI Version      : %d.%02d\n\n", Ver >> 16, Ver & 0xFFFF);

    // Loaded Image protocol
    EFI_LOADED_IMAGE_PROTOCOL *LoadedImage;
    EFI_STATUS Status = gBS->HandleProtocol(
        ImageHandle,
        &gEfiLoadedImageProtocolGuid,
        (VOID**)&LoadedImage
    );

    if (!EFI_ERROR(Status)) {
        Print(L"Image Base        : 0x%lx\n", LoadedImage->ImageBase);
        Print(L"Image Size        : %lu bytes\n", LoadedImage->ImageSize);
        Print(L"Device Path       : %p\n\n", LoadedImage->FilePath);
    } else {
        Print(L"LoadedImageProtocol not available.\n\n");
    }

    // System Table pointers
    Print(L"System Table      : 0x%lx\n", gST);
    Print(L"Boot Services     : 0x%lx\n", gBS);
    Print(L"Runtime Services  : 0x%lx\n", gRT);

    WaitKey();
}

//
// ======== Memory Map ========
//
VOID ShowMemoryMap() {
    gST->ConOut->ClearScreen(gST->ConOut);
    Print(L"==== UEFI Memory Map ====\n\n");

    EFI_STATUS Status;
    EFI_MEMORY_DESCRIPTOR *MemMap = NULL;
    UINTN MemMapSize = 0, MapKey = 0, DescriptorSize = 0;
    UINT32 DescriptorVersion = 0;

    // First call to get required size
    Status = gBS->GetMemoryMap(&MemMapSize, MemMap, &MapKey, &DescriptorSize, &DescriptorVersion);
    if (Status != EFI_BUFFER_TOO_SMALL) {
        Print(L"GetMemoryMap failed: %r\n", Status);
        WaitKey();
        return;
    }

    MemMapSize += DescriptorSize * 4;

    Status = gBS->AllocatePool(EfiLoaderData, MemMapSize, (VOID**)&MemMap);
    if (EFI_ERROR(Status)) {
        Print(L"AllocatePool failed: %r\n", Status);
        WaitKey();
        return;
    }

    Status = gBS->GetMemoryMap(&MemMapSize, MemMap, &MapKey, &DescriptorSize, &DescriptorVersion);
    if (EFI_ERROR(Status)) {
        Print(L"GetMemoryMap failed: %r\n", Status);
        gBS->FreePool(MemMap);
        WaitKey();
        return;
    }

    Print(L"Type | PhysicalStart | Pages | Attributes\n");
    Print(L"-------------------------------------------\n");

    UINTN EntryCount = MemMapSize / DescriptorSize;
    EFI_MEMORY_DESCRIPTOR *Entry = MemMap;

    for (UINTN i = 0; i < EntryCount; i++) {
        Print(L"%4d | %012lx | %5lu | %lx\n",
              Entry->Type,
              Entry->PhysicalStart,
              Entry->NumberOfPages,
              Entry->Attribute);

        Entry = (EFI_MEMORY_DESCRIPTOR*)((UINT8*)Entry + DescriptorSize);
    }

    gBS->FreePool(MemMap);

    Print(L"\n==== End of Memory Map ====\n");
    WaitKey();
}

// Protocol
VOID TestCustomProtocol(VOID)
{
    EFI_STATUS Status;
    MY_CONFIG_PROTOCOL *Cfg;
    UINTN Value;

    Status = gBS->LocateProtocol(&gMyConfigProtocolGuid, NULL, (VOID**)&Cfg);

    if (EFI_ERROR(Status)) {
        Print(L"Cannot locate MY_CONFIG_PROTOCOL: %r\n", Status);
        WaitKey();
        return;
    }

    // Get current value
    Cfg->GetValue(Cfg, &Value);
    Print(L"[MyConfigProtocol] Current Value = %u\n", Value);

    // increment
    Cfg->SetValue(Cfg, Value + 1);

    // read again
    Cfg->GetValue(Cfg, &Value);
    Print(L"[MyConfigProtocol] New Value = %u\n", Value);

    WaitKey();
}


EFI_STATUS EFIAPI UefiMain(IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE *SystemTable) {
    EFI_STATUS Status;
    EFI_INPUT_KEY Key;

    while (TRUE) {
        DrawMenu();

        Status = gST->ConIn->ReadKeyStroke(gST->ConIn, &Key);
        if (Status == EFI_NOT_READY) {
            gBS->WaitForEvent(1, &gST->ConIn->WaitForKey, NULL);
            gST->ConIn->ReadKeyStroke(gST->ConIn, &Key);
        }

        switch (Key.UnicodeChar) {
            case L'1':
                ShowSystemInfo(ImageHandle);
                break;

            case L'2':
                ShowMemoryMap();
                break;

            case L'3':
                gST->ConOut->ClearScreen(gST->ConOut);
                Print(L"Rebooting...\n");
                gRT->ResetSystem(EfiResetCold, EFI_SUCCESS, 0, NULL);
                break;

    	    case L'4':
    		TestCustomProtocol();
    		break;		
	    
	    case L'0':
                Print(L"Exiting MyApp...\n");
                return EFI_SUCCESS;

            default:
                Print(L"Invalid option: %c\n", Key.UnicodeChar);
                WaitKey();
                break;
        }
    }

    return EFI_SUCCESS;
}

