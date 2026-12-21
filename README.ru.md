# Groove Pilot · Ударные и MIDI-грувы

**Скачать 6.0.2**<br>
**[macOS PKG](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.2/GroovePilot-6.0.2-universal.pkg)** · **[Windows EXE](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.2/GroovePilot-6.0.2-win64.exe)** · **[Linux DEB](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.2/groove-pilot_6.0.2_amd64.deb)** · [SHA-256](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.2/SHA256SUMS.txt)

[English](README.md) · **Русский** · [Быстрый старт](#start) · [Установка](#installation) · [Помощь](#help) · [Все файлы](https://github.com/maximprokopchuk/GroovePilot/releases/tag/v6.0.2)

Начни с живого исполнения или готового рисунка. Настрой акценты, подстрой бочку под рифф и перетащи MIDI в проект. **12 установок и 3 979 грувов** входят в приложение и инструменты AU и VST3.

Нажми **РУС** рядом с логотипом, чтобы перейти на русский, и **EN**, чтобы вернуться на английский. Выбор сохраняется на этом компьютере.

![Живые исполнения в каталоге с фильтрами по барабанщику и стилю](docs/ru/Played.png)

<a id="start"></a>

## Быстрый старт

1. Выбери **Своб. → Каталог → Живой MIDI**. Включи **Брать темп**, выбери исполнение и нажми **Пуск** или пробел. Для быстрой двойной бочки найди **Power Metal** в запрограммированной коллекции.
2. Нажми **Открыть в «Грув»**, чтобы менять удары и их силу. В **Барабаны → B Живой** настрой тайминг, акценты и тихие удары. **A Исходный** вернёт исходное исполнение.
3. Нажми **+ В песню**, чтобы сохранить секцию. В **Песня** расставь секции и перетащи MIDI на дорожку в DAW.

## Собери партию ударных

| Подача и динамика | Аранжировка |
|---|---|
| ![Настройки тайминга и акцентов в разделе «Барабаны»](docs/ru/Drummer.png) | ![Длина секций и сбивки в разделе «Песня»](docs/ru/Song.png) |

- **Подстройся под рифф** — задай темп и пульсацию. В **Студия → Загрузить WAV** загрузи до четырёх тактов гитары или баса с первой доли. Через Audio Follow собери рисунок по атакам.
- **Собери песню** — используй до 16 секций по 1–32 такта в размере 4/4. Выставь энергию и окончание каждой секции. **Создать песню** создаст основу на 56 тактов.
- **Экспортируй** — перетащи грув или песню в DAW. MIDI использует канал 10 и разрешение 480 PPQ. Для внешнего инструмента выбери **Только MIDI**, чтобы две установки не играли одновременно.

<a id="banks"></a>

## Сведи установку

![Каналы микрофонов, управление педалью хай-хэта и раздельные выходы](docs/ru/Mics.png)

В **Микшер** настрой отдельные барабаны, в **Микр.** — проникновение звука в соседние микрофоны, подструнник и открытие хай-хэта. В совместимой DAW кроме основного микса доступны **13 стереовыходов** — восемь прямых и пять для микрофонов и пространства. При сведении отдельных выходов выбери **Только дорожки**.

Встроенные банки готовы к игре. Для большего выбора ударов распакуй [DRSKit 2.1 · 2,80 ГБ](https://drumgizmo.org/kits/DRSKit/DRSKit2_1.zip) для рока и щёток или [CrocellKit 1.1 · 5,65 ГБ](https://drumgizmo.org/kits/CrocellKit/CrocellKit1_1.zip) для метала. Нажми **Микр. → Папка банка** и дождись **Полный банк**. Оставь внешние WAV на диске.

## Послушай и попробуй

| Скачать | Что внутри |
|---|---|
| [MP3](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.2/GroovePilot-6.0.2-AB.mp3) · [FLAC](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.2/GroovePilot-6.0.2-AB.flac) | Одни и те же партии рока, метала и блюза с банками Compact и Deep |
| [Весь MIDI](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.2/GroovePilot-6.0.2-MIDI.zip) · [Живой MIDI](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.2/GroovePilot-6.0.2-Live-MIDI.zip) | В полной библиотеке 343 исполнения десяти барабанщиков, 3 600 запрограммированных грувов и 36 авторских |
| [Примеры](https://github.com/maximprokopchuk/GroovePilot/releases/download/v6.0.2/GroovePilot-6.0.2-examples.zip) | Шесть проектов для сравнения, MIDI и рифф для Audio Follow |

<a id="installation"></a>

## Установка

Сохрани проект, закрой Groove Pilot и DAW. Запусти один установщик для своей системы, затем открой DAW и при необходимости обнови список плагинов.

| Система | Файл | В комплекте |
|---|---|---|
| macOS 12+ · Apple Silicon + Intel | PKG | Приложение в «Программах» · AU · VST3 |
| Windows 10/11 · x64 | EXE | Приложение в меню «Пуск» · VST3 |
| Ubuntu 24.04 · Debian 13 · x86_64 | DEB | Приложение · VST3 |

Звуковые банки входят в установщик. На Linux выполни `sudo apt install ./groove-pilot_6.0.2_amd64.deb` в папке загрузки.

> Пакет для Mac без подписи Developer ID и нотариального заверения Apple. Установщик для Windows без цифровой подписи. Перед запуском проверь источник и контрольную сумму.

<details>
<summary>Как проверить файл</summary>

Скачай список SHA-256 вверху страницы. Выполни команду в папке загрузки и сравни все 64 символа со строкой своего файла. Если они отличаются, удали файл.

| Система | Команда |
|---|---|
| macOS | `shasum -a 256 GroovePilot-6.0.2-universal.pkg` |
| Windows PowerShell | `Get-FileHash .\GroovePilot-6.0.2-win64.exe -Algorithm SHA256` |
| Linux | `sha256sum groove-pilot_6.0.2_amd64.deb` |

</details>

В Logic Pro выбери **AU Instruments → Groove Pilot** на инструментальной дорожке. В REAPER загрузи инструмент VST3 и включи **Синхр.** для синхронизации с проектом. На Windows можно установить приложение, VST3 или оба варианта.

<a id="help"></a>

## Помощь и материалы

- **Нет банка** — держи Live.gpb, Tama.gpb, Sessions.gpb и bank.bin в одной папке. При необходимости переустанови банки. [Расположение файлов и сборка](GUIDE.ru.md#сборка)
- **Ударные двоятся** — останови автономное воспроизведение при воспроизведении экспортированного MIDI. Проверь, не попадают ли в микс одновременно основной и раздельные выходы.
- [Подробное руководство](GUIDE.ru.md) · [Лицензия кода](AGPL-3.0) · [Записи](sound/NOTICE.txt) · [Лицензии сэмплов](samples/CREDITS) · [Авторы партий](catalogue/performances.csv)

**Drum samples provided by DrumGizmo.org**. Партии «Живой MIDI» адаптированы из [Groove MIDI Dataset](https://magenta.tensorflow.org/datasets/groove) от Google Magenta по лицензии [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Перед публикацией записи проверь условия выбранного банка.
