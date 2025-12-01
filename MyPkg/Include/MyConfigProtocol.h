#ifndef _MY_CONFIG_PROTOCOL_H_
#define _MY_CONFIG_PROTOCOL_H_

#include <Uefi.h>

#define MY_CONFIG_PROTOCOL_GUID \
  { 0x12345678, 0x9abc, 0xdef0, {0x11, 0x22, 0x33, 0x44, 0xaa, 0xbb, 0xcc, 0xdd }}

typedef struct _MY_CONFIG_PROTOCOL MY_CONFIG_PROTOCOL;

typedef EFI_STATUS (EFIAPI *MY_GET_VALUE)(
    IN  MY_CONFIG_PROTOCOL *This,
    OUT UINTN *Value
);

typedef EFI_STATUS (EFIAPI *MY_SET_VALUE)(
    IN  MY_CONFIG_PROTOCOL *This,
    IN  UINTN Value
);

struct _MY_CONFIG_PROTOCOL {
    MY_GET_VALUE GetValue;
    MY_SET_VALUE SetValue;
};

extern EFI_GUID gMyConfigProtocolGuid;

#endif

