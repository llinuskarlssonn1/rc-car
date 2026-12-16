# rc-car

A remote controlled car that can be controlled from outside the wifi!

## ESP-IDF `sdkconfig` workflow

- Edit shared ESP-IDF settings in `sdkconfig.defaults` (tracked in git); `sdkconfig.esp32-s3-devkitc-1` is generated locally and gitignored.
- ESP-IDF only applies `sdkconfig.defaults` when `sdkconfig.esp32-s3-devkitc-1` does not exist. Whenever you edit or `git pull` changes to `sdkconfig.defaults`, delete `sdkconfig.esp32-s3-devkitc-1` and rebuild so it regenerates.
- If you tweak settings with `pio run -t menuconfig`, copy the changed `CONFIG_...` lines from `sdkconfig.esp32-s3-devkitc-1` into `sdkconfig.defaults` before committing.

