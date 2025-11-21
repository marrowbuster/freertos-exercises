/*
 * This seems to work fine on an ESP32 (non S-,
 * C-, or P-) chip but on an ESP32-S3 it prints
 * the pirate sentence all in one go. Needs an
 * update in that regard.
 */

#if CONFIG_FREERTOS_UNICORE
  static const BaseType_t app_cpu = 0;
#else
  static const BaseType_t app_cpu = 1;
#endif

volatile int led_delay = 500;

static TaskHandle_t task_1 = NULL;
static TaskHandle_t task_2 = NULL;

void blink_task(void* parameter) {
  while (1) {
    digitalWrite(LED_BUILTIN, HIGH);
    vTaskDelay(led_delay / portTICK_PERIOD_MS);
    digitalWrite(LED_BUILTIN, LOW);
    vTaskDelay(led_delay / portTICK_PERIOD_MS);
  }
}

void serial_task(void* parameter) {
  while (1) {
    if (Serial.available()) {
      int parsed_int = Serial.parseInt();
      if (parsed_int > 0 && parsed_int < (pow(2, 31) - 1)) {
        led_delay = parsed_int;
      }
    }
  }
}

void setup() {
  // put your setup code here, to run once:
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
  vTaskDelay(1000 / portTICK_PERIOD_MS);
  Serial.println();
  Serial.println("---FreeRTOS Task Demo---");

  Serial.print("Setup and loop task running on core ");
  Serial.print(xPortGetCoreID());
  Serial.print(" with priority ");
  Serial.print(uxTaskPriorityGet(NULL));

  xTaskCreatePinnedToCore(
    blink_task,
    "Blink Task",
    1024,
    NULL,
    2,
    &task_1,
    app_cpu
  );
  
  xTaskCreatePinnedToCore(
    serial_task,
    "Serial Task",
    1024,
    NULL,
    1,
    &task_2,
    app_cpu
  );
}

void loop() {
  // put your main code here, to run repeatedly:
}
