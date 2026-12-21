#include <Bluepad32.h>

ControllerPtr controllers[BP32_MAX_GAMEPADS];

void onConnectedController(ControllerPtr ctl) {
  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    if (controllers[i] == nullptr) {
      controllers[i] = ctl;
      Serial.println("Controle conectado!");
      break;
    }
  }
}

void onDisconnectedController(ControllerPtr ctl) {
  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    if (controllers[i] == ctl) {
      controllers[i] = nullptr;
      Serial.println("Controle desconectado!");
      break;
    }
  }
}

void setup() {
  Serial.begin(115200);
  BP32.setup(&onConnectedController, &onDisconnectedController);
  BP32.enableVirtualDevice(false);
  Serial.println("ESP32 pronta. Ligue o controle!");
}

void loop() {
  BP32.update();

  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    ControllerPtr ctl = controllers[i];

    if (ctl && ctl->isConnected() && ctl->hasData()) {
      Serial.printf(
        "X:%d Y:%d RX:%d RY:%d Botoes:%d Dpad:%d\n",
        ctl->axisX(),
        ctl->axisY(),
        ctl->axisRX(),
        ctl->axisRY(),
        ctl->buttons(),
        ctl->dpad()
      );
    }
  }

  delay(20);
}
