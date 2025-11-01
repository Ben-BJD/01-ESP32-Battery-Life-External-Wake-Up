#include <Arduino.h>

#define LED_BUILTIN 8 // GPIO8 typically connected to onboard LED or use an external LED if not available
#define BUTTON_PIN 3 // GPIO3 is connected to a button

int ledState = LOW; // ledState used to set the LED

RTC_DATA_ATTR int bootCount = 0; // Variable to count number of boots
 
long awakeTime = 5000; // Time the ESP32 should stay awake in miliseconds

void setup() 
{
  Serial.begin(9600);
  delay(1000);  //Take some time to open up the Serial Monitor
  
  pinMode(LED_BUILTIN, OUTPUT);// initialize digital pin LED_BUILTIN as an output.
  pinMode(BUTTON_PIN, INPUT);// initialize digital pin BUTTON_PIN as an input.

   ++bootCount;
  Serial.println("Boot number: " + String(bootCount));

  //Configure GPIO3 (BUTTON_PIN) as the wakeup source
  esp_deep_sleep_enable_gpio_wakeup(BIT(D1), ESP_GPIO_WAKEUP_GPIO_HIGH);
}

// Function to blink the LED
void blink()
{
  // Blink the LED to indicate that the ESP32 is awake
  digitalWrite(LED_BUILTIN, HIGH);  // turn the LED on (HIGH is the voltage level)
  delay(500);                      // wait for half a second
  digitalWrite(LED_BUILTIN, LOW);   // turn the LED off by making the voltage LOW
  delay(500);                      // wait for half a second
}

void loop() 
{
  //blink the led to show that we are awake
  blink();

  //The program will be kept awake for 5 seconds
  long currentMillis = millis();
  if (currentMillis >= awakeTime) 
  {
    Serial.println("Going to sleep now");
    //Waits for the transmission of outgoing serial data to complete.
    Serial.flush();
    //Go to deep sleep
    esp_deep_sleep_start();
    //ESP32 will restart here upon wakeup (when the button is pressed)
  }
  
}
