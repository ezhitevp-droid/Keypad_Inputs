
#include <Keypad.h>

// Keypad configuration
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

// Keypad connections
byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};

Keypad keypad = Keypad(
  makeKeymap(keys),
  rowPins,
  colPins,
  ROWS,
  COLS
);

// LED connections
const int greenLED = 12;
const int redLED = 13;

// Security PIN
String correctPIN = "2580";
String enteredPIN = "";

void setup()
{
  Serial.begin(9600);

  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  digitalWrite(greenLED, LOW);
  digitalWrite(redLED, LOW);

  Serial.println("===== KEYPAD PIN LOCK =====");
  Serial.println("Enter 4-digit PIN:");
  Serial.println("Press # to verify");
  Serial.println("Press * to clear");
}

void loop()
{
  char key = keypad.getKey();

  if (key)
  {
    Serial.print("Key Pressed: ");
    Serial.println(key);

    // Clear entered PIN
    if (key == '*')
    {
      enteredPIN = "";

      digitalWrite(greenLED, LOW);
      digitalWrite(redLED, LOW);

      Serial.println("PIN Cleared");
      Serial.println("Enter PIN again:");
      return;
    }

    // Verify PIN
    if (key == '#')
    {
      if (enteredPIN.length() == 4)
      {
        if (enteredPIN == correctPIN)
        {
          Serial.println("ACCESS GRANTED!");

          digitalWrite(greenLED, HIGH);
          digitalWrite(redLED, LOW);
        }
        else
        {
          Serial.println("ACCESS DENIED!");

          digitalWrite(greenLED, LOW);
          digitalWrite(redLED, HIGH);
        }
      }
      else
      {
        Serial.println("Enter exactly 4 digits!");
      }

      enteredPIN = "";
      return;
    }

    // Accept only numeric digits
    if (key >= '0' && key <= '9')
    {
      if (enteredPIN.length() < 4)
      {
        enteredPIN += key;

        Serial.print("PIN entered: ");
        Serial.println(enteredPIN);
      }
      else
      {
        Serial.println("Maximum 4 digits! Press * to clear.");
      }
    }
  }
}
