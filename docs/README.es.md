# Lanzador de Silver Palace para Mac (no oficial, experimental)

[English](../README.md) · [한국어](README.ko.md) · [日本語](README.ja.md) · [简体中文](README.zh-Hans.md) · [繁體中文](README.zh-Hant.md) · [ไทย](README.th.md) · [Français](README.fr.md) · [Deutsch](README.de.md) · **Español** · [Русский](README.ru.md) · [Português (Brasil)](README.pt-BR.md) · [Bahasa Indonesia](README.id.md)

Preguntas y problemas: únete a la [comunidad de Discord](https://discord.gg/y9mxJv2ctT).

Un lanzador que ejecuta la versión para PC de Silver Palace en Mac con chip de Apple, usando Wine y D3DMetal (Apple GPTK).
Es un proyecto no oficial, sin relación con Elementa Games, Apple ni CodeWeavers. Cualquier riesgo para tu cuenta del juego es responsabilidad tuya.

## Requisitos

| | |
|---|---|
| Chip | Chip de Apple (M1 o posterior). No es compatible con Mac con Intel |
| macOS | Se recomienda 27. Se ha comprobado que el juego abre en 26.6 o posterior. En macOS 26.2 la ventana del juego nunca aparece y su memoria no deja de crecer ([#6](https://github.com/SELCORE/silver-palace-launcher/issues/6)); el mismo Mac abre el juego tras actualizar a macOS 27. 26.3 a 26.5 no se han probado. El lanzador en sí se abre desde 14 Sonoma y, por debajo de 27, sugiere actualizar una vez antes de jugar |
| Rosetta 2 | Necesario. En Terminal: `softwareupdate --install-rosetta --agree-to-license` |
| Espacio en disco | 115 GB para el juego (requisito oficial para PC, unos 124 GB según el cálculo de macOS) y alrededor de 1 GB para Wine. El lanzador comprueba el espacio libre antes de descargar el juego |
| Apple GPTK | Recomendado (consulta [D3DMetal](#d3dmetal-apple-gptk) más abajo) |

### Especificaciones de Mac esperadas (estimaciones)

Son estimaciones, no límites probados. Siguen los informes de la tabla [Compatibilidad de Mac](#compatibilidad-de-mac-informes-recibidos-hasta-ahora) de abajo, que irá sumando cifras en el campo y en combate según lleguen. El juego es un juego de PC para Windows que funciona con Wine y Rosetta 2, así que un Mac necesita más margen que los requisitos oficiales de Windows (mínimo GTX 1060 y 12 GB de RAM, recomendado RTX 3060 y 16 GB).

| | Mínimo (estimación) | Recomendado (estimación) | Probado |
|---|---|---|---|
| Chip | M1 Pro, M2 Pro, M3 o M4 | M3 Max, M4 Pro, M5 Pro o posterior | M5 Pro (GPU de 16 núcleos) |
| Memoria | 16 GB (no se espera que los Mac de 8 GB lo muevan bien) | 24 GB o más | |
| macOS | 26.6 | 27 o posterior | 27 |
| Espacio libre | 115 GB para el juego + unos 1 GB para Wine | Igual, con margen para parches | |
| Silver Wine | Ligero (unos 56 MB de descarga, unos 1 GB menos en disco; no es más rápido) | Estándar | Ambos |
| Ajustes | Calidad baja, escalador activado, límite de 30 FPS | Calidad alta, DLSS (MetalFX), 60 FPS | Pantalla de título a 3600x2338, calidad alta: 60 FPS a 60 Hz (GPU unos 12 ms por fotograma); 107-120 FPS a 120 Hz con DLSS (MetalFX). El juego usaba unos 2,2-2,8 GB de memoria y 1,5-2,5 núcleos de CPU a 60 FPS |

### Compatibilidad de Mac (informes recibidos hasta ahora)

Lo que jugadores y el desarrollador vieron en sus propios Mac. Una fila por informe; un Mac que no aparece puede funcionar igualmente.

| Mac | Chip | Memoria | macOS | Gráficos | Resultado | Detalles | Fuente |
|---|---|---|---|---|---|---|---|
| MacBook Pro (Mac17,9) | M5 Pro, 16-core GPU | 24 GB | 27.0.1 | DXMT | ✅ Se puede jugar | Partidas del 14/12 medidas con Metal HUD (escenas sin anotar, imágenes limitadas a 60): 50-58 FPS de media; en las partidas más largas el peor segundo fue de 10-36 FPS. La memoria del proceso según Metal HUD llegó a unos 16 GB | desarrollador |
| Mac17,2 | M5 | 16 GB | 27.2.1 | D3DMetal 4.0 beta 4 | ✅ Se puede jugar | El mismo Mac que la fila de 26.2, tras actualizar macOS. Las páginas web del juego (User Center) cerraban el juego en DX11 hasta la v0.3.32 | [#6](https://github.com/SELCORE/silver-palace-launcher/issues/6), [#12](https://github.com/SELCORE/silver-palace-launcher/issues/12) |
| Mac mini | M6 (as reported) | 16 GB | 27.2 | D3DMetal 4.0 beta 4 | ✅ Se puede jugar | Pantalla 4K a escala 1x: 3840x2160 con MetalFX desde la v0.3.21 | [#8](https://github.com/SELCORE/silver-palace-launcher/issues/8) |
| Mac16,9 | M4 Max | 64 GB | 27.2.1, 26.6.2 | DXMT, D3DMetal 3.0 | ⚠️ Se puede jugar, con un problema | La ventana del juego se abre en ambas. El inicio de sesión solo funcionó tras cambiar el navegador predeterminado de Safari a Chrome | [#7](https://github.com/SELCORE/silver-palace-launcher/issues/7) |
| MacBook Pro | M5 Max, 32-core GPU | — | 27.2.1 | D3DMetal 3.0 | ⚠️ Se puede jugar, con un problema | 4K Muy alto con DLSS Calidad: bloqueo de la GPU en una escena de diálogo tras unos 15 minutos. Sin problemas con MetalFX desactivado y niebla e iluminación volumétricas en Medio | Reddit |
| — | M4 Pro | — | 27.2.1 | D3DMetal, DX11 | ⚠️ Se puede jugar, con un problema | La página de inicio de sesión del juego se veía negra en DX11. Sin problemas con DirectX en Automático o DX12 | Discord |
| Mac17,3 | M5 | 16 GB | 26.6.2 | DXMT | ✅ Se puede jugar | La persona jugó y dijo que iba fluido | [#11](https://github.com/SELCORE/silver-palace-launcher/issues/11) |
| Mac17,2 | M5 | 16 GB | 26.2 | DXMT, D3DMetal | ❌ No aparece la ventana del juego | La memoria crece unos 125 MB por segundo y la ventana nunca aparece, con ambos motores | [#5](https://github.com/SELCORE/silver-palace-launcher/issues/5), [#6](https://github.com/SELCORE/silver-palace-launcher/issues/6) |
| Mac16,6 | M4 Max | 36 GB | 15.5 | D3DMetal 3.0 | ❌ No aparece la ventana del juego | La memoria crece unos 100 MB por segundo hasta 27 GB y la ventana nunca aparece | [#9](https://github.com/SELCORE/silver-palace-launcher/issues/9) |

Aún sin informes: macOS 26.3 a 26.5, Mac con 8 GB, chips M1 y M2, y FPS y memoria en el campo y en combate. **Añade tu Mac:** activa **Configuración > Gráficos > Metal HUD**, juega un rato con el juego al frente y luego elige **Informar de un problema > Funciona: compartir los resultados de mi Mac**. El informe incluye tu Mac, macOS y ajustes, y la memoria, la CPU y los FPS de cada minuto de la última partida (los primeros 5 minutos tras abrirse la ventana, normalmente el título y el inicio de sesión, se cuentan aparte). Sin Metal HUD solo incluye memoria y CPU.

## Instalación

1. Descarga `SilverPalaceLauncher.dmg` desde [Releases](https://github.com/SELCORE/silver-palace-launcher/releases/latest).
2. Abre la imagen de disco y arrastra **Silver Palace Launcher** a la carpeta **Aplicaciones**.
3. Ábrelo desde Aplicaciones. La app no está notarizada, así que macOS bloquea la primera apertura: ve a **Ajustes del Sistema > Privacidad y seguridad** y haz clic una vez en **Abrir igualmente**.

## Primeros pasos

La primera vez que lo abres, el lanzador te pregunta el idioma. Puedes elegir entre los 12 idiomas del juego y cambiarlo después en **Configuración > Lanzador**.

El botón grande de abajo a la derecha muestra el siguiente paso. Solo tienes que pulsarlo en orden.

1. **Preparar**: descarga el Wine compilado para Silver Palace (Silver Wine) y crea el entorno de Windows.
2. **Descargar**: descarga el instalador para PC del [sitio oficial](https://silverpalace.elementagames.com), lo ejecuta en Wine para instalar el lanzador oficial y pasa directamente al paso 3. Sigue tú mismo los pasos del instalador, incluida la aceptación de los términos.
3. **Descargar juego**: el lanzador oficial descarga el juego (unos 42 GB) en segundo plano, con su ventana oculta. El progreso aparece en la tarjeta de la izquierda.
4. **Jugar**: el lanzador oficial oculto inicia el juego. El juego solo funciona si lo inicia el lanzador oficial, así que este lanzador pulsa por ti su botón de inicio. El inicio de sesión en la cuenta se hace dentro del juego.

Las actualizaciones del juego también las hace el lanzador oficial en segundo plano. Para ver su pantalla, pulsa **Mostrar lanzador**.

## D3DMetal (Apple GPTK)

Silver Palace es un juego de Unreal Engine 5, así que el motor gráfico predeterminado es D3DMetal, compatible con DirectX 12. D3DMetal no se puede redistribuir, por lo que debes descargarlo tú: en [developer.apple.com](https://developer.apple.com/download/all/?q=Evaluation%20environment%20for%20Windows%20games) descarga «Evaluation environment for Windows games» con tu cuenta de Apple e impórtalo en **Configuración > Gráficos**. Sin él, el juego se inicia en modo DirectX 11 con DXMT.

## Configuración (⌘,)

- **Juego**: juego y lanzador oficial instalados, análisis de la carpeta del juego, DirectX (automático/DX11/DX12), argumentos del juego
- **Wine**: el Wine en uso, winecfg, terminal de Wine, unidad C
- **Gráficos**: D3DMetal/DXMT, MetalFX, importar D3DMetal, Retina, HUD de Metal, modo de juego de macOS
- **Lanzador**: idioma, qué hacer al terminar el juego, icono en la barra de menús y atajos, tiempo de juego, fondo, actualizaciones
- **Avanzado**: entrada, solución de problemas, antitrampas, carpeta de datos, limpieza, desinstalación

La **compatibilidad con tpshell** de **Avanzado > Antitrampas** viene desactivada en instalaciones nuevas (desde 0.3.27; los ajustes existentes no cambian). Entrega al shell de protección de Tencent sustitutos para dos funciones de ntdll; si el antitrampas lo considera una manipulación, la cuenta podría ser suspendida.

## Funciones útiles

- **Icono en la barra de menús**: estado y tiempo de juego de hoy, Jugar, captura de pantalla, forzar cierre, informar de un problema
- **Atajos**: ⌘⇧9 hace una captura de la ventana del juego (se guarda en Imágenes > Silver Palace), ⌃⌥⌘G fuerza el cierre del juego, el lanzador oficial y Wine
- **Mientras juegas**: la ventana del lanzador baja al Dock y vuelve cuando termina el juego (se puede cambiar)
- **Tiempo de juego**: hoy, los últimos 7 días y el total. Se guarda solo en este Mac
- **Detección de bloqueos**: avisa cuando la ventana del juego no responde durante más de 30 segundos y, si quieres, cierra el juego tras un minuto más
- **Guardián de memoria**: hasta que aparece la ventana del juego, el lanzador suma la memoria de todos los procesos de Wine que inició (el juego, el lanzador oficial, los servicios de Wine), contada como en Monitor de Actividad. Si supera el 70 % de la memoria del Mac (40 % con presión de memoria crítica) y el juego sigue sin ventana, pausa el juego, guarda un informe de memoria para el informe de problemas y cierra el juego antes de que macOS empiece a pausar apps. Un juego que ya mostró su ventana nunca se cierra por su uso de memoria
- **Registro de diagnóstico y comprobación gráfica**: si la ventana del juego nunca aparece, activa Configuración > Avanzado > Registro de diagnóstico y pulsa Jugar una vez. El lanzador anota lo que hacían Wine y el motor gráfico (errores, funciones que faltan, DLL cargadas, excepciones) en un registro de tamaño limitado. Cada informe de problema ejecuta además una breve comprobación gráfica sin el juego (si el reloj de la GPU responde, qué informa el motor gráfico) y empieza con un resumen de las líneas más reveladoras, para que se conserven cuando el informe se acorta para el enlace de GitHub. No se tocan los archivos del juego.
- **Informar de un problema**: crea un informe en inglés con tus datos personales ocultos para enviarlo como issue de GitHub. Puedes escribir la descripción en español
- **Corrección de escritura**: evita que el coreano, el japonés o el chino que escribes en el juego se descompongan
- **Almacenamiento**: mover la carpeta de datos (Wine, entorno de Windows, juego) a un SSD externo, limpiar o desinstalar

## Actualizaciones del lanzador

Al iniciarse, el lanzador busca una versión nueva; si la hay, muestra las novedades y se actualiza. Comprueba la suma de verificación y la firma del archivo descargado y conserva la versión anterior, que puedes restaurar en **Configuración > Lanzador**.

## Si algo falla

- Si la pantalla del juego está negra o parece congelada, haz clic en la ventana del juego para traerla al frente. Cuando otras ventanas la tapan, el juego deja de dibujar.
- Si sigue sin funcionar, envía un informe desde **Configuración > Avanzado > Informar de un problema…**
- Los detalles técnicos (línea de comandos, compilación, runtime de Wine) están en el [README en inglés](../README.md).
