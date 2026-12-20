GROOVE PILOT 2.0   /   Beta

Studio — выбор грува B, MIDI Follow, импорт барабанов, ритмические циклы и карта нот.
Song — добавление секций или автоматическая аранжировка. В этом режиме экспортируется вся песня.
Open и Save работают с проектами .gpilot. Инструкции на английском и русском см. в README.md и README.ru.md.

Быстрый старт
Распакуй архив. Для отдельного запуска открой Groove Pilot.exe на Windows
или Groove Pilot на Linux. Убавь громкость перед первым прослушиванием.
В плагине нажми треугольник слева от названия грува или Play.
В Windows файлы не подписаны. Сборка экспериментальная.

Установка VST3
Скопируй целиком папку Groove Pilot.vst3 в каталог плагинов.
Windows 10/11 x64 — C:\Program Files\Common Files\VST3
Linux x86_64 — ~/.vst3 (сборка Debian 13, нужны совместимые glibc и libstdc++).
Обнови список плагинов в DAW и добавь Groove Pilot как инструмент.
На Linux при потере прав на запуск выполни chmod +x "Groove Pilot".
Отдельная программа и плагин содержат звуки внутри.
macOS — в архиве исходников есть Build-macOS.command. Нужны Xcode
Command Line Tools и CMake 3.22+. Из папки проекта выполни
bash Build-macOS.command
Сборка VST3, AU и Standalone для macOS не проверялась.
Для нативной сборки на Windows с Visual Studio 2022 или Linux
с установленными зависимостями JUCE используй команды
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 3

Интерфейс
• All styles фильтрует 36 грувов. Стрелки или колесо прокручивают список.
  Нажми на название для выбора, на треугольник для запуска. Выбор другого
  грува сбрасывает блокировки и ручные правки. Undo возвращает прежний.
• KIT переключает Colombo, Pacific и более плотную обработку Colombo Drive.
  Нажми на барабан или название строки сетки для прослушивания.
• Sync запускает цикл вместе с DAW. Free отключает синхронизацию, тогда
  доступен ручной запуск. Темп меняется кнопками – и +, Shift даёт шаг 10.
• Фиксированный размер 4/4. Цикл в четыре такта. В Sync привязка к позиции
  проекта от нулевой доли. Bar выбирает такт, Follow следует за курсором.
• Pulse меняет пульсацию. Triplet включает сетку из 12 шагов с шаффлом.
  Feel перестраивает основные удары малого. BPM сохраняется.
• Density меняет количество ударов. Кнопка L сохраняет строку при генерации.
  При переходе между 12 и 16 шагами заблокированные ноты переносятся
  на новую сетку, близкие удары могут объединиться.
• Fills добавляет томы в конце четвёртого такта даже при нулевой плотности
  томов. Humanize меняет тайминг, силу и тихие ноты малого. Swing сдвигает
  чётные шестнадцатые. Energy меняет силу ударов.
• Левый клик в сетке ставит или убирает удар. Правый перебирает силу удара.
  Перед Variation, Simplify или изменением параметров зафиксируй правки через L.
• Drag / Save MIDI сохраняет четыре такта по клику или перетаскиванием
  в поддерживающий эту функцию хост. MIDI type 0, канал 10, 480 PPQ.
• Для EZdrummer проще всего перетащить MIDI на его дорожку. Отключи Sync
  и останови Groove Pilot либо выключи его дорожку, чтобы избежать удвоения.
  Для передачи вживую выбери MIDI only и направь MIDI-выход на EZdrummer,
  если это позволяет DAW. Карта GM по строкам — 36, 38, 42, 46, 51, 49, 48, 41.
  Проверь назначения в своей версии EZdrummer. MIDI only заглушает встроенный звук.
  Для игры входящими нотами без генератора выбери Free и останови цикл.
• Состояние плагина сохраняется в проекте через хост. У отдельной программы
  для переноса партии используй экспорт MIDI. Импорт первых четырёх тактов доступен в Studio.
• Демо содержит Backbeat Drive (Colombo), Iron Gallop (Colombo Drive)
  и Porch Shuffle (Pacific). Дополнительные вариации из MIDI-архива
  открываются в DAW или через кнопку 16 groove presets.

Licensing
Groove Pilot source and JUCE 8.0.6 use the AGPLv3 option. The VST3 SDK
uses the GPLv3 option, see SDK-LICENSE.txt. Source archive supplied alongside
the builds contains JUCE, project files and notes on the cross-build modifications.
Sound credits and original notices are in samples. Source: Debian hydrogen-drumkits.
Colombo Acoustic Drumkit © 2006 Marcos Guglielmetti, GPL-2.0-or-later with
composition exception, extended to the converted samples here.
BJA Pacific by Luc Tanguay (Luc Tunguay in Debian credits) and Bransin James
Anderson, http://www.bransinanderson.com/ — CC BY-SA 3.0 US
https://creativecommons.org/licenses/by-sa/3.0/us/
The adapted Pacific samples remain under that licence. Both kits were selected,
trimmed, level-normalised, faded and converted to 44.1 kHz 16-bit stereo PCM.
The demo includes the Pacific samples and is shared under CC BY-SA 3.0 US.
No Toontrack sounds are included. The names of other products are used for reference.
