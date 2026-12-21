# Lista de opciones de botones para ZMK (Toucan2)

Referencia de los nombres que puedes usar en el keymap (`config/toucan.keymap`).
Uso general: `&kp <CODIGO>` envía una tecla; `&mo`, `&mt`, etc. son comportamientos especiales.

> Lista basada en los códigos de ZMK v0.3 (`app/include/dt-bindings/zmk/keys.h`). Para la lista completa y exacta, consulta ese archivo en el repositorio de ZMK.

---

## 1. Teclado con distribución Español Latinoamérica (es-419)

ZMK envía **posiciones físicas** basadas en la distribución US. Tu computadora (configurada en es-419) decide qué carácter aparece.

- Las **letras** (A–Z) y los **números** (N0–N9) salen igual.
- **`ñ`** está en la tecla que en US es el punto y coma: `&kp SEMI` produce `ñ`.
- Los **símbolos** de las teclas de puntuación y de los números con Shift **cambian**. Por ejemplo, `&kp AT` envía Shift+2, que en es-419 produce `"` y no `@`. Confirma en tu sistema qué produce cada tecla.
- Las **vocales con acento** (á, é, í, ó, ú), **¿**, **¡** y **ü** no tienen código directo en ZMK. Se escriben con las teclas de es-419 (incluidas las teclas muertas de acento) o con la combinación AltGr. Puedes enviar AltGr en ZMK con `RA(...)`, por ejemplo `RA(Q)` para AltGr+Q.

---

## 2. Letras

| Código | Tecla |
|---|---|
| `A` … `Z` | Letras a–z |

## 3. Números

| Código | Tecla |
|---|---|
| `N1` … `N9`, `N0` | Fila superior de números |
| `KP_N1` … `KP_N9`, `KP_N0` | Teclado numérico |
| `KP_DOT`, `KP_PLUS`, `KP_MINUS`, `KP_MULTIPLY`, `KP_DIVIDE`, `KP_EQUAL`, `KP_ENTER`, `KP_NUMLOCK` | Otras teclas del teclado numérico |

## 4. Funciones

| Código | Tecla |
|---|---|
| `F1` … `F24` | Teclas de función |

## 5. Control y edición

| Código | Tecla |
|---|---|
| `ESC` | Escape |
| `TAB` | Tabulador |
| `RET` (o `ENTER`) | Enter / Retorno |
| `SPACE` | Espacio |
| `BSPC` | Retroceso (Backspace) |
| `DEL` | Suprimir (Delete) |
| `INS` | Insertar |
| `CAPS` | Bloq Mayús |
| `PSCRN` | Imprimir pantalla |
| `SCROLLLOCK` | Bloq Despl |
| `PAUSE_BREAK` | Pausa |

## 6. Navegación

| Código | Tecla |
|---|---|
| `UP`, `DOWN`, `LEFT`, `RIGHT` | Flechas |
| `HOME`, `END` | Inicio / Fin |
| `PG_UP`, `PG_DN` | Re Pág / Av Pág |

## 7. Modificadores

| Código | Tecla |
|---|---|
| `LCTRL`, `RCTRL` | Control izquierdo / derecho |
| `LSHFT`, `RSHFT` | Shift izquierdo / derecho |
| `LALT`, `RALT` | Alt izquierdo / derecho (en es-419, `RALT` es AltGr) |
| `LGUI`, `RGUI` | Windows / Cmd izquierdo / derecho |

Combinaciones de modificadores (macros): `LC(x)`, `LS(x)`, `LA(x)`, `LG(x)`, y sus equivalentes derechos `RC(x)`, `RS(x)`, `RA(x)`, `RG(x)`.
Ejemplo: `LC(LS(T))` = Ctrl+Shift+T.

## 8. Símbolos (teclas de puntuación)

Estos códigos son posiciones US. En es-419 el carácter que aparece puede ser distinto (ver sección 1).

| Código (sin Shift) | Código (con Shift) |
|---|---|
| `MINUS` (-) | `UNDER` (_) |
| `EQUAL` (=) | `PLUS` (+) |
| `LBKT` ([) | `LBRC` ({) |
| `RBKT` (]) | `RBRC` (}) |
| `BSLH` (\\) | `PIPE` (\|) |
| `SEMI` (;) | `COLON` (:) |
| `SQT` (') | `DQT` (") |
| `GRAVE` (`) | `TILDE` (~) |
| `COMMA` (,) | `LT` (<) |
| `DOT` (.) | `GT` (>) |
| `FSLH` (/) | `QMARK` (?) |

Símbolos de Shift+número: `EXCL` (!), `AT` (@), `HASH` (#), `DLLR` ($), `PRCNT` (%), `CARET` (^), `AMPS` (&), `STAR` (*), `LPAR` ((), `RPAR` ()).

## 9. Multimedia (consumidor)

| Código | Función |
|---|---|
| `C_PLAY_PAUSE` | Reproducir / Pausar |
| `C_NEXT`, `C_PREV` | Siguiente / Anterior |
| `C_STOP` | Detener |
| `C_MUTE` | Silenciar |
| `C_VOL_UP`, `C_VOL_DN` | Subir / Bajar volumen |
| `C_BRI_UP`, `C_BRI_DN` | Brillo arriba / abajo |

## 10. Ratón (mouse)

| Código | Función |
|---|---|
| `&mkp LCLK` | Clic izquierdo |
| `&mkp RCLK` | Clic derecho |
| `&mkp MCLK` | Clic central |
| `&mkp MB4`, `&mkp MB5` | Botones laterales (atrás / adelante) |

---

## 11. Comportamientos (behaviors) del keymap

| Comportamiento | Uso | Descripción |
|---|---|---|
| `&kp <CODIGO>` | `&kp A` | Envía una tecla |
| `&trans` | `&trans` | Transparente: usa la tecla de la capa inferior |
| `&none` | `&none` | No hace nada |
| `&mo <capa>` | `&mo 1` | Activa una capa mientras mantienes la tecla |
| `&to <capa>` | `&to 2` | Cambia a una capa (se queda activa) |
| `&tog <capa>` | `&tog 3` | Alterna una capa on/off |
| `&sl <capa>` | `&sl 4` | Activa una capa solo para la siguiente tecla |
| `&sk <CODIGO>` | `&sk LSHFT` | Sticky key: el modificador queda pulsado para la siguiente tecla |
| `&lt <capa> <CODIGO>` | `&lt 1 SPACE` | Layer-tap: mantener = capa, tocar = tecla |
| `&mt <MOD> <CODIGO>` | `&mt_ctrl LCTRL A` | Mod-tap (en este keymap: `&mt_ctrl`): mantener = modificador, tocar = tecla |
| `LM(<capa>, <tecla mod>)` | `LM(5,LGUI)` | Activa una capa y mantiene un modificador mientras se presiona (macro propia de este keymap) |
| `&caps_word` | `&caps_word` | Mayúsculas solo para la palabra actual |
| `&key_repeat` | `&key_repeat` | Repite la última tecla |
| `&bt BT_CLR` | `&bt BT_CLR` | Borra los emparejamientos Bluetooth |
| `&bt BT_SEL <n>` | `&bt BT_SEL 0` | Selecciona el perfil Bluetooth n |
| `&bt BT_NXT` / `BT_PRV` | `&bt BT_NXT` | Siguiente / anterior perfil Bluetooth |
| `&out OUT_USB` / `OUT_BLE` / `OUT_TOG` | `&out OUT_TOG` | Salida USB o Bluetooth |
| `&studio_unlock` | `&studio_unlock` | Desbloquea ZMK Studio para editar el keymap |
| `&bootloader` | `&bootloader` | Entra en modo bootloader (para flashear) |
| `&sys_reset` | `&sys_reset` | Reinicia el teclado |
| `&soft_off` | `&soft_off` | Apaga el teclado |

---

## 12. Capas de este keymap

| Índice | Nombre (display-name) | Nodo |
|---|---|---|
| 0 | BASE | `base` |
| 1 | NAV | `nav` |
| 2 | SYM | `sym` |
| 3 | ADJ | `adj` |
| 4 | MOU | `mouse` |
| 5 | LM5 | `extra_2` |
| 6 | L6 | `layer_6` |
| 7 | L7 | `layer_7` |
| 8 | L8 | `layer_8` |
| 9 | L9 | `layer_9` |
| 10 | L10 | `layer_10` |
| 11 | L11 | `layer_11` |
| 12 | L12 | `layer_12` |

Las capas 6 a 12 están vacías (todo `&trans`), listas para que les asignes teclas.
