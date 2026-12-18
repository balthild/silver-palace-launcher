# Lanzador de Silver Palace para Mac: preguntas frecuentes

[English](FAQ.en.md) · [한국어](FAQ.ko.md) · [日本語](FAQ.ja.md) · [简体中文](FAQ.zh-Hans.md) · [繁體中文](FAQ.zh-Hant.md) · [ไทย](FAQ.th.md) · [Français](FAQ.fr.md) · [Deutsch](FAQ.de.md) · **Español** · [Русский](FAQ.ru.md) · [Português (Brasil)](FAQ.pt-BR.md) · [Bahasa Indonesia](FAQ.id.md)

Problemas frecuentes y cómo solucionarlos. Si nada de esto te ayuda, envía un informe desde el lanzador o pregunta en [Discord](https://discord.gg/y9mxJv2ctT).

## Instalación y descarga

### 1. macOS bloquea la app la primera vez que la abres

Ábrelo desde Aplicaciones. La app no está notarizada, así que macOS bloquea la primera apertura: ve a **Ajustes del Sistema > Privacidad y seguridad** y haz clic una vez en **Abrir igualmente**.

### 2. La descarga se queda en «Comprobando el instalador oficial», o dice que no pudo conectar con la dirección del instalador oficial

Desde algunas redes el servidor oficial no responde. Desde la 0.3.34 el lanzador espera como mucho 45 segundos por intento y luego descarga el instalador directamente de la red de descarga oficial (CDN), así que primero actualiza el lanzador. Si sigue fallando, descarga tú mismo el instalador para PC desde el sitio web oficial y elígelo con **Configuración > Juego > Juego instalado > Instalar desde el instalador…**.

### 3. Aparece «La descarga se detuvo» mientras el lanzador oficial muestra «Instalando» (por ejemplo, parado en 44,1 GB)

La descarga ya terminó y el lanzador oficial está comprobando y descomprimiendo los archivos. En ese paso la carpeta de descarga deja de crecer, así que las versiones anteriores lo tomaban por detenido. Desde la 0.3.33 aparece «Descomprimiendo archivos del juego». No pulses Reanudar; espera a que termine. Descomprimir también necesita espacio en disco, así que deja suficiente espacio libre.

### 4. Al instalar en un disco externo, el instalador muestra `Storage available: -1B`

Pasaba cuando los datos del lanzador se habían movido a un disco externo y la carpeta de instalación era una ruta `Z:\Volumes\…`. Está corregido en Silver Wine sp12 (lanzador 0.3.30): comprueba en **Configuración > Wine** que el entorno sea sp12 o posterior. Deja la carpeta de instalación predeterminada `C:\Program Files\SilverPalaceLauncherGlobal`: se guarda en el disco que tiene los datos del lanzador, así que de todos modos acaba en el disco externo.

### 5. El juego está instalado, pero el lanzador me pide descargarlo otra vez (unos 123 GB)

El lanzador perdió la ubicación del juego. Desde la 0.3.29 lo vuelve a buscar cada 30 segundos mientras está abierto. Para buscar al momento, pulsa **Configuración > Juego > Juego instalado > Buscar de nuevo**. Si sigue sin encontrarlo, envía un informe antes de volver a descargar. ([#11](https://github.com/SELCORE/silver-palace-launcher/issues/11))

## Iniciar el juego

### 6. Pulsar Jugar no hace nada, y Mostrar lanzador dice “no Qt platform plugin could be initialized”

Al cambiar el motor gráfico a D3DMetal se borraba d3d9.dll, que necesita la ventana del lanzador oficial. Corregido en la 0.3.29: tras actualizar, el archivo vuelve solo al pulsar Jugar. Si aún pasa, pulsa **Configuración > Avanzado > Solución de problemas > Reparar el lanzador**.

### 7. La ventana del juego nunca aparece y la memoria no deja de crecer

Pasa en macOS 26.2 y anteriores (también en 15). Tras actualizar macOS a 27, el juego se abrió.

### 8. La pantalla del juego está negra o parece congelada

Haz clic en la ventana del juego para traerla al frente. Cuando otras ventanas la tapan, el juego deja de dibujar.

### 9. Al abrir el User Center aparece un «fatal error» y el juego se cierra

Las páginas web del juego (User Center, ventana de inicio de sesión) las dibuja un navegador integrado que no puede usar la GPU en Wine. Desde la 0.3.32 el lanzador hace que el juego dibuje estas páginas sin GPU (`r.CEFGPUAcceleration=0` en Engine.ini) antes de cada inicio. Actualiza el lanzador. ([#12](https://github.com/SELCORE/silver-palace-launcher/issues/12))

## Inicio de sesión

### 10. Al iniciar sesión aparece «Error de autenticación»

El inicio de sesión del juego se abre en tu navegador predeterminado. Con Safari fallaba; al poner otro navegador como Chrome como predeterminado funcionó.

### 11. La ventana de inicio de sesión del juego está en negro

Pasa con DX11. Pon Configuración > Juego > DirectX en Automático o DX12.

### 12. El inicio de sesión falla con el error -21001, o la página de inicio de sesión no termina de cargar

El juego no pudo conectar con sus servidores de configuración o de inicio de sesión. A los jugadores de Windows también les pasa, así que es un problema de red, no del lanzador ni de Wine. Comprueba que `login.elementagames.com` se abre en tu navegador y prueba otra red (el punto de acceso del móvil) o una VPN a Singapur o Japón. Un jugador al que le fallaba el Wi-Fi pudo iniciar sesión con el punto de acceso del móvil.

## Imagen y gráficos

### 13. El juego se ve deslavado, demasiado claro y gris

Puede pasar cuando la salida HDR del juego está activada. Desde la 0.3.31 el lanzador desactiva el HDR cada vez que inicia el juego. Cierra el juego y vuelve a iniciarlo desde el lanzador. Si aún se ve deslavado, cambia el motor a D3DMetal en Ajustes > Gráficos.

### 14. Manchas negras o huecos en árboles, pelo, columnas y otros objetos

Es un problema conocido del motor DXMT. En **Configuración > Gráficos**, pon Motor gráfico > Motor en **D3DMetal** (el predeterminado) y vuelve a abrir el juego. Detalles: [#10](https://github.com/SELCORE/silver-palace-launcher/issues/10)

### 15. En un monitor 4K el juego se renderiza en 8K

Desactiva «Resolución Retina» en Configuración > Gráficos. Desde 0.3.21 se desactiva sola cuando el escalado de macOS es 1x.

### 16. Con MetalFX (DLSS) activado, el juego se congela y se cierra en una escena de diálogo

Se informó como un tiempo de espera de la GPU con ajustes exigentes como 4K Muy alto. Desactiva MetalFX en Configuración > Gráficos, elige TSR o FSR como antialiasing en el juego y baja la calidad de la niebla y la iluminación volumétricas a Media.

## Mandos y chat

### 17. No detecta el mando, o los avisos de botones cambian una y otra vez entre mando y teclado

Comprueba en Configuración > Wine que el runtime sea sp11 o posterior y vuelve a conectar el mando. Si sigue pasando, envía un informe.

### 18. Uso un DualSense pero veo botones de Xbox (Y A X)

Elige PlayStation en Configuración > Avanzado > Mando > Iconos de botones. Se aplica con el juego cerrado.

### 19. En el chat, el coreano solo aparece después de pulsar Espacio

Aún se está corrigiendo. Pulsa Espacio una vez antes de Intro y la última letra también entra.

## Rendimiento

### 20. Menos de 16 GB de memoria, y el juego va a tirones o se cierra

El juego recomienda 16 GB o más. Cierra otras apps mientras juegas y prueba Equipos modestos en Configuración > Wine.

## ¿Sigue sin solucionarse?

- Envía un informe desde **Configuración > Avanzado > Informar de un problema…**. Puedes escribir en español.
- Pregunta en la [comunidad de Discord](https://discord.gg/y9mxJv2ctT).
- Problemas conocidos y otros informes: [GitHub Issues](https://github.com/SELCORE/silver-palace-launcher/issues)
