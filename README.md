# STM32 + Mega 2560 | I2C sensor and LED

One VS Code workspace, two separate firmware builds. The source files are
intentionally blank so you can write both programs yourself.

| File | What goes here |
| --- | --- |
| [src/stm32/main.cpp](src/stm32/main.cpp) | NUCLEO-F401RE: STM32Cube HAL, sensor timing and I2C transmission |
| [src/mega/main.cpp](src/mega/main.cpp) | ELEGOO / Arduino Mega 2560: Arduino Wire receiver and LED |
| [include/LedProtocol.h](include/LedProtocol.h) | Shared I2C address and command values you choose |
| [docs/HAL.md](docs/HAL.md) | HAL syntax and arguments, without function bodies |

## Open in VS Code

Install the **PlatformIO IDE** extension. Open the **root folder** containing
`platformio.ini`. Do not create a new project or open just one of the src folders.

Use **PlatformIO → Project Tasks → stm32** or **mega** to select the board.
Each environment compiles only its own folder. The shared header is available
to both. No STM32CubeIDE or Arduino IDE project is needed.

## First milestones

1. Get the Mega's built-in LED blinking by itself.
2. Send one byte from the STM32 and check for an I2C acknowledgment.
3. Make the Mega respond to that byte. Test both on and off commands.
4. Add the distance sensor, then use the measured distance to choose the command.

After you write the entry points, use the PlatformIO terminal:

```sh
pio run -e stm32
pio run -e mega
```

To upload, add `-t upload` to the command for the connected board.
The empty files will not link until you implement the entry points.
