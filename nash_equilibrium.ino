/*
Nash Equilibrium math by 2 player

***
Math formula (text-friendly):
Ui(s∗)≥Ui(si,s−i∗)
Ui​(s∗)≥Ui​(si​,s−i∗​)
    UiUi​ = payoff function for player ii
    s∗=(s1∗,s2∗,...,sn∗)s∗=(s1∗​,s2∗​,...,sn∗​) = equilibrium strategies for all players
    sisi​ = alternative strategy for player ii
    s−i∗s−i∗​ = equilibrium strategies of all players except ii
***    

Hardware Requirement UNO, Analog Joystick and ST7735S

Wire Connection
1. ST7735S TFT + Arduino Uno
TFT Pin	Arduino Uno	Function
VCC	5V	Power
GND	GND	Ground
CS	D10	Chip Select
RESET	D8	Reset
DC or A0	D9	Data/Command select
SDA	D11	SPI Data (MOSI)
SCL	D13	SPI Clock (SCK)
LED or BLK	3.3V or 100Ω to 5V	Backlight
2. Analog Joystick to Arduino Uno (unchanged)
Joystick Pin	Arduino Uno
GND	GND
VCC	5V
VRx	A0
VRy	A1
SW	D2

*/

#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>

// TFT Pins
#define TFT_CS     10
#define TFT_RST    9
#define TFT_DC     8

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

#define SCREEN_W 128
#define SCREEN_H 160

// Graph area on TFT (wider and shifted left)
#define GRAPH_X 10
#define GRAPH_Y 60
#define GRAPH_W 110
#define GRAPH_H 80

#define MAX_POINTS GRAPH_W

float player1Payoffs[MAX_POINTS];
float player2Payoffs[MAX_POINTS];

void setup() {
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1);
  tft.fillScreen(ST77XX_BLACK);

  drawLabels();
  drawMathEquilibrium();
  clearGraphArea();

  // Initialize payoff arrays
  for (int i = 0; i < MAX_POINTS; i++) {
    player1Payoffs[i] = 0;
    player2Payoffs[i] = 0;
  }
}

void loop() {
  // Generate random competitive payoffs
  float newP1 = random(10, GRAPH_H - 10);
  float newP2 = GRAPH_H - newP1 + random(-5, 5);  // roughly inverse + noise
  newP2 = constrain(newP2, 0, GRAPH_H);

  // Shift data left and add new payoffs
  shiftLeftAndAdd(newP1, newP2);

  clearGraphArea();
  drawGraph();

  delay(100);
}

void shiftLeftAndAdd(float p1, float p2) {
  for (int i = 0; i < MAX_POINTS - 1; i++) {
    player1Payoffs[i] = player1Payoffs[i + 1];
    player2Payoffs[i] = player2Payoffs[i + 1];
  }
  player1Payoffs[MAX_POINTS - 1] = constrain(p1, 0, GRAPH_H);
  player2Payoffs[MAX_POINTS - 1] = constrain(p2, 0, GRAPH_H);
}

void drawGraph() {
  // No frame around graph (commented out)
  // tft.drawRect(GRAPH_X, GRAPH_Y, GRAPH_W, GRAPH_H, ST77XX_WHITE);

  // Player 1 payoff graph (yellow)
  for (int i = 0; i < MAX_POINTS - 1; i++) {
    int x1 = GRAPH_X + i;
    int y1 = GRAPH_Y + GRAPH_H - (int)player1Payoffs[i];
    int x2 = GRAPH_X + i + 1;
    int y2 = GRAPH_Y + GRAPH_H - (int)player1Payoffs[i + 1];
    tft.drawLine(x1, y1, x2, y2, ST77XX_YELLOW);
  }

  // Player 2 payoff graph (cyan)
  for (int i = 0; i < MAX_POINTS - 1; i++) {
    int x1 = GRAPH_X + i;
    int y1 = GRAPH_Y + GRAPH_H - (int)player2Payoffs[i];
    int x2 = GRAPH_X + i + 1;
    int y2 = GRAPH_Y + GRAPH_H - (int)player2Payoffs[i + 1];
    tft.drawLine(x1, y1, x2, y2, ST77XX_CYAN);
  }
}

void clearGraphArea() {
  tft.fillRect(GRAPH_X + 1, GRAPH_Y + 1, GRAPH_W - 2, GRAPH_H - 2, ST77XX_BLACK);
}

void drawLabels() {
  tft.setTextColor(ST77XX_YELLOW);
  tft.setTextSize(1);
  tft.setCursor(10, 25);
  tft.println("Player 1");

  tft.setTextColor(ST77XX_CYAN);
  tft.setCursor(70, 25);
  tft.println("Player 2");
}

// Display Nash equilibrium formula
void drawMathEquilibrium() {
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(10, 40);
  tft.println("Nash Eq.:");
  tft.setCursor(10, 50);
  tft.println("U_i(s*) >= U_i(s_i,s_-i)");
}
