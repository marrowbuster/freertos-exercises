#if CONFIG_FREERTOS_UNICORE
  static const BaseType_t app_cpu = 0;
#else
  static const BaseType_t app_cpu = 1;
#endif

static TaskHandle_t listen_task_handle = nullptr;
static TaskHandle_t serial_task_handle = nullptr;

static volatile bool ready = false;
static char* buffer = nullptr;

void listen_task(void* parameter) {
  while (1) {
    if (Serial.available()) {
      String input = Serial.readStringUntil('\n');
      const char* input_as_char = input.c_str();
      int input_len = strlen(input_as_char) + 1;
      buffer = (char*) pvPortMalloc(input_len);
      memcpy(buffer, input_as_char, input_len);
      ready = true;
    }
    vTaskDelay(1);
  }
}

void serial_task(void* parameter) {
  while (1) {
    if (ready) {
      ready = false;
      Serial.println(buffer);
      vPortFree(buffer);
    }
    vTaskDelay(1);
  }
}

void setup() {
  Serial.begin(115200);
  vTaskDelay(2000 / portTICK_PERIOD_MS);


  xTaskCreatePinnedToCore(
    listen_task,
    "Listen Task",
    2048,
    NULL,
    1,
    &listen_task_handle,
    app_cpu
  );

  xTaskCreatePinnedToCore(
    serial_task,
    "Serial Task",
    2048,
    NULL,
    2,
    &serial_task_handle,
    app_cpu
  );

}

void loop() {
  // nothing to see here
}
