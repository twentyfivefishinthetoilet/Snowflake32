/*

hi this is a little program to just test out your sd card slot.
the whole pinout can be seen below:

DAT3/CD: GPIO4
CMD: GPIO5
CLK: GPIO2
DAT0: GPIO1

...with pins 1 and 9 being NC, DAT1/pin 8 being tied high, and pins 4 and 6 tied to their power flag 

*/

#include "FS.h"
#include "SD_MMC.h"

// 1 bit bus pins
#define SD_MMC_CMD 5
#define SD_MMC_CLK 2
#define SD_MMC_D0  1

void setup() {
  Serial.begin(115200);
  SD_MMC.setPins(SD_MMC_CLK, SD_MMC_CMD, SD_MMC_D0);

  // second parameter: 'true' for 1-bit mode, 'false' for 4-bit mode
  if (!SD_MMC.begin("/sdcard", true)) {
    Serial.println("Card Mount Failed");
    return;
  }

  uint64_t card_size = SD_MMC.cardSize() / (1024 * 1024);
  uint64_t total_bytes = SD_MMC.totalBytes() / (1024 * 1024);
  uint64_t used_bytes = SD_MMC.usedBytes() / (1024 * 1024);

  Serial.printf("SD_MMC CARD SIZE: %llu MB\n", card_size);
  Serial.printf("TOTAL USABLE SPACE: %llu MB\n", total_bytes);
  Serial.printf("USED SPACE: %llu MB\n", used_bytes);
}

void loop() {}
