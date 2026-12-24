# DtekWidget

Компактный виджет графика отключений ДТЭК для Windows. C, WinAPI, Direct2D, DirectWrite, WIC, WinHTTP.

Сборка: `build.bat` в x64 Native Tools Command Prompt for VS 2022.

`config.ini`: `[General]`, `Group=GPV8.1`, `Skin=Glass` (или `Classic`). Скины находятся в `skins/`, настройки и PNG-текстуры меняются без пересборки. После изменения INI перезапустить виджет.

Источник: https://korobeynikovandrey.github.io/dtek-shutdowns/today.json . Обновление каждые 5 минут. Перемещение мышью, закрытие правой кнопкой.

Версия исходников: dtek-widget-7. Сборка этой версии под Windows не проверена.
