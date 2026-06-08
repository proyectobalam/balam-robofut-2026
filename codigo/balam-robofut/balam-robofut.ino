#include <TB6612_ESP32.h>
#include <Bluepad32.h>
#include <Adafruit_NeoPixel.h>

// ------------------------ Pines ------------------------
// Motor izquierdo (principal)
#define PWM_MotorR 2
#define L_IN1 14
#define L_IN2 27

// Motor derecho (principal)
#define PWM_PaletaL 15
#define R_IN1 5
#define R_IN2 18

// Motores auxiliares (LOS DOS JUNTOS)
#define PWM_MotorL 12
#define AUX1_IN1 32
#define AUX1_IN2 33

#define PWM_PaletaR 13
#define AUX2_IN1 25
#define AUX2_IN2 26

#define STBY   0
#define STBY1 22

// ------------------------ NEOPIXEL ------------------------
#define PIN_NEOPIXEL 23
#define NUMPIXELS 3

Adafruit_NeoPixel pixels(NUMPIXELS, PIN_NEOPIXEL, NEO_GRB + NEO_KHZ800);

// ---------------------- Motores ----------------------
Motor motorR  = Motor(L_IN1, L_IN2, PWM_MotorR, 1, STBY,  5000, 8, 5);
Motor motorA1  = Motor(R_IN1, R_IN2, PWM_PaletaL, 1, STBY,  5000, 8, 2);

Motor motorL = Motor(AUX1_IN1, AUX1_IN2, PWM_MotorL, 1, STBY, 5000, 8, 3);
Motor motorA2 = Motor(AUX2_IN1, AUX2_IN2, PWM_PaletaR, 1, STBY, 5000, 8, 4);

// ------------------- Parámetros -------------------
int valorMaxMotorR = 255;
int valorMaxMotorL = 255;
const int deadMax = 5;

// ------------------- Controles -------------------
ControllerPtr myControllers[BP32_MAX_GAMEPADS];
// =====================================================================
// REEMPLAZA ESTA MAC CON LA DE TU CONTROL
// =====================================================================
// El robot solo aceptara el control cuya direccion MAC coincida con
// allowedAddress. Tienes que poner aqui la MAC de TU control.
//
// Como ver la MAC de tu control desde la computadora:
//
//   macOS:
//     1. Enciende tu control y ponlo en modo emparejamiento.
//     2. Abre  Ajustes del Sistema  ->  Bluetooth.
//     3. Cuando aparezca tu control en la lista, conectalo.
//     4. Pasa el mouse sobre el nombre del control (o haz clic con
//        el boton derecho -> Info) para ver la direccion MAC.
//     Tambien puedes ver todas las direcciones con este comando en
//     la app Terminal:
//        system_profiler SPBluetoothDataType
//
//   Windows 10 / 11:
//     1. Empareja el control:  Configuracion -> Bluetooth y
//        dispositivos -> Agregar dispositivo.
//     2. Cuando ya este emparejado, abre  Administrador de
//        dispositivos  -> Bluetooth.
//     3. Clic derecho en tu control -> Propiedades -> pestaña
//        Detalles -> en "Propiedad" elige "Direccion Bluetooth".
//        Ese valor es la MAC.
//
// Formato: 6 bytes en hexadecimal. Ejemplo: la MAC A9:D7:0D:A0:BD:A3
// se escribe como {0xA9, 0xD7, 0x0D, 0xA0, 0xBD, 0xA3}.
// =====================================================================
const uint8_t allowedAddress[6] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

// ------------------- COLOR WHEEL -------------------
uint32_t colorWheel(byte pos) {
  if(pos < 85) {
    return pixels.Color(pos * 3, 255 - pos * 3, 0);
  } 
  else if(pos < 170) {
    pos -= 85;
    return pixels.Color(255 - pos * 3, 0, pos * 3);
  } 
  else {
    pos -= 170;
    return pixels.Color(0, pos * 3, 255 - pos * 3);
  }
}

// ------------------- TAREA NEOPIXEL -------------------
void taskNeopixel(void * parameter) {
  byte color = 0;

  while (true) {
    for (int i = 0; i < NUMPIXELS; i++) {
      pixels.setPixelColor(i, colorWheel((color + i * 20) & 255));
    }
    pixels.show();

    color++;
    vTaskDelay(20 / portTICK_PERIOD_MS);
  }
}

// ------------------- Conexión -------------------
void onConnectedController(ControllerPtr ctl) {
  ControllerProperties properties = ctl->getProperties();
  const uint8_t* addr = properties.btaddr;

  bool isAllowed = true;
  for (int i = 0; i < 6; i++) {
    if (addr[i] != allowedAddress[i]) {
      isAllowed = false;
      break;
    }
  }

  if (!isAllowed) {
    Serial.println("Control rechazado");
    return;
  }

  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    if (myControllers[i] == nullptr) {
      myControllers[i] = ctl;
      Serial.println("Control conectado");
      break;
    }
  }
}

void onDisconnectedController(ControllerPtr ctl) {
  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    if (myControllers[i] == ctl) {
      myControllers[i] = nullptr;
      Serial.println("Control desconectado");
      return;
    }
  }
}

// ------------------- CONTROL PRINCIPAL -------------------
void processGamepad(ControllerPtr ctl) {

  if (ctl->buttons() == 0x0080) {
    valorMaxMotorL = (valorMaxMotorL == 255) ? 200 : 255;
    valorMaxMotorR = valorMaxMotorL;
  }

  int ejeLY = ctl->axisY();
  int ejeRY = ctl->axisRY();

  ejeLY = (abs(ejeLY) < deadMax) ? 0 : ejeLY;
  ejeRY = (abs(ejeRY) < deadMax) ? 0 : ejeRY;

  int velIzq = map(ejeLY, 512, -508, -valorMaxMotorL, valorMaxMotorL);
  int velDer = map(ejeRY, 512, -508, -valorMaxMotorR, valorMaxMotorR);

  // Motores principales
  motorL.drive(velIzq, 5);
  motorR.drive(velDer, 5);

  if (velIzq == 0) motorL.brake();
  if (velDer == 0) motorR.brake();

  // Gatillos
  int gatilloR = ctl->brake();     // R2
  int gatilloL = ctl->throttle();  // L2

  int velocidadAux = 200;

  if (gatilloR > 50) {
    motorA1.drive(velocidadAux);
    motorA2.drive(velocidadAux);
  }
  else if (gatilloL > 50) {
    motorA1.drive(-velocidadAux);
    motorA2.drive(-velocidadAux);
  }
  else {
    motorA1.brake();
    motorA2.brake();
  }
}

// ------------------- LOOP DE CONTROLES -------------------
void processControllers() {
  for (auto ctl : myControllers) {
    if (ctl && ctl->isConnected() && ctl->hasData()) {
      processGamepad(ctl);
    }
  }
}

// ------------------- SETUP -------------------
void setup() {
  Serial.begin(115200);

  motorL.brake();
  motorR.brake();
  motorA1.brake();
  motorA2.brake();

  // Inicializar NeoPixel
  pixels.begin();
  pixels.clear();
  pixels.show();

  // Crear tarea en Core 0
  xTaskCreatePinnedToCore(
    taskNeopixel,
    "NeoPixelTask",
    2000,
    NULL,
    1,
    NULL,
    0
  );

  BP32.setup(&onConnectedController, &onDisconnectedController);
  BP32.enableVirtualDevice(false);
}

// ------------------- LOOP -------------------
void loop() {
  if (BP32.update()) processControllers();
  delay(50);
}
