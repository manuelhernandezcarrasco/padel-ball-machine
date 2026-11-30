# Lista de compras — Etapa 1: banco de lanzamiento

Objetivo de la etapa: dos ruedas girando con velocidad controlada, bolas soltadas a mano por un tubo, medir velocidad, efecto y constancia.
Todas las piezas son **definitivas** (se reutilizan en la máquina final).

Completá **Precio** y **Link** a medida que busques. Precios de referencia relevados el 29-nov-2026 (USD 1 ≈ $1.580); los de Mercado Libre no se pudieron verificar automáticamente.

## Motores de las ruedas (lo más caro: comparar bien)

Un motor por rueda, montaje **directo** (la rueda en el eje del motor).

### Qué tiene que cumplir cualquier alternativa

| Criterio | Valor | Por qué |
|---|---|---|
| Tipo | Brushless **outrunner** (sin escobillas, carcasa giratoria) | Duración, uso continuo |
| kV | **300–500 kV** | A 24 V (6S) da ~6.500–11.000 rpm sin carga; necesitamos ~5.500 rpm con carga. Menos de 300 kV queda corto; más de 500 kV pierde precisión a baja velocidad. |
| Tamaño | Diámetro **≥ 50 mm** (números que empiezan con 50, 52, 54, 55, 63: p. ej. 5055, 5060, 5065, 6354) | Torque para acelerar la rueda entre bola y bola |
| Potencia | **≥ 1.000 W** | Margen térmico para horas de uso |
| Tensión | Admite **6S** (22,2 V) | Sistema de 24 V |
| Eje | **8 mm** ideal (5–6 mm aceptable) | Acople firme de la rueda |

Cálculo rápido: `rpm sin carga ≈ kV × 22`. Tiene que dar **≥ 6.500**.

### Términos de búsqueda (Mercado Libre, AliExpress, hobbymotors.com.ar)
- `motor brushless 5060 400kv`
- `motor brushless 5065 kv` (fijarse que el kV esté en 300–500; los de skate suelen ser 140–270 y quedan cortos)
- `motor brushless 5055 kv`
- `motor brushless 6354 kv`
- `motor brushless 380kv` / `motor brushless 400kv` / `motor brushless 450kv`
- `motor brushless outrunner 6s 1000w`
- Marcas: Dualsky, SunnySky, T-Motor, Turnigy Aerodrive SK3, Racerstar, Flipsky, Maytech

> AliExpress suele ser más barato pero suma impuestos y semanas de envío. Comprar los **dos iguales** al mismo vendedor.

| # | Ítem | Spec | Cant. | Ref. | Precio | Link |
|---|---|---|---|---|---|---|
| 1 | Motor brushless | Ver criterios. Candidato: Dualsky XM5060EA-12 400 kV | 2 | ~$248.000 c/u (hobbymotors) | | |
| 2 | ESC (variador) | 80 A, 2–6S, con BEC. BLHeli 80A o Hobbywing Skywalker 80A | 2 | $53.000 / $97.000 c/u | | |

Búsqueda ESC: `esc brushless 80a 6s`, `variador brushless 80a`, `skywalker 80a`.

## Ruedas y montaje

| # | Ítem | Spec | Cant. | Ref. | Precio | Link |
|---|---|---|---|---|---|---|
| 3 | Rueda goma maciza | 125 mm, goma maciza (no inflable, no plástica), centro de chapa o plástico rígido | 3 (1 repuesto) | $6.500–24.000 c/u | | |
| 4 | Acople eje–rueda | Brida/acople para eje del motor (8 mm o el que tenga) que se atornille a la rueda. Búsqueda: `acople brida eje 8mm`, `prop adapter 8mm`, `acople rigido eje 8mm` | 2 | ? | | |
| 5 | Imanes de neodimio chicos | 5×2 mm aprox. (uno por rueda + contrapeso opuesto) | 4+ | ? | | |

Búsqueda rueda: `rueda 125 mm goma maciza`, `rueda zorra 125 goma`, `rueda carro goma maciza 5 pulgadas`.
Revisar en la publicación o al recibirla: goma que ceda un poco a la uña, que gire derecha (sin oscilación ni salto), medida del agujero central.

## Electrónica de control

| # | Ítem | Spec | Cant. | Ref. | Precio | Link |
|---|---|---|---|---|---|---|
| 6 | ESP32 DevKit | ESP32-WROOM-32, 38 pines, USB-C si hay | 1 (+1 repuesto) | $13.000–16.500 | | |
| 7 | Sensor Hall | A3144 (suelto o módulo) — rpm de cada rueda | 2 (+2 repuesto) | ~$400–1.000 | | |
| 8 | Conversor buck | 24 V → 5 V, 3–5 A (XL4015 o LM2596) | 1 | $4.000–5.000 | | |
| 9 | Protoboard / placa perforada + cables dupont | | 1 | | | |

## Energía y seguridad

| # | Ítem | Spec | Cant. | Ref. | Precio | Link |
|---|---|---|---|---|---|---|
| 10 | Batería gel/AGM | 12 V **12 Ah** (no 7 Ah) | 2 | $42.000–78.000 c/u | | |
| 11 | Cargador | 24 V para plomo/gel, 2–5 A | 1 | $113.000+ | | |
| 12 | Parada de emergencia | Pulsador hongo 22 mm, contacto NC | 1 | $10.000–19.500 | | |
| 13 | Relé / contactor de potencia | Bobina 24 V, contactos ≥ 80 A DC (`rele automotriz 24v 80a` o `contactor 24v dc`) — lo corta el hongo | 1 | ? | | |
| 14 | Fusible principal + portafusible | 60–80 A (tipo cuchilla grande o ANL) | 1 | ? | | |
| 15 | Llave general | Interruptor ≥ 80 A DC o seccionador de batería | 1 | ? | | |
| 16 | Cable de potencia | Silicona 12 AWG, rojo y negro | 2 m c/u | ? | | |
| 17 | Conectores | XT60 o XT90 (pares) + termocontraíble | 4 pares | ? | | |

## Mecánica del banco (Easy / ferretería)

| # | Ítem | Spec | Cant. | Ref. | Precio | Link |
|---|---|---|---|---|---|---|
| 18 | Placa fenólica | 18 mm (puede ser retazo/media placa) | 1 | $58.000 placa entera | | |
| 19 | Tubo PVC | 50 mm, ~1 m | 1 | | | |
| 20 | Varilla roscada + tuercas + arandelas | M8, para la separación regulable entre ruedas | 1 m | | | |
| 21 | Bulones / tornillos para madera | surtido M4–M6 | | | | |
| 22 | Perfil de aluminio | ángulo 25×25 mm, 1,5 m | 1 | $14.000 | | |

## Total etapa 1

| | Estimado |
|---|---|
| Con motores Dualsky + ESC BLHeli + gel 12 Ah | ≈ $950.000–1.150.000 (motores ~$500k, ESC ~$105k, baterías + cargador ~$230k, resto ~$150–300k) |
| Tu total relevado | |
