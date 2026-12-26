#pragma once
#include <uefi.h>

typedef struct audio audio_t;

#define EFI_AUDIO_IO_PROTOCOL_GUID {0x22266891, 0x2032, 0x4bae, {0xb7,0xb5,0x43,0x74,0xe7,0x32,0x09,0x49}}

extern const uint8_t embedded_audiodxe[];
extern const size_t embedded_audiodxe_size;

extern const uint8_t embedded_audio[];
extern const size_t embedded_audio_size;

extern audio_t *audio;  

typedef efi_status_t (EFIAPI *locate_t)(int, efi_guid_t *, void *, uintn_t *, efi_handle_t **);
typedef efi_status_t (EFIAPI *connect_t)(efi_handle_t, efi_handle_t *, void *, uint8_t);
typedef struct audio audio_t;
struct audio {
  uintn_t Revision;
  void *GetOutputs, *RawGainToDecibels;
  efi_status_t (EFIAPI *SetupPlayback)(audio_t *, uint64_t, int8_t, int, int, uint8_t, uintn_t);
  efi_status_t (EFIAPI *StartPlayback)(audio_t *, void *, uintn_t, uintn_t);
  efi_status_t (EFIAPI *StartPlaybackAsync)(audio_t *, void *, uintn_t, uintn_t, void *, void *);
  efi_status_t (EFIAPI *StopPlayback)(audio_t *);
};

extern void efih_cls(void);
extern void efih_test(void);
extern void efih_init(void);
extern efi_status_t efih_audio_load(void);
extern void efih_color(int color);
extern void efih_cls_line(void);
extern efi_status_t efih_audio_init(void);
extern void efih_status_print(efi_status_t status);
extern void efih_audio_test(void);
extern efi_status_t efih_audio_pcm(const void *data, size_t len);
extern void efih_christmas_tree(void);