# Balam RoboFut

Bienvenido a la categoría **RoboFut** del **Proyecto BALAM XII —
Encuentro Nacional de Robótica de Guatemala**.

Aquí está el código fuente del robot **BALAM RoboFut**, basado en la
tarjeta **Balam Robofut (ESP32)** y programado en **C++** con el
**Arduino IDE**. El robot tiene **2 motores principales** para la
dirección (joysticks, tipo tanque) y **2 motores auxiliares** para
los mecanismos de **ataque y defensa** (gatillos R2/L2). Se controla
por **Bluetooth** desde un gamepad emparejado a la placa.

---

## ¿Qué necesitas?

- La tarjeta **Balam Robofut** (ESP32).
- Un **cable USB** para conectarla a la computadora.
- El **[Arduino IDE](https://www.arduino.cc/en/software)** (2.x o
  1.8.19).
- El **core de ESP32 para Bluepad32** instalado en el Arduino IDE.
  **Importante:** este robot **no** usa el core oficial de Espressif,
  sino el core de **Bluepad32** (de Ricardo Quesada), porque trae
  integrado el soporte de gamepad por Bluetooth. Ver la sección
  [Instalar el core de Bluepad32](#instalar-el-core-de-bluepad32)
  más abajo.
- Un **control / gamepad Bluetooth** compatible con Bluepad32
  (Xbox, PS4/PS5, Switch Pro, 8BitDo, etc.).
- Las siguientes **librerías** instaladas desde el Library Manager
  del Arduino IDE:
  - `Adafruit NeoPixel`
- La librería **TB6612FNG_ESP32**, que se instala manualmente desde
  el ZIP incluido en la carpeta [`lib/`](lib/). Ver la sección
  [Bibliotecas](#bibliotecas) más abajo.

> Bluepad32 **no** se instala como librería aparte: viene incluido
> con el core. Si ya tienes instalado el core oficial de Espressif,
> no lo desinstales; convive con el de Bluepad32 sin problema, sólo
> tienes que elegir el correcto desde *Tools → Board* al compilar.

---

## Estructura del repositorio

```
balam-robofut/
├── README.md
├── codigo/
│   └── balam-robofut/
│       └── balam-robofut.ino   <-- el sketch
├── lib/                        <-- librerías para instalar manualmente
│   └── TB6612FNG_ESP32.zip
├── videos/
│   └── README.md               <-- índice del curso Fase Aprende
└── .gitignore
```

El archivo `.ino` está dentro de una carpeta con el **mismo nombre**
porque el Arduino IDE lo exige así.

---

## ¿Cómo descargo y abro el código?

### Opción A — Descargar todo el repo como ZIP

1. En la página principal del repo, haz clic en el botón verde
   **`< > Code`** y elige **Download ZIP**.
2. Descomprime el archivo en tu computadora.
3. Abre el Arduino IDE.
4. Ve a **File → Open…** y selecciona el archivo
   `balam-robofut/codigo/balam-robofut/balam-robofut.ino`.

### Opción B — Descargar solo el `.ino`

1. Entra a `codigo/balam-robofut/balam-robofut.ino` en GitHub.
2. Haz clic en **Download raw file** (la flechita).
3. **Crea una carpeta llamada exactamente `balam-robofut`** en tu
   computadora y guarda el `.ino` dentro.
   El Arduino IDE solo abre un `.ino` si la carpeta que lo contiene
   se llama igual que el archivo.
4. Abre el `.ino` con el Arduino IDE.

---

## Instalar el core de Bluepad32

Bluepad32 reemplaza el core de ESP32 con uno propio que ya trae el
soporte de gamepads por Bluetooth. Los pasos generales son:

1. Abre el Arduino IDE.
2. Ve a **File → Preferences** (en macOS: **Arduino IDE →
   Settings…**).
3. En el campo **Additional Boards Manager URLs** pega las **dos**
   URLs siguientes, separadas por una coma:
   - Core oficial de ESP32 (Espressif):
     ```
     https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
     ```
   - Paquete **Bluepad32 + ESP32**:
     ```
     https://raw.githubusercontent.com/ricardoquesada/esp32-arduino-lib-builder/master/bluepad32_files/package_esp32_bluepad32_index.json
     ```
4. Acepta y abre **Tools → Board → Boards Manager…**.
5. Busca **"esp32_bluepad32"** e instálalo.
6. Cuando termine, en **Tools → Board** aparecerá un grupo nuevo
   llamado **"esp32_bluepad32"** con las placas ya listas.

### Recursos de apoyo

- **Video tutorial** (instalación paso a paso):
  <https://youtu.be/0jnY-XXiD8Q?si=ZwKLueboW7MDz08X>
- **Guía oficial de Bluepad32 para Arduino** (referencia completa):
  <https://bluepad32.readthedocs.io/en/latest/plat_arduino/>
- **Repositorio del proyecto**:
  <https://github.com/ricardoquesada/bluepad32>

> Si en tu computadora ya tenías instalado el core oficial de
> Espressif, no hace falta desinstalarlo. Conviven sin problema: lo
> único importante es elegir la placa del grupo correcto
> (**"esp32_bluepad32"**, no el **"esp32"** estándar) antes de
> compilar.

---

## Bibliotecas

Algunas librerías que usa el sketch **no** están en el Library
Manager del Arduino IDE y vienen incluidas en la carpeta
[`lib/`](lib/) de este repositorio. Tienes que instalarlas
manualmente antes de compilar.

### TB6612FNG_ESP32

- Ubicada en [`lib/TB6612FNG_ESP32.zip`](lib/TB6612FNG_ESP32.zip).
- Driver para el chip **TB6612FNG** (puente H dual) adaptado al
  ESP32. Es la que provee la cabecera `<TB6612_ESP32.h>` que usa el
  sketch.
- **Cómo instalarla:**
  1. Descarga el archivo `lib/TB6612FNG_ESP32.zip` desde GitHub
     (botón **Download raw file**) **sin descomprimirlo**.
  2. En el Arduino IDE ve a **Sketch → Include Library → Add .ZIP
     Library…**
  3. Selecciona el ZIP que acabas de descargar.
  4. Verás un mensaje **"Library added to your libraries"** en la
     consola.
  5. Reinicia el Arduino IDE si te lo pide.

---

## Cargar el código a la placa

1. **Configura la MAC de tu control** en el código antes de
   compilar. Ver la sección [Configurar la MAC del
   control](#configurar-la-mac-del-control) más abajo.
2. Conecta la **Balam Robofut** al USB.
3. En el Arduino IDE:
   - **Tools → Board** → dentro del grupo **"esp32_bluepad32"** (el
     que instalaste en el paso anterior) elige la placa
     correspondiente (normalmente *"ESP32 Dev Module"*).
   - **Tools → Port** → selecciona el puerto donde aparece la placa.
4. Haz clic en el botón **Upload** (la flecha derecha).
5. Espera a que aparezca **"Done uploading"** en la consola.

---

## Configurar la MAC del control

El código solo acepta el control cuya **dirección MAC Bluetooth**
coincida con la lista `allowedAddress`. Por defecto está vacía
(`{0x00, 0x00, 0x00, 0x00, 0x00, 0x00}`) y **no funcionará** hasta
que pongas la MAC de TU control.

### Cómo obtener la MAC de tu control

**En macOS:**

1. Enciende tu control y ponlo en modo emparejamiento.
2. Abre **Ajustes del Sistema → Bluetooth**.
3. Conéctalo cuando aparezca en la lista.
4. Haz clic con el botón derecho sobre el nombre del control y
   elige **Info** para ver la dirección MAC.
5. También puedes ver todas las MACs Bluetooth desde la app
   **Terminal** ejecutando:
   ```sh
   system_profiler SPBluetoothDataType
   ```

**En Windows 10 / 11:**

1. Empareja el control: **Configuración → Bluetooth y dispositivos
   → Agregar dispositivo**.
2. Cuando ya esté emparejado, abre **Administrador de dispositivos →
   Bluetooth**.
3. Clic derecho sobre tu control → **Propiedades** → pestaña
   **Detalles** → en *"Propiedad"* elige **"Dirección Bluetooth"**.
   Ese valor es la MAC.

### Cómo escribirla en el código

La MAC tiene 6 bytes. Por ejemplo, si tu MAC es `A9:D7:0D:A0:BD:A3`,
edita la línea correspondiente en `balam-robofut.ino` y déjala así:

```cpp
const uint8_t allowedAddress[6] = {0xA9, 0xD7, 0x0D, 0xA0, 0xBD, 0xA3};
```

Guarda y vuelve a cargar a la placa.

---

## ¿Qué hace el código?

El sketch (`balam-robofut.ino`) hace lo siguiente:

### Hardware que controla

- **2 motores principales** (uno por lado) a través de drivers
  TB6612 para la **dirección tipo tanque** con joysticks.
- **2 motores auxiliares** (también vía TB6612) que se mueven
  **juntos** y se activan con los gatillos R2/L2 — son los del
  mecanismo de **ataque / defensa** del robot.
- **Tira de 3 NeoPixels** en el pin 23, con un efecto de **color
  wheel animado** (arcoíris en movimiento) que corre en una tarea
  FreeRTOS pinneada al Core 0 (mientras el Core 1 procesa el control
  del gamepad).
- **Gamepad Bluetooth** vía Bluepad32, filtrado por MAC para que
  solo responda al control autorizado.

### Comportamiento

- **Joystick izquierdo (eje Y)** → controla el **motor izquierdo
  principal**.
- **Joystick derecho (eje Y)** → controla el **motor derecho
  principal**.
  Es decir, dirección tipo tanque: se gira moviendo un joystick más
  que el otro.
- **Gatillo R2** (cuando pasa de 50) → mueve los **dos motores
  auxiliares hacia adelante** a velocidad 200 (ataque).
- **Gatillo L2** (cuando pasa de 50) → mueve los **dos motores
  auxiliares hacia atrás** a velocidad 200 (defensa / retroceso del
  mecanismo).
- Sin gatillos presionados → motores auxiliares en `brake()`.
- **Botón con código `0x0080`** → cambia la velocidad máxima de los
  motores principales entre 255 (máxima) y 200 (reducida).

### Detalles internos

- Zona muerta del joystick: si el valor absoluto del eje es menor a
  5, se considera 0 (evita drift del control).
- Cuando un joystick está en 0, ese motor principal se pone en
  `brake()` (freno electromagnético) en vez de quedar libre.
- El efecto NeoPixel corre como tarea independiente (`xTaskCreate
  PinnedToCore` en el Core 0) con paso de 20 ms, así que **nunca
  bloquea** el loop principal del control.

### Pines en resumen

| Función | PWM | IN1 | IN2 |
|---|---|---|---|
| Motor izquierdo principal | 12 | 32 | 33 |
| Motor derecho principal | 2 | 14 | 27 |
| Motor auxiliar 1 (paleta L) | 15 | 5 | 18 |
| Motor auxiliar 2 (paleta R) | 13 | 25 | 26 |

- STBY drivers principales: **0**
- STBY drivers auxiliares: **22**
- NeoPixel (data): **23** — 3 pixels

> **Nota sobre los nombres de pines en el código:** los `#define`
> usan etiquetas mezcladas (`PWM_MotorR`, `PWM_PaletaL`,
> `PWM_MotorL`, `PWM_PaletaR`). El mapeo arriba es el resultado
> efectivo de cómo se cablean los objetos `Motor` en el sketch
> — léelo así, no por los nombres literales de los `#define`.

---

## Problemas comunes

| Problema | Qué hacer |
|---|---|
| El control no se conecta a la placa. | Confirma que pusiste la MAC correcta en `allowedAddress` y que volviste a cargar el código. Revisa el monitor serial (115200 baud): imprime **"Control rechazado"** si la MAC no coincide y **"Control conectado"** cuando sí. |
| El Arduino IDE no detecta el puerto. | Instala el driver USB de la placa (CP2102 o CH340 según el chip de tu Balam Robofut). En macOS suele bastar; en Windows tienes que descargarlo del fabricante. |
| Error al compilar: librería no encontrada. | Verifica que tengas instalada `Adafruit NeoPixel` desde el Library Manager **y** la `TB6612FNG_ESP32` desde el ZIP de [`lib/`](lib/). Si el error es de `Bluepad32.h`, revisa que estés usando una placa del grupo **"esp32_bluepad32"** (no la del grupo `esp32` estándar). |
| Error al compilar: `TB6612_ESP32.h: No such file or directory`. | No tienes instalada la librería **TB6612FNG_ESP32**. Instálala desde el ZIP en [`lib/`](lib/) siguiendo los pasos de la sección **Bibliotecas**. |
| Error al compilar: `Bluepad32.h: No such file or directory`. | Estás compilando contra el core oficial de Espressif. Cambia a una placa del grupo **"esp32_bluepad32"** en *Tools → Board*. Si no aparece, instala el core de Bluepad32 (ver sección **Instalar el core de Bluepad32**). |
| Los motores principales giran al contrario. | Invierte el cableado físico de ese motor (cambia los dos cables del motor), o invierte los pines `IN1`/`IN2` de ese motor en el sketch. |
| Los gatillos no activan los motores auxiliares. | Revisa que tu control esté generando valores de gatillo (algunos controles los reportan como botones, no como ejes analógicos). El código espera valores 0–1023 en `ctl->brake()` y `ctl->throttle()` y se activa por arriba de 50. |
| Las NeoPixels no encienden. | Revisa la alimentación de la tira y que el data esté en pin 23. Si solo enciende una, revisa que `NUMPIXELS` siga siendo `3` y que la tira tenga al menos 3 LEDs. |
| Sale **"Couldn't find a board on the selected port"** al cargar. | Mantén presionado el botón **BOOT** mientras empieza la carga y suéltalo cuando comience a transferir. |

---

## Videos del curso

El índice de los videos de la **Fase Aprende** para RoboFut está en
**[videos/README.md](videos/README.md)**: 9 videos que cubren la
tarjeta, ESP32, los drivers de motor, los mecanismos de disparo y de
ataque/defensa, motores y alimentación.

---

**Proyecto BALAM XII** — Universidad Galileo + Grupo Intelecto
Gran Final: **18 y 19 de junio de 2026**, Guatemala.
