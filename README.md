# Nokia LCD Driver ID Reader (8-bit 8080 Interface)

A diagnostic sketch for checking and reading the driver identifier (ID) of Nokia displays with an **8-bit parallel MCU interface (Intel 8080 standard)**. 

Tested in the **Arduino IDE** using an **STM32F103C8T6 (Blue Pill)** board.

## 📱 Compatible Phone Models

These displays are commonly found in the following Nokia devices:
* **Classic / Series 40:** 3120c, 3600s, 3720c, 5310x, 5330, 5610x, 5700x, 6110n, 6120c, 6121c, 6124c, 6208c, 6212c, 6220c, 6300, 6301, 6303, 6500c, 6500s, 6555, 6600s, 6720c, 6730c, 6769s, 6790, 7310s, 7500, 8600.
* **E-Series:** E51, E52, E55, E65, E66, E75, E90.
* **N-Series:** N77, N78, N79, N81, N82.

## 🔌 Pinout

> [!WARNING]
> **Voltage Level:** Both the STM32F103C8T6 and Nokia LCD logic operate at **3.3V** (and ~2.8V VIO). Do not connect the display directly to 5V microcontrollers (like Arduino Uno/Nano) without logic level shifters.

### Control Pins

| LCD Pin | STM32 Pin | Description |
| :--- | :--- | :--- |
| `LCD_WR` | `PB0` | Write strobe |
| `LCD_RS` | `PB1` | Register Select (Data / Command) |
| `LCD_RST` | `PB10` | Hardware Reset |
| `LCD_RD` | `PB11` | Read strobe |

### 8-Bit Data Bus

| LCD Pin | STM32 Pin |
| :--- | :--- |
| `LCD_D0` | `PA0` |
| `LCD_D1` | `PA1` |
| `LCD_D2` | `PA2` |
| `LCD_D3` | `PA3` |
| `LCD_D4` | `PA4` |
| `LCD_D5` | `PA5` |
| `LCD_D6` | `PA6` |
| `LCD_D7` | `PA7` |

## 🖥️ Serial Monitor Output

Open the Serial Monitor (at **115200 baud**) after flashing the board to see the diagnostic report:

```text
========================================
   DIAGNOSTIC: NOKIA 6300 LCD DRIVER    
========================================
Reg 0x04 (MIPI Display ID): 00 83 97 41 
Reg 0xDA (ID1 Manufacturer): 00 83 
Reg 0xDB (ID2 Version):      00 97 
Reg 0xDC (ID3 Driver):       00 41 
Reg 0xD3 (ILI9341/ST7789):   00 00 00 00 
Reg 0x00 (ILI9325/S6D0154):  00 00 
Reg 0xBF (R61509/HX8357):    00 00 00 00 00 00 
Detected Driver: MC2PA8201 (Original Nokia 6300)
```

## 📐 Schematic Diagram

<img src="LCD_QVGA_Nokia6300_8_bit_8080_ID_Reader/images/LCD-Nokia-PINOUT.jpg" alt="Schematic Diagram" width="600">
