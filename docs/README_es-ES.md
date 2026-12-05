# Region Capture · v1.0.0

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture es un complemento gratuito para OBS Studio en Windows. Selecciona un área de la pantalla arrastrando el ratón: se detecta la ventana de origen y la región la sigue al moverla. Si la ventana desaparece, nunca se activa automáticamente una captura del escritorio.

**Probado por el desarrollador en Windows 10 de 64 bits y OBS Studio 32.0.4. Otras versiones no están verificadas. **

## Funciones principales

Detección automática, seguimiento de ventanas y borrado de la selección. Las capturas e imágenes de espera demasiado grandes se reducen proporcionalmente al lienzo base de OBS, sin ampliar las pequeñas.

## Instalación (Windows de 64 bits)

Cierra OBS por completo. Descarga `Region_Capture_Manual_v1.0.0.zip` desde Releases, descomprímelo y copia la carpeta `obs-region-capture` en `C:\ProgramData\obs-studio\plugins\`. Comprueba `bin\64bit\obs-region-capture.dll` y los 15 archivos `.ini` en `data\locale`; después reinicia OBS. Si está disponible, puedes usar el instalador `Region_Capture_Setup_v1.0.0.exe`.

## Uso

Añade Region Capture en Fuentes de OBS, abre Propiedades y pulsa «Arrastrar para seleccionar una región». Arrastra para delimitar el área y confirma con la marca verde; cancela con Esc, clic derecho o el botón correspondiente. «Borrar selección de captura» borra el objetivo y las coordenadas de recorte.

## Imagen de espera

Selecciona un archivo PNG/JPEG local. La imagen aparece antes de seleccionar, al borrar la selección o al cerrar la ventana objetivo. La minimización y las interrupciones temporales producen una salida transparente. Ajusta el tamaño y la posición en OBS; se guardan por separado de la captura. Quitar la imagen no borra el archivo.

## Limitaciones

No incluye captura de una región del escritorio. Otras fuentes de captura de pantalla de OBS pueden mostrar el escritorio. Cambios del título de una ventana, la minimización y algunos juegos pueden detener la captura. El recorte no cambia proporcionalmente al redimensionar la ventana. Prueba con una grabación local antes de emitir.

## Licencia

Gratuito y de código abierto; se incluyen el código fuente correspondiente y la licencia GNU GPL versión 2. No es un producto oficial ni avalado por OBS Project o XSplit. Se agradecen revisiones de traducción.


## Apoyar el desarrollo

Todas las funciones de Region Capture son gratuitas, independientemente de las donaciones. Si deseas apoyar el desarrollo, consulta las [aportaciones voluntarias](../SUPPORT.md). Las aportaciones no desbloquean funciones ni ofrecen asistencia prioritaria.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)
