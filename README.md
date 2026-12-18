# STM32F401 UART Bootloader

This is a custom bootloader I wrote for my STM32 Nucleo-F401RE board. Basically, when the board resets, the bootloader checks if there is a valid application in flash. If there is, it jumps to it, and if there isn't (or I hold the blue button), it sits and waits for new firmware sent from my laptop over UART.

I built this because I wanted to actually understand what happens before main() runs. In ESET 349 we worked with Arm assembly on STM32, and I kept wondering how the chip knows where to start, how vector tables work, and how you would update firmware without plugging in a debugger every time. This project was my way of figuring that out.

## How it works

- The bootloader and the application are two separate CubeIDE projects, each with its own linker script
- The bootloader lives in sector 0 (first 16 KB of flash), so an update never erases it
- The app has a 1 KB header in front of it with a magic number, version, size and CRC32
- Before jumping, the bootloader checks the header, the size, the app's stack pointer and reset vector, and the CRC. If any of those fail it stays in update mode and prints a number telling you which check failed (this helped me a lot when debugging)
- To jump to the app it resets the clocks and peripherals, stops SysTick, clears the NVIC, sets VTOR to the app's vector table, and then loads the app's stack pointer and reset handler
- Firmware gets sent over UART with tools/flash.py. The laptop first sends 12 bytes (size, version, CRC), the board erases the old app and sends back an ACK (0x79), then the app goes over in 256 byte chunks with an ACK after each one. If anything fails the board sends a NACK (0x1F)
- The header gets written last, after the CRC passes. So if the update gets interrupted (unplugged, Ctrl+C, etc.) there is no valid header and the board just stays in the bootloader instead of trying to run half an app
- The app can also request an update by setting a flag in the last 16 bytes of RAM and doing a software reset

## Memory map

```
Flash
0x08000000  |  Bootloader (16 KB, sector 0)
0x08004000  |  App header (1 KB)
0x08004400  |  Application (up to 495 KB)
0x08080000  |  end of flash

RAM
0x20000000  |  used by whichever program is running
0x20017FF0  |  OTA flag (16 bytes, left out of both linker scripts so nothing overwrites it)
```

The bootloader ends up around 12 KB in the Debug build, so it fits in its 16 KB with some room left.

The app starts at 0x08004400 and not 0x08004000 because the vector table has to be 512 byte aligned for VTOR.

## Update mode codes

When it stays in the bootloader it prints `UPDATE MODE (s) ota=x btn=y`:

0 = app is fine, I asked for update mode (button or OTA flag)
1 = no valid header (nothing installed, or last update got interrupted)
2 = bad size
3 = stack pointer not in RAM
4 = reset vector not in flash
5 = CRC doesn't match

## Building and flashing

1. Import F401_bootloader and F401_Application into STM32CubeIDE (File > Import > Existing Projects into Workspace)
2. In the app project, turn on "Convert to binary file" under Properties > C/C++ Build > Settings > MCU/MPU Post build outputs
3. Build both
4. Flash the bootloader .elf with STM32CubeProgrammer (Under reset mode)
5. Close PuTTY first since it holds the COM port, then send the app:

```
pip install pyserial
py tools/flash.py COM7 F401_Application/Debug/F401_Application.bin 1
```

(COM port, .bin file, version number)

Don't flash the app with the debugger, it won't have a header so the bootloader won't run it.

## Testing

I tested a full chip erase (goes to update mode 1), a normal install, holding B1 on reset, requesting an update from the app, and unplugging the board in the middle of an update. That last one was the main thing I wanted to work, and it did, the board stayed in the bootloader and the next install worked fine.

## What I want to add next

- Right now the CRC only catches corruption, not someone sending their own firmware, so next I want to add signature verification (secure boot)
- Actually checking the version number so you can't roll back to an older version
- Maybe two image slots so there is always a backup to fall back to
