# LanzaPelotas — Documento de diseño

Máquina lanza pelotas de pádel casera, controlada por un ESP32, para entrenar con ejercicios repetibles.
Este documento recoge las decisiones tomadas en la sesión de diseño (29–30 nov 2026). Es la base del plan de implementación.

## 1. Objetivo y alcance

- La máquina queda **fija** en la cancha; lo que se mueve es el **cabezal** (giro horizontal + inclinación). No se desplaza sola.
- Hace **volumen de pelotas**: tolva grande, alimentación confiable, horas de uso continuo.
- Los ejercicios son **repetibles**: la misma configuración produce el mismo tiro todos los días.
- Referencia comercial: [PadelShooter](https://padelshooter.com/) (USD 1.445–2.495; 100–145 bolas; app; ejercicios programables; apuntado a vidrios).

### Golpes
- **v1 (por configuración, no por límite de hardware):** fondo, voleas (planas, a los pies, altas), globos para bandeja / víbora / smash.
- **v2:** salidas de pared (bolas al vidrio), efectos finos, zonas de cancha calibradas.
- **Regla de compra:** el hardware se dimensiona desde el inicio para cubrir **toda la cancha con fuerza**. Ninguna pieza se compra "chica" para reemplazarla después (excepción aceptada: pasar de baterías de gel a litio).

### Ubicación de uso
- Pista de club, **sin enchufe**: funciona a **batería**.
- Se transporta en auto: objetivo **< 20 kg** y que entre en un baúl.
- Posición típica: en la **T** (línea de saque, ~3 m del vidrio del fondo). El tiro más largo (diagonal al fondo contrario) es de ~18 m.

## 2. Bases y referencias (no hay proyecto abierto que haga todo)

| Proyecto | Qué tomamos |
|---|---|
| [RedaAlb/tennis-machine](https://github.com/RedaAlb/tennis-machine) | Arquitectura más parecida: ESP32 + 2 ruedas con velocidad independiente, chasis de madera. Licencia CC BY-NC-ND: **solo como referencia**, el firmware se escribe de cero. |
| [Gist teju85 (lanzador squash)](https://gist.github.com/teju85/da2a24255009a9c14538a6a26bc0587b) | Receta sin impresión 3D: ESP32 + BLDC/ESC, ruedas compradas, tubo de PVC, disco selector. |
| [jc2889/OpenPickleballMachine](https://github.com/jc2889/OpenPickleballMachine) | Mecánica más completa (alimentador de disco, ángulo, efecto). CC0. |
| [benjacobson.me/tbm](https://www.benjacobson.me/tbm/) | Base giratoria (lazy susan), inclinación con husillo, medición de velocidad. |
| [QzarGit/PadelBallMachine](https://github.com/QzarGit/PadelBallMachine) ([video](https://youtu.be/RessjjVxvsQ)) | Único DIY de pádel encontrado. |

Comerciales de pádel como referencia de rango: Slinger Padel 10–73 km/h, cadencia 2–7 s, inclinación 10–40°, ~19 kg, 3 h de batería.

## 3. Decisiones de hardware

### 3.1 Lanzamiento
- **2 ruedas contrarrotantes, una arriba y otra abajo**, con velocidad independiente: la diferencia de velocidad da **liftado / plano / cortado**. Sin tercera rueda (el efecto lateral aporta poco en pádel).
- **Ruedas:** goma maciza de **125 mm** (de zorra o carro), compradas por Mercado Libre (Easy solo tiene plásticas, que no sirven). Criterios: goma maciza (ni inflable ni plástico duro), dureza ~Shore A 60–80 (cede un poco a la uña), que giren sin oscilación ni salto, dos idénticas más una de repuesto. Su masa hace de volante de inercia.
- **Separación entre ruedas regulable** (la bola de pádel mide 63,5–67,7 mm, es algo más chica y blanda que la de tenis).
- **Motores:** **brushless (BLDC) con ESC**, **uno por rueda**, con la rueda **montada directo en el eje** (sin correas).
  - Candidato: Dualsky XM5060EA-12 **400 kV** (~$248.000 c/u en hobbymotors, nov-2026). A 24 V: ~9.600 rpm sin carga.
  - Criterios para buscar alternativas: ver `hardware/BOM-etapa1.md` §Motores.
- **ESC:** 80 A, 2–6S, sin sensores (BLHeli 80A o Hobbywing Skywalker 80A). Se controlan con PWM tipo servo desde el ESP32.
- **Velocidad en lazo cerrado:** un sensor Hall (A3144) + imán por rueda mide las rpm reales; el firmware corrige el PWM. Así un tiro sale igual siempre, aunque baje la batería.

**Números de diseño**
- Velocidad de bola objetivo: **10–100 km/h** (30–80 km/h cubre prácticamente todo el pádel).
- Velocidad de salida ≈ velocidad periférica de las ruedas menos patinamiento. Rueda de 125 mm: 100 km/h ≈ 4.250 rpm; con patinamiento se apunta a ~5.000–5.500 rpm.
- Cadencia: **1,5–10 s** por bola.

### 3.2 Alimentación de bolas
- **Tolva:** balde o contenedor plástico grande, **~120 bolas**.
- **Disco con agujeros** en el fondo, movido por un **motorreductor** (JGA25-370 o similar), que deja caer **una bola por vez**.
- **Sensor infrarrojo** de paso de bola: confirma cada disparo y detecta atascos.
- Bajada al cabezal por **tubo de PVC de 50 mm**. Ese mismo tubo sirve para alimentar a mano en la etapa 1.

### 3.3 Cabezal móvil
- **Giro horizontal:** todo el cabezal gira sobre una **base giratoria (lazy susan)**. Rango **±35°** (todo el ancho desde la T).
- **Inclinación:** husillo T8 o brazo de palanca. Rango **−5° a +50°** (de bolas a los pies a globos de smash).
- **Actuadores:** **paso a paso** (NEMA17/23) **con reducción** + drivers TMC2209 (silenciosos). Un paso a paso sin reducción no sostiene la posición con el golpe de cada disparo.
- **Fin de carrera en cada eje**: al encender, la máquina busca sola su posición inicial (homing). Precisión objetivo **~±1°**, suficiente para que una volea salga como volea.

### 3.4 Energía
- **Sistema de 24 V nominales.**
- **v1:** 2 baterías de gel/AGM de **12 V 12 Ah en serie** (las de 7 Ah de alarma quedan justas para picos de 40–60 A). Autonomía estimada **~2,5 h** (consumo medio estimado 60–80 W). Peso ~7–8 kg.
- **Futuro:** pack de litio 6S ~10 Ah (~3 h, ~1,3 kg) sin cambiar nada más.
- Un relé no cambia la tensión; un conversor elevador DC-DC se descarta por las corrientes de pico.
- Lógica: conversor buck 24 V → 5 V para el ESP32 y sensores.

### 3.5 Estructura y fabricación
- Sin impresora 3D. Estructura en **placa fenólica 18 mm** y **perfil de aluminio** (Easy), tubo de PVC, balde.
- Si alguna pieza realmente necesita impresión 3D, se terceriza (servicios en Mercado Libre).

### 3.6 Seguridad
- **Parada de emergencia física** (hongo) que corta la potencia de los motores (a través de un relé/contactor, el hongo no maneja 80 A).
- **Cuenta regresiva** antes de empezar cada ejercicio.
- **Parada automática** si el celular se desconecta del WiFi.
- **Enrejado** (chapa perforada) sobre las ruedas: se deja para la estructura final. Mientras tanto, regla: **no se toca el cabezal con los motores armados**.
- Fusible principal en la salida de la batería.

### 3.7 Controlador
- **ESP32-WROOM-32 DevKit de 38 pines** (o ESP32-S3). No un C3: le faltan pines.

## 4. Software

### 4.1 Arquitectura
- **Firmware:** PlatformIO + framework Arduino, en `firmware/`.
- **Interfaz:** el ESP32 crea **su propia red WiFi** (punto de acceso). Desde el navegador del celular se entra a una app web servida desde la memoria del ESP32 (LittleFS). Sin instalar nada, sin internet en la cancha.
- Más adelante, opcional: control remoto físico con botón de pausa.

### 4.2 Modelo de datos: tiros y ejercicios (dos capas)

**Tiro** — se define una vez, con nombre, y se reutiliza:

| Campo | Significado |
|---|---|
| `id`, `nombre` | p. ej. `volea-derecha-izq`, "Volea derecha – lado izquierdo" |
| `lado` | `izq` / `der` (mitad de la cancha del jugador) |
| `tipo` | volea, bandeja, víbora, smash, globo, fondo, ... |
| `velocidad_kmh` | velocidad de salida objetivo |
| `efecto` | −100 (cortado) … 0 (plano) … +100 (liftado): diferencia de velocidad entre ruedas |
| `giro_deg` | dirección horizontal (−35 … +35) |
| `altura_deg` | inclinación (−5 … +50) |

Si se recalibra un tiro, cambian todos los ejercicios que lo usan.

**Ejercicio** — una seguidilla de tiros:

| Campo | Significado |
|---|---|
| `pasos` | lista de `{ tiro, pausa_s }` |
| `repeticion` | `{ modo: "veces", n }` / `{ modo: "loop" }` / `{ modo: "minutos", n }` |
| `orden` | `secuencial` / `aleatorio` |
| `alternar_lado` | opcional: espeja los tiros al otro lado |

Ejemplos en `drills/`. En la v1 las direcciones se expresan **en grados**; en la v2 se agregan **zonas de cancha** calibradas que se traducen a grados.

### 4.3 Modo calibración (en la cancha)
Pantalla con controles deslizantes (velocidad, efecto, giro, altura) y botón "tirar 1 bola de prueba". Se ajusta hasta que el tiro sale bien y se guarda con nombre en la biblioteca. Así se arma la biblioteca la primera vez, y es la herramienta de prueba de las etapas 1–3.

### 4.4 Ejercicios precargados (v1)
1. Voleas alternadas derecha / revés
2. Volea a los pies
3. Bandejas seguidas
4. Smash
5. Mixto volea + globo ("red y atrás")
6. Fondo cruzado y paralelo
7. Aleatorio

Los valores iniciales son aproximados; se ajustan en la cancha con el modo calibración.

## 5. Etapas (compra y armado)

Cada etapa compra **piezas definitivas**: no se recompra nada al avanzar.

1. **Banco de lanzamiento** — 2 motores, 2 ESC, ruedas, sensores de rpm, ESP32, baterías, parada de emergencia. Se prueba soltando bolas a mano por el tubo de PVC. Valida velocidad, efecto y constancia.
2. **Alimentador** — balde, disco, motorreductor, sensor de bola.
3. **Cabezal móvil** — paso a paso, husillo, base giratoria, fines de carrera.
4. **Interfaz web y ejercicios** — app, biblioteca de tiros, ejercicios, modo calibración.
5. **Estructura final** — carcasa, enrejado, transporte.

## 6. Presupuesto

Nivel elegido: **intermedio, ~USD 750** (≈ $1,0–1,2 M, a USD 1 ≈ $1.580, nov-2026). Motores y ESC son el 50–70 % del total. Pasar a litio más adelante suma ~USD 450.
Los precios se relevan y confirman a mano (Mercado Libre bloquea la lectura automática) en `hardware/BOM-etapa1.md`.

## 7. Pendiente / a validar
- Motor definitivo: comparar alternativas al Dualsky 5060 400 kV con los criterios de la BOM.
- Acople rueda–eje del motor: depende de la rueda y del eje que se compren.
- Mecanismo exacto de inclinación (husillo vs. palanca) y de reducción del giro horizontal: se define en la etapa 3.
- Peso final < 20 kg: verificar con baterías de gel (~8 kg solo ellas).
