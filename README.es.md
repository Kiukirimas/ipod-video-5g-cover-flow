# Cover Flow para el iPod Video 5G (firmware 1.3 y 1.2.1 de Apple)

[Read in English](README.md)

Un parche que agrega Cover Flow y menús divididos al estilo del Classic al firmware original de Apple del iPod Video de 5.ª generación. No es Rockbox: conservas tu biblioteca de música, la sincronización con iTunes y los menús de Apple.

![Demostración grabada en un emulador con carátulas inventadas](docs/demo.gif)

*Grabado en un emulador, con álbumes inventados.*

## Qué agrega

- **Cover Flow** en el menú Music. Elige un álbum para ver sus canciones.
- **Play sin salir de Cover Flow**: Play reproduce el álbum del centro, aunque esté sonando otro. Si el del centro ya está sonando, lo pausa o lo continúa.
- **Tres velocidades de rueda** para bibliotecas grandes, con salto de letra en letra. Se explican más abajo.
- **Menús divididos**: la lista a la izquierda y una carátula en movimiento lento a la derecha, dibujada unas 32 veces por segundo (medido en un emulador).
- Si no suena nada, aparecen carátulas de tu biblioteca al azar, con un fundido.
- El menú y la carátula se deslizan juntos, como un solo bloque.

## Velocidades de la rueda

![Lento, rápido y salto de letra, grabado en un emulador con carátulas inventadas](docs/fast-spin.gif)

| Dedo | Cover Flow |
|---|---|
| Despacio, hasta unos 5 álbumes por segundo | La carátula del centro queda de frente y las demás la tocan a los dos lados |
| Media vuelta en menos de 0,7 segundos, o un ritmo rápido constante | Las carátulas pasan en arco, como un carrusel visto desde adentro |
| Tres vueltas completas más, sin parar | Salta de letra en letra y muestra la inicial |

Al bajar la velocidad, la carátula del centro vuelve hacia adelante, aunque sigas con el dedo en la rueda. Una vuelta completa de la rueda son 16 álbumes.

## Antes de instalar

**Puede dejar tu iPod sin arrancar hasta que lo restaures. Úsalo bajo tu responsabilidad y respalda antes tu música.**

- Solo para el **iPod Video de 5.ª generación (2005)**, con firmware 1.3 o 1.2.1. No sirve para el 5.5G ni el Classic.
- Las dos versiones han funcionado en **un solo iPod real**: la 1.2.1 durante unos días y la 1.3 desde entonces. El parche actual de la 1.3 es el que usa ese iPod. El parche actual de la 1.2.1, con las velocidades de la rueda y el nuevo Play, solo se ha probado en un emulador.
- Ese iPod tiene memoria flash y 475 canciones. No se ha probado con disco duro.
- Otra persona cuenta que un parche anterior le funciona en un iPod de 5.ª generación formateado en Mac.
- En una simulación con 32 MB de RAM, Cover Flow funcionó con 8000 canciones y 889 álbumes. Con 15 000 (probado en una versión anterior de la 1.2.1), Cover Flow no se abrió.

También cambia esto:

- Se quita el idioma húngaro; su espacio aloja el código nuevo.
- El iPod ya no salta solo a Now Playing después de unos segundos.
- El búfer de música se limita a 8 MB, lo que puede afectar la batería en modelos con disco duro.

## Instalación (Windows)

1. Consigue el `iPod_13.1.3.ipsw` o el `iPod_13.1.2.1.ipsw` original de Apple. Aquí no se incluyen. Los dos parches agregan lo mismo.
2. Descarga [`aplicar-parche.html`](aplicar-parche.html) (ábrelo aquí y usa **Download raw file**), ábrelo en tu navegador y elige el `.ipsw`. Funciona sin internet y verifica el resultado.
3. Guarda el `.bin` que crea.
4. Abre ese archivo en [iPodWizard 1.3](https://archive.org/details/iPodWizard) y usa **Write to iPod**. La versión 1.2 no funcionó en nuestra prueba. El enlace es la copia que usamos. La subió un tercero a Internet Archive, así que analízala con tu antivirus antes de abrirla.
5. Expulsa el iPod y deja que se reinicie.

Los archivos `.bps` son los mismos parches para programas BPS. Se aplican al archivo que está dentro del `.ipsw`: `Firmware-13.6.3` en la 1.3 y `Firmware-13.6.2.1` en la 1.2.1.

**Para volver atrás**, escribe el firmware original del mismo modo. Si el iPod no arranca, mantén Menu + Select hasta que se reinicie y luego Select + Play para entrar en modo disco.

| Archivo | SHA-1 |
|---|---|
| Original 1.3 (`Firmware-13.6.3`) | `9b0e96ddec5c3832f548d65fbf1a1b026cce565f` |
| Modificado 1.3 | `284d24e50e26122527f82c08d64f91fe2b85614e` |
| Original 1.2.1 (`Firmware-13.6.2.1`) | `905fc4fc09379de068d9c4d0053589ee3ff1733b` |
| Modificado 1.2.1 | `94d896842fea8a675a47e967af0d9fa1ce9575a0` |

## Compilar desde el código

Necesitas Python 3, clang, lld y llvm (probado con la versión 18 en Ubuntu).

```
python3 src/construir.py iPod_13.1.3.ipsw iPod5G-1.3-cover-flow.bin
python3 src/construir.py iPod_13.1.2.1.ipsw iPod5G-1.2.1-cover-flow.bin
python3 src/parche.py \
  iPod_13.1.3.ipsw iPod5G-1.3-cover-flow.bin ipod5g-1.3-cover-flow.bps \
  iPod_13.1.2.1.ipsw iPod5G-1.2.1-cover-flow.bin ipod5g-1.2.1-cover-flow.bps \
  aplicar-parche.html
```

El último comando tarda unos minutos.

## Créditos

- **[iPodFirm / iPod5.5Firm](https://github.com/TheFauxDreamer/iPod5.5Firm), de TheFauxDreamer.** Este Cover Flow deriva de su parche `cover-flow` para el firmware 1.3: lectura de carátulas, geometría y texturas por columnas.
- **[ipod-emulator](https://github.com/siggifly/ipod-emulator), de siggifly**, usado para las pruebas.
- **[iPodWizard](https://sourceforge.net/projects/ipodwizard/)**, de TheWizard y Kingstone, usado para instalarlo.
- **[Source Sans](https://github.com/adobe-fonts/source-sans), de Adobe**, SIL Open Font License 1.1: la forma de la inicial grande. Ver [LICENSE-OFL.txt](LICENSE-OFL.txt).
- Idea, diseño y pruebas en un iPod real: el dueño de este repositorio. El código se escribió con Claude, la IA de Anthropic.

## Licencia

GPL-2.0-or-later, ver [LICENSE](LICENSE). Los contornos de las letras en `src/letras.h` conservan su propia licencia, [SIL OFL 1.1](LICENSE-OFL.txt). La GPL cubre el código de este proyecto, no el firmware de Apple, que aquí no se distribuye. Este proyecto no está afiliado a Apple. iPod y Cover Flow son nombres de Apple.
