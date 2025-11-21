#if CONFIG_FREERTOS_UNICORE
  static const BaseType_t app_cpu = 0;
#else
  static const BaseType_t app_cpu = 1;
#endif

static TaskHandle_t listen_task_handle = nullptr;
static TaskHandle_t blink_task_handle = nullptr;

static const uint8_t queue_length = 5;
static QueueHandle_t queue_listen_to_blink;
static QueueHandle_t queue_blink_to_listen;

static long blink_delay = 500;
static uint8_t  blinks = 0;

void listen_task(void* parameters) {
  while (1) {
    String msg;
    if (xQueueReceive(queue_blink_to_listen, (void*) &msg, 0) == pdTRUE) {
      Serial.println(msg);
    }

    if (Serial.available()) {
      String input = Serial.readString();

      int index = input.indexOf("delay");

      if (index > -1) {
        String rest = input.substring(index + 6);
        long new_delay = strtol(rest.c_str(), nullptr, 10);

        if (new_delay > 0) {

          if (xQueueSend(queue_listen_to_blink, (void*) &new_delay, 0) != pdTRUE) {
            Serial.println("Queue full!");
          }

        }

      }

      Serial.print(input);
    }

  }

}

void blink_task(void* parameters) {
  while (1) {
    long new_delay;

    if (xQueueReceive(queue_listen_to_blink, (void*) &new_delay, 0) == pdTRUE) {
      blink_delay = new_delay;
    }

    digitalWrite(LED_BUILTIN, HIGH);

    blinks++;
    if (blinks > 99) {
      blinks = 0;
      String msg = "Blinked";

      if (xQueueSend(queue_blink_to_listen, (void*) &msg, 0) != pdTRUE) {
        Serial.println("Queue full!");
      }

    }

    vTaskDelay(blink_delay / portTICK_PERIOD_MS);
    digitalWrite(LED_BUILTIN, LOW);
    vTaskDelay(blink_delay / portTICK_PERIOD_MS);
  }

}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  vTaskDelay(2000 / portTICK_PERIOD_MS);
  queue_listen_to_blink = xQueueCreate(queue_length, sizeof(int));
  queue_blink_to_listen = xQueueCreate(queue_length, sizeof(String));

  xTaskCreatePinnedToCore(listen_task,
                          "Listen Task",
                          2048,
                          NULL,
                          1,
                          &listen_task_handle,
                          app_cpu);

  xTaskCreatePinnedToCore(blink_task,
                          "Blink Task",
                          2048,
                          NULL,
                          1,
                          &blink_task_handle,
                          app_cpu);
}

void loop() {
  // put your main code here, to run repeatedly:

}
