# Region Capture · v1.0.0

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture es un complemento gratuito para OBS Studio en Windows. Selecciona un área de la pantalla arrastrando el ratón: se detecta la ventana de origen y la región la sigue al moverla. Si la ventana desaparece, nunca se activa automáticamente una captura del escritorio.

**Probado por el desarrollador en Windows 10 de 64 bits y OBS Studio 32.0.4. Otras versiones no están verificadas. **

## Funciones principales

Detección automática, seguimiento de ventanas y borrado de la selección. Las capturas e imágenes de espera demasiado grandes se reducen proporcionalmente al lienzo base de OBS, sin ampliar las pequeñas.

## Instalación (Windows de 64 bits)

Cierra OBS por completo. Descarga `Region_Capture_Manual_v1.0.0.zip` desde Releases, descomprímelo y copia la carpeta `obs-region-capture` en `C:\ProgramData\obs-studio\plugins\`. Comprueba `bin\64bit\obs-region-capture.dll` y los 15 archivos `.ini` en `data\locale`; después reinicia OBS. Si está disponible, puedes usar el instalador `Region_Capture_Setup_v1.0.0.exe`.

**Requisitos:** OBS Studio 32 o posterior (64 bits). Las versiones anteriores de OBS no pueden cargar el complemento.

**SmartScreen:** El instalador y la DLL no tienen firma de código, por lo que Windows SmartScreen puede mostrar una advertencia. Descárguelos solo desde GitHub Releases oficial y compare los valores SHA256 de `SHA256SUMS.txt`.

**Desinstalación:** Versión con instalador: cierre OBS y desinstale «Region Capture (OBS Plugin)» en Configuración > Aplicaciones de Windows. Versión ZIP manual: cierre OBS y elimine la carpeta `C:\ProgramData\obs-studio\plugins\obs-region-capture`. Solo se elimina la carpeta de Region Capture; OBS, otros complementos y las colecciones de escenas no se ven afectados.

## Uso

Añade Region Capture en Fuentes de OBS, abre Propiedades y pulsa «Arrastrar para seleccionar una región». Arrastra para delimitar el área y confirma con la marca verde; cancela con Esc, clic derecho o el botón correspondiente. «Borrar selección de captura» borra el objetivo y las coordenadas de recorte.

## Imagen de espera

Selecciona un archivo PNG/JPEG local. La imagen aparece antes de seleccionar, al borrar la selección, mientras la ventana objetivo está minimizada o al cerrarla. Las interrupciones temporales producen una salida transparente. Ajusta el tamaño y la posición en OBS; se guardan por separado de la captura. Quitar la imagen no borra el archivo.

## Limitaciones

No incluye captura de una región del escritorio. Otras fuentes de captura de pantalla de OBS pueden mostrar el escritorio. Cambios del título de una ventana, la minimización y algunos juegos pueden detener la captura. El recorte no cambia proporcionalmente al redimensionar la ventana. Prueba con una grabación local antes de emitir.

- **Tras reiniciar:** Si solo se reinicia OBS y la ventana de destino sigue abierta, la captura se reanuda. Si se reinicia la aplicación de destino o Windows, no se restaura automáticamente (imagen de espera o transparencia); vuelva a seleccionar la región. Nunca se muestra otra ventana en su lugar.
- **Ventanas con el mismo título:** OBS busca las ventanas por título, clase y ejecutable, no por un identificador único. Si hay otra ventana abierta con exactamente el mismo título, se rechaza la selección o la salida queda transparente hasta que solo quede una. Mientras está oculta, aparece una advertencia con instrucciones en la parte superior de las propiedades de la fuente.
- No se pueden seleccionar ventanas ocultas, como las de otros escritorios virtuales.
- **Método de captura:** si un juego u otra ventana se ve en negro, elija **WGC** en «Método de captura» de las propiedades de la fuente. Automático ya usa WGC para navegadores (Chrome, Edge, Firefox) y Office. En algunas versiones de Windows puede aparecer un borde amarillo alrededor de la ventana capturada con WGC (comportamiento de Windows). Si se reutiliza una fuente existente de captura de ventana/juego, se usa el método de esa fuente.
- **No se captura el audio.** Añada por separado una fuente de audio de OBS (por ejemplo, Captura de audio de aplicación).
- **Capturar cursor** también cambia el ajuste de cursor de una fuente existente de captura de juego o ventana que Region Capture reutilice; el cambio se mantiene tras eliminar Region Capture.
- No se puede seleccionar una región si el rectángulo que abarca todos los monitores supera los 40 millones de píxeles.

## Licencia

Gratuito y de código abierto; se incluyen el código fuente correspondiente y la licencia GNU GPL versión 2. No es un producto oficial ni avalado por OBS Project. Se agradecen revisiones de traducción.

Copyright (C) 2026 ninniku4410. Se distribuye bajo la GNU GPL versión 2 o (a su elección) cualquier versión posterior, sin ninguna garantía. Todos los paquetes incluyen el código fuente correspondiente completo, con los scripts de compilación y empaquetado y el script del instalador (`installer.iss`). Los únicos componentes de terceros son libobs de OBS Studio (GPL-2.0-or-later) y el runtime de Microsoft Visual C++; el instalador se crea con Inno Setup.


## Apoyar el desarrollo

Todas las funciones de Region Capture son gratuitas, independientemente de las donaciones. Si deseas apoyar el desarrollo, consulta las [aportaciones voluntarias](../SUPPORT.md). Las aportaciones no desbloquean funciones ni ofrecen asistencia prioritaria.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)
