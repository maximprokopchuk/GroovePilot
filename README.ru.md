# Groove Pilot · 1.0 Beta

[English](README.md) · **Русский**

Барабанный инструмент для DAW и отдельное приложение. Выбери грув, подстрой рисунок под рифф и перетащи четыре такта MIDI на дорожку. Можно играть встроенными акустическими барабанами или направить партию в EZdrummer.

![Редактор Groove Pilot с открытой библиотекой грувов](Pilot.png)

## Загрузки

Войди в GitHub с аккаунта, у которого есть доступ к этому приватному репозиторию. Банки звуков входят в каждый установщик. MIDI-архив можно скачать отдельно.

| Платформа | Скачать | В комплекте |
| --- | --- | --- |
| macOS 12+ · Apple Silicon и Intel | [Универсальный PKG](https://github.com/maximprokopchuk/GroovePilot/raw/c303d35491fd0a0d5e606bd376d5d291d6ef5ef7/GroovePilot-1.0-beta-universal.pkg) | Приложение, Audio Unit и VST3 |
| Windows 10/11 · x64 | [Установщик EXE](https://github.com/maximprokopchuk/GroovePilot/raw/c303d35491fd0a0d5e606bd376d5d291d6ef5ef7/GroovePilot-1.0-beta-win64.exe) | Приложение и VST3 на выбор |
| Debian 13 · amd64 | [Пакет DEB](https://github.com/maximprokopchuk/GroovePilot/raw/c303d35491fd0a0d5e606bd376d5d291d6ef5ef7/groove-pilot_1.0.0~beta1_amd64.deb) | Приложение и VST3 |
| Любая DAW с импортом MIDI | [Архив MIDI](https://github.com/maximprokopchuk/GroovePilot/raw/c303d35491fd0a0d5e606bd376d5d291d6ef5ef7/GroovePilot-MIDI.zip) | 36 грувов и 576 сгенерированных вариаций |
| Аудиопример | [Демо MP3](https://github.com/maximprokopchuk/GroovePilot/raw/c303d35491fd0a0d5e606bd376d5d291d6ef5ef7/GroovePilot-demo.mp3) | Рок, метал и блюз |
| Проверка файлов | [Контрольные суммы SHA-256](https://github.com/maximprokopchuk/GroovePilot/raw/c303d35491fd0a0d5e606bd376d5d291d6ef5ef7/SHA256SUMS.txt) | Все пять загрузок |

[Бета-релиз](https://github.com/maximprokopchuk/GroovePilot/releases/tag/v1.0.0-beta.1) · [Все файлы](https://github.com/maximprokopchuk/GroovePilot/tree/c303d35491fd0a0d5e606bd376d5d291d6ef5ef7) · [Подробная инструкция](README.txt)

## Установка

Закрой DAW перед установкой.

**macOS.** Открой PKG и следуй подсказкам установщика. Приложение появится в `/Applications`, AU — в `/Library/Audio/Plug-Ins/Components`, VST3 — в `/Library/Audio/Plug-Ins/VST3`. В Logic Pro выбери Audio Unit. У бета-установщика нет подписи Developer ID и нотариального заверения Apple. Gatekeeper может заблокировать установку. Проверь источник и контрольную сумму перед подтверждением. При сборке проверяются обе архитектуры и локальные подписи компонентов. Воспроизведение в DAW на Mac пока не проверялось.

**Windows.** Запусти установщик с правами администратора. Выбери VST3, отдельное приложение или оба компонента. Плагин устанавливается в `C:\Program Files\Common Files\VST3`. Приложение появится в меню «Пуск». Удаление доступно через «Установленные приложения». Экспериментальная сборка MinGW без цифровой подписи. Запуск в Windows не проверен.

**Linux.** Из каталога загрузок выполни

```bash
sudo apt install ./groove-pilot_1.0.0~beta1_amd64.deb
groove-pilot
```

Плагин устанавливается в `/usr/lib/vst3`. Для удаления выполни `sudo apt remove groove-pilot`. Linux VST3 проверен в Pedalboard.

После установки обнови список плагинов в DAW и создай инструментальную дорожку с Groove Pilot.

## Первый грув

1. Убавь громкость. В **All styles** выбери жанр и нажми треугольник рядом с битом. Встроенная библиотека содержит 36 грувов. Дополнительные MIDI-вариации открываются в DAW.
2. **Kit** меняет звук независимо от жанра. Доступны Colombo, Pacific и обработанный пресет Colombo Drive.
3. **Pulse** задаёт пульсацию. **Feel** переключает Half, Normal и Double без смены BPM. **Density** регулирует количество ударов.
4. В сетке левый клик добавляет или убирает удар, правый меняет его силу. Закрепи удачные строки кнопкой **L** перед **Variation** или **Simplify**. Выбор другого грува сбрасывает блокировки.
5. Нажми **Drag / Save MIDI** для сохранения файла или перетащи кнопку на дорожку DAW. Режим **Sync** следует транспорту проекта, **Free** даёт ручное управление.

### Работа с EZdrummer

Перетащи MIDI на дорожку EZdrummer и останови Groove Pilot в режиме Free, чтобы избежать удвоения. Для игры вживую выбери **MIDI only** и направь MIDI-выход плагина в EZdrummer, если DAW поддерживает такую маршрутизацию.

| Kick | Snare | Hi-hat | Open hat | Ride | Crash | High tom | Floor tom |
|---|---|---|---|---|---|---|---|
| 36 | 38 | 42 | 46 | 51 | 49 | 48 | 41 |

Цикл ограничен четырьмя тактами 4/4. Экспорт MIDI Type 0, канал 10, 480 PPQ. Импорта в редактор и отдельных карт артикуляций EZdrummer пока нет.

## Сборка

Нужны CMake 3.22+, компилятор C++20 и системные зависимости JUCE. Архив JUCE 8.0.6 и банк звуков включены. В Linux установи инструменты сборки, pkg-config и заголовки ALSA, FreeType, Fontconfig, X11, Xext, Xinerama, Xrandr, Xcursor, Xrender, Xcomposite. На Windows используй Visual Studio 2022 с C++, на macOS — Xcode Command Line Tools.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 3
```

Результат находится в `build/GroovePilot_artefacts/Release`. Для сборки универсального PKG на macOS выполни `bash packaging/macos.sh` из корня проекта. Для воспроизведения экспериментальных сборок см. [заметки по кросс-компиляции](cross/README.txt). Сценарии Windows и Linux в [packaging](packaging) запускаются из отдельного каталога рядом с распакованными папками Windows и Linux. Для NSIS 3 используй флаг `-NOCD`.

## Проверки и лицензии

Тест движка проверяет число MIDI-событий, наличие аудиосигнала и восстановление состояния для всех 36 грувов. [Тест транспорта](demo.h) охватывает 90, 120 и 160 BPM. Демо содержит Backbeat Drive, Iron Gallop и Porch Shuffle. Совместимость с конкретной DAW требует проверки.

Код проекта и JUCE распространяются на условиях [AGPLv3](AGPL-3.0). Для VST3 SDK используется [GPLv3](SDK-LICENSE.txt). [Colombo](samples/Colombo.txt) — Marcos Guglielmetti, GPL-2.0-or-later с исключением для композиций. Pacific — Luc Tanguay и Bransin James Anderson, [CC BY-SA 3.0 US](https://creativecommons.org/licenses/by-sa/3.0/us/). Эта лицензия также применяется к демо. Подробности обработки записей и сведения об авторах приведены в [инструкции](README.txt) и [уведомлениях](samples/CREDITS). Сэмплы Toontrack не входят в комплект.
