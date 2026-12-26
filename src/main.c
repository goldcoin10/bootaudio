#include "efih.h"

int main (int argc, char **argv)
{
  efih_init();
  efih_color(EFI_YELLOW | EFI_BACKGROUND_BLACK);
  printf("Bootaudio has loaded.\n");
  efih_color(EFI_WHITE | EFI_BACKGROUND_BLACK);
  printf("Audio loaded?    [ LOADING ]");
  usleep(500000);
  efih_cls_line();
  printf("Audio loaded?    ");
  efih_status_print(efih_audio_load());

  printf("Audio set up?    [ LOADING ]");
  usleep(500000);
  efih_cls_line();
  printf("Audio set up?    ");
  efih_status_print(efih_audio_init());
  efih_audio_pcm(embedded_audio, embedded_audio_size);

  getchar();
  audio->StopPlayback(audio);
  return 0;
}