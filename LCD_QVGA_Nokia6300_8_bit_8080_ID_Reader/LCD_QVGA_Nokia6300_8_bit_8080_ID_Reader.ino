// Управляющие пины дисплея (шина данных D0-D7 на PA0-PA7)
#define LCD_WR    PB0
#define LCD_RS    PB1
#define LCD_RST   PB10
#define LCD_RD    PB11  // Обязательно подключить к 17-му пину экрана (RD)

uint8_t reg04[4], regDA[2], regDB[2], regDC[2], regD3[4], reg00[2], regBF[6];

void setBusOutput() {
  for (int i = 0; i < 8; i++) pinMode(PA0 + i, OUTPUT);
}

void setBusInput() {
  for (int i = 0; i < 8; i++) pinMode(PA0 + i, INPUT_PULLUP);
}

inline void writeBus(uint8_t data) {
  GPIOA->ODR = (GPIOA->ODR & 0xFF00) | data;
  GPIOB->BSRR = (1 << (0 + 16)); // WR LOW
  __NOP(); __NOP(); __NOP(); __NOP();
  __NOP(); __NOP(); __NOP(); __NOP();
  GPIOB->BSRR = (1 << 0);        // WR HIGH
  __NOP(); __NOP(); __NOP();
}

uint8_t readBus() {
  GPIOB->BSRR = (1 << (11 + 16)); // RD LOW
  delayMicroseconds(2);
  uint8_t val = GPIOA->IDR & 0xFF;
  GPIOB->BSRR = (1 << 11);        // RD HIGH
  delayMicroseconds(2);
  return val;
}

void writeCommand(uint8_t cmd) {
  GPIOB->BSRR = (1 << (1 + 16)); // RS = LOW
  writeBus(cmd);
}

void readRegister(uint8_t reg, uint8_t* buffer, uint8_t count) {
  writeCommand(reg);
  setBusInput();
  GPIOB->BSRR = (1 << 1); // RS = HIGH
  for (uint8_t i = 0; i < count; i++) {
    buffer[i] = readBus();
  }
  setBusOutput();
}

void printHexArray(const char* label, uint8_t* buf, uint8_t len) {
  Serial.print(label);
  for (uint8_t i = 0; i < len; i++) {
    if (buf[i] < 0x10) Serial.print("0");
    Serial.print(buf[i], HEX);
    Serial.print(" ");
  }
  Serial.println();
}

void setup() {
  Serial.begin(115200);

  setBusOutput();
  pinMode(LCD_WR, OUTPUT);
  pinMode(LCD_RS, OUTPUT);
  pinMode(LCD_RST, OUTPUT);
  pinMode(LCD_RD, OUTPUT);

  digitalWrite(LCD_WR, HIGH);
  digitalWrite(LCD_RS, HIGH);
  digitalWrite(LCD_RD, HIGH);
  digitalWrite(LCD_RST, HIGH);

  // Аппаратный сброс дисплея
  delay(350);
  digitalWrite(LCD_RST, LOW);
  delay(100);
  digitalWrite(LCD_RST, HIGH);
  delay(200);

  // Вывод из сна (многие чипы отдают ID только после команды 0x11)
  writeCommand(0x11);
  delay(150);

  // Считывание всех стандартных регистров ID
  readRegister(0x04, reg04, 4);
  readRegister(0xDA, regDA, 2);
  readRegister(0xDB, regDB, 2);
  readRegister(0xDC, regDC, 2);
  readRegister(0xD3, regD3, 4);
  readRegister(0x00, reg00, 2);
  readRegister(0xBF, regBF, 6);
}

void loop() {
  Serial.println("========================================");
  Serial.println("   DIAGNOSTIC: NOKIA 6300 LCD DRIVER    ");
  Serial.println("========================================");

  printHexArray("Reg 0x04 (MIPI Display ID): ", reg04, 4);
  printHexArray("Reg 0xDA (ID1 Manufacturer): ", regDA, 2);
  printHexArray("Reg 0xDB (ID2 Version):      ", regDB, 2);
  printHexArray("Reg 0xDC (ID3 Driver):       ", regDC, 2);
  printHexArray("Reg 0xD3 (ILI9341/ST7789):   ", regD3, 4);
  printHexArray("Reg 0x00 (ILI9325/S6D0154):  ", reg00, 2);
  printHexArray("Reg 0xBF (R61509/HX8357):    ", regBF, 6);

  Serial.print("Detected Driver: ");
  if (reg04[1] == 0x83 || regDA[0] == 0x83 || regDA[1] == 0x83) {
    Serial.println("MC2PA8201 (Original Nokia 6300)");
  } else if (reg04[1] == 0x81 || regDA[0] == 0x81 || regDA[1] == 0x81) {
    Serial.println("Leadis LDS183 (Original Nokia 6300)");
  } else if (regD3[2] == 0x93 && regD3[3] == 0x41) {
    Serial.println("ILI9341");
  } else if (regD3[2] == 0x93 && regD3[3] == 0x42) {
    Serial.println("ILI9342");
  } else if (reg04[1] == 0x85 && reg04[2] == 0x85) {
    Serial.println("ST7789V");
  } else if (reg00[0] == 0x93 && reg00[1] == 0x25) {
    Serial.println("ILI9325 / ILI9328");
  } else if (reg00[0] == 0x01 && reg00[1] == 0x54) {
    Serial.println("S6D0154");
  } else {
    Serial.println("Unknown / Generic MIPI Clone");
  }
  Serial.println();

  delay(3000);
}
