#include "efih.h"

const uint8_t embedded_audiodxe[] = {
  #embed "AudioDxe.efi" // Originally created by Goldfish64 and maintained by Acidanthera, licensed under the BSD 3-Clause License.
};

const uint8_t embedded_audio[] = {
  #embed "audio.pcm"
};

const size_t embedded_audiodxe_size = sizeof embedded_audiodxe;
const size_t embedded_audio_size = sizeof embedded_audio;
audio_t *audio;  

void efih_cls(void) {
    ST->ConOut->ClearScreen(ST->ConOut);
    efih_color(EFI_WHITE | EFI_BACKGROUND_BLACK);
}

void efih_cls_line(void) {
  printf("\r");
  for (int i = 0; i < 79; i++) {
    printf(" ");
  }
  printf("\r");
}

void efih_color(int color) {
    ST->ConOut->SetAttribute(ST->ConOut, color);
}

void efih_test(void) {
    efih_cls();
    printf("Hello, world!\nPress any key to continue...\n");
    getchar();
    efih_cls();
} 

void efih_init(void) {
    BS->SetWatchdogTimer(0, 0, 0, NULL);
    efih_cls();
}

efi_status_t efih_audio_load(void) {
  efi_handle_t img, *h;
  uintn_t n;
  if (!EFI_ERROR(BS->LocateProtocol(&(efi_guid_t)EFI_AUDIO_IO_PROTOCOL_GUID, NULL, (void **)&audio)) && audio != NULL) return EFI_SUCCESS;
  efi_status_t s = BS->LoadImage(0, IM, NULL, (void *)embedded_audiodxe, embedded_audiodxe_size, &img);
  if (EFI_ERROR(s)) {
    printf("load: %llx\n", (uint64_t)s); 
    return s; 
  }

  s = BS->StartImage(img, NULL, NULL);
  if (EFI_ERROR(s)) { 
    printf("start: %llx\n", (uint64_t)s); 
    return s; 
  }

  s = ((locate_t)BS->LocateHandleBuffer)(0, NULL, NULL, &n, &h);

  if (EFI_ERROR(s)) { 
    printf("handles: %llx\n", (uint64_t)s); 
    return s; 
  }

  while (n--) { 
    ((connect_t)BS->ConnectController)(h[n], NULL, NULL, 1);
  }

  BS->FreePool(h);
  return 0;
}

efi_status_t efih_audio_init(void) {
  efi_guid_t g = EFI_AUDIO_IO_PROTOCOL_GUID;

  if (!EFI_ERROR(BS->LocateProtocol(&g, NULL, (void **)&audio)))
    return EFI_SUCCESS;

  return BS->LocateProtocol(&g, NULL, (void **)&audio);
}

void efih_status_print(efi_status_t status) {
  if(status == 0) {
    efih_color(EFI_LIGHTGREEN | EFI_BACKGROUND_BLACK);
    printf("[ OK ]\n"); 
  } else {
    efih_color(EFI_RED | EFI_BACKGROUND_BLACK);
    printf("[ FAILED/%llx ]\n", (uint64_t)status);
  }
  efih_color(EFI_WHITE | EFI_BACKGROUND_BLACK);
}

void efih_audio_test(void) {
    static int16_t buf[1000000];
    for (int i = 0; i < 1000000; i++) {
        buf[i] = (i / 48 % 2) ? 4000 : -4000;
    }

    audio->StopPlayback(audio);

    efi_status_t s = audio->SetupPlayback(audio, 1, -20, 0x40, 0x02, 2, 0);
    if (!EFI_ERROR(s)) s = audio->StartPlaybackAsync(audio, buf, sizeof buf, 0, NULL, NULL);
    if (EFI_ERROR(s)) printf("beep: %llx\n", (uint64_t)s);
}

efi_status_t efih_audio_pcm(const void *data, size_t len) {
    audio->StopPlayback(audio);
    efi_status_t s = audio->SetupPlayback(audio, 1, 0, 0x40, 0x02, 2, 0);
    if (!EFI_ERROR(s)) s = audio->StartPlaybackAsync(audio, (void*)data, len, 0, NULL, NULL);
    return s;
}

void efih_christmas_tree(void) {
  efih_color(EFI_YELLOW | EFI_BACKGROUND_BLACK);
  printf("\n     \xE2\x96\x88\n");
  efih_color(EFI_GREEN | EFI_BACKGROUND_BLACK);
  for(int i = 0; i < 5; i++) {
    for(int j = 5; j > i; j--) {

      printf(" ");
    }
    for(int k = 0; k < 2*i+1; k++) {
      printf("\xE2\x96\x88");
    }
    printf("\n");
  }
  efih_color(EFI_BROWN | EFI_BACKGROUND_BLACK);
  printf("     \xE2\x96\x88\n");
}