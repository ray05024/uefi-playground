# MyPkg – UEFI Demo Project (Application + DXE Driver + Custom Protocol)

This project is a complete UEFI development sandbox using **EDK2**, including:

- A UEFI Application (`MyApp`)
- A DXE Driver (`MySimpleDriver`)
- A custom protocol (`MY_CONFIG_PROTOCOL`)
- A GUID module (`MyConfigProtocolGuid`)
- QEMU boot setup for testing

This project demonstrates how a DXE driver publishes a protocol, and how a UEFI
application locates and uses that protocol.

---

## 🛠️ Build Environment
```
cd ~/uefi-playground/edk2
source edksetup.sh BaseTools
export PACKAGES_PATH=$PWD:$(dirname $PWD)
build -a X64 -t GCC5 -p MyPkg/MyPkg.dsc
```

# 📦 UEFI Application and DXE Driver Packaging & QEMU Execution Guide

This guide outlines the steps to copy your compiled UEFI application and DXE driver into a FAT disk image (`fat.img`) and run them using the QEMU emulator with OVMF firmware.

## 📂 Copy Files to `FAT.img`

After a successful build, you must copy the generated UEFI Application (`.efi`) and DXE Driver (`.efi`) into your `fat.img` disk image.

### **Files to Copy**

1.  **UEFI Application**
    ```
    Build/MyPkg/DEBUG_GCC5/X64/MyApp.efi
    ```
2.  **DXE Driver**
    ```
    Build/MyPkg/DEBUG_GCC5/X64/MySimpleDriver.efi
    ```

### **Execution Commands**

Use the `mcopy` utility to copy the files to the root directory of the FAT image.

```bash
mcopy -i fat.img ~/uefi-playground/edk2/Build/MyPkg/DEBUG_GCC5/X64/MyApp.efi ::/MyApp.efi
mcopy -i fat.img ~/uefi-playground/edk2/Build/MyPkg/DEBUG_GCC5/X64/MySimpleDriver.efi ::/MySimpleDriver.efi
mcopy -i fat.img shellx64.efi ::/EFI/BOOT/BOOTX64.EFI
```

## **▶️ Run with QEMU**
```
qemu-system-x86_64 \
  -drive if=pflash,format=raw,unit=0,readonly=on,file=/usr/share/OVMF/OVMF_CODE_4M.fd \
  -drive if=pflash,format=raw,unit=1,file=OVMF_VARS.fd \
  -drive file=fat.img,media=disk,format=raw \
  -serial mon:stdio
```

## **🧪 Running the Demo**
```
fs0:
load MySimpleDriver.efi
MyApp.efi
```
