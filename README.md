# Sticky OS: open-source firmware for the Seeed reTerminal Sticky

[![Latest release](https://img.shields.io/github/v/release/Sticky-OS/sticky-os)](https://github.com/Sticky-OS/sticky-os/releases/latest)
[![Build](https://github.com/Sticky-OS/sticky-os/actions/workflows/build.yml/badge.svg)](https://github.com/Sticky-OS/sticky-os/actions/workflows/build.yml)
[![MIT licence](https://img.shields.io/github/license/Sticky-OS/sticky-os)](LICENSE)

Sticky OS is a free, open-source ESP32-S3 e-ink firmware for the [Seeed reTerminal Sticky](https://stickyos.org/buy), the 3.97" magnetic
touch e-paper board. It turns the board into a small app device: a home
screen of app icons, a status bar, quick settings, and fourteen apps (clock,
weather, calendar, notes with voice, timer, photos, quote of the day,
recipes, an e-reader for the books on a
microSD card, a folder of games and more), made to be read at a glance from
across the room. Settings live on the board and are made from a setup app
in your browser, over USB or Bluetooth; nothing personal is built into the
firmware.

> An independent, open-source firmware for the Seeed reTerminal Sticky. Not
> made by or affiliated with Seeed Studio.

- **Weather station**: now, five days and each day's hours (Open-Meteo, no key)
- **E-ink calendar**: Google, iCloud or Outlook through an iCal link; day and week views
- **Notes and voice notes**: typed or spoken, sorted by AI (your own OpenAI or OpenRouter key)
- **E-reader**: EPUB, MOBI, AZW3 (without DRM), FB2, PDF (as text) and plain text from a microSD card
- **E-paper photo frame**: photos in four greys, sent from the browser or read from microSD
- **Clock, timer, quote of the day, recipes, and games**: 2048, Solitaire, Mines, Chess, Bimaru and more, and a daily Sudoku, the same puzzle on every board
- **Eleven languages**; no account and no cloud; updates over WiFi that roll back if they fail

It runs on the reTerminal Sticky (3.97", 800 x 480, ESP32-S3) only, not on
Seeed's 7.5" reTerminal E1001 or E1002.

Website and setup app: **<https://stickyos.org/>**
Download: **[latest release](https://github.com/Sticky-OS/sticky-os/releases/latest)**, then see [Install](#install)
The board itself: **[reTerminal Sticky at Seeed Studio](https://stickyos.org/buy)**, 5% off through this link, taken off at checkout. That is an affiliate link, and the coupon code `BI29MF2H` at checkout counts too: either way the project earns a commission, at no cost to you.

<a href="https://www.youtube.com/watch?v=J3zIYAmNVTM"><img src="docs/video-tour.jpg" width="640" alt="Watch the Sticky OS tour on YouTube (1 min 23 s)"></a>

▶ [Watch the 80-second tour](https://www.youtube.com/watch?v=J3zIYAmNVTM) (1:23). Two short ones: [voice notes](https://www.youtube.com/watch?v=5wARjguoKUk) (0:29) and [recipes by voice](https://www.youtube.com/watch?v=XnVlZacf7nQ) (0:37). All videos: [youtube.com/@stickyosapp](https://www.youtube.com/@stickyosapp).

<p>
  <img src="site/src/shots/home-landscape.png" width="400" alt="The home screen in landscape: the time, the weather, the next event, and app icons">
  <img src="site/src/shots/calendar-week.png" width="400" alt="The Calendar app in landscape: the event on now, the week, and the agenda">
</p>
<p>
  <img src="site/src/shots/notes.png" width="190" alt="The Notes app: tasks with tick boxes and notes">
  <img src="site/src/shots/timer.png" width="190" alt="The Timer app counting down">
  <img src="site/src/shots/quick.png" width="190" alt="Quick settings, pulled down from the status bar">
  <img src="site/src/shots/keyboard.png" width="190" alt="The on-screen keyboard">
</p>

## The apps

| App | What it does |
|---|---|
| Clock | Large time and date, indoor temperature and humidity |
| Weather | Now and five days, and any day's hours (Open-Meteo, no key needed) |
| Calendar | What's on now and next, the week, the agenda (your Google, iCloud or Outlook calendar's iCal link; or your InfluxDB) |
| Notes | Tasks and notes, typed or spoken; the AI sorts them (needs an OpenAI or OpenRouter key) |
| Draw | Quick scribbles with a finger: two pens, an eraser, undo; kept through sleep, saved as a PNG to a microSD card |
| Timer | A countdown that rings even with sounds off |
| Photos | Photos sent from the setup app, and JPEGs from a microSD card; double-tap for full screen |
| Quote | Quote of the Day from ZenQuotes, or the board's own list offline; double-tap for full screen |
| Books | An e-reader for the books on a microSD card: EPUB, MOBI and AZW3 without DRM, FB2, PDF (as text), plain text and HTML; a library with each book's page (cover, description, chapters, progress), justified serif pages in seven sizes, contents, bookmarks and reading statistics |
| Bus UK | The next buses at one or two stops in Great Britain, counting down, and the timetable for the rest of today and tomorrow (swipe up): London's live from TfL (no key), elsewhere from NextBuses (a free TransportAPI key). Hidden until a stop is set |
| QR codes | A Guest WiFi QR code (password kept secret and never shown on screen) and up to six website, link or text QR cards; double-tap for full screen. Hidden until configured |
| Climate log | A log of the temperature and humidity where the board is, a reading every 5 minutes for days, asleep and with no WiFi (a storage room, a cellar, a greenhouse): two charts of the whole recording, and the readings as a CSV file over USB |
| ClujBus | An optional app (install it from the setup app: *Apps* → *Get more apps*). Cluj-Napoca's buses, trams and trolleybuses from the timetables in the app (no network or key): the departures of your favorite neighborhood for the next 20 minutes, all lines or each end's, or only your favorite lines; every neighborhood, and every line's own page. Romanian too. Live arrivals on the map: [clujbus.live](https://clujbus.live/en/) |
| Calculator | An optional app (install it from the setup app: *Apps* → *Get more apps*). A pocket calculator with big seven-segment digits: + − × ÷ (× and ÷ first, as on a phone), percent, ± and a back key, the sum shown above the result; OK is =. The decimal comma in every language but English |
| Recipes | Say or type a dish; the AI writes the recipe (needs an OpenAI or OpenRouter key) |
| Games | 2048, Memory, Maths Quest, Daily (Daily maths, a Sudoku of the day at three levels and a Nonogram of the day at two sizes), Quiz, Adventure, X and O, Tutor (7th grade geometry lessons, units 4 to 7 of the textbook, in Romanian and English), Solitaire (Klondike, draw 1 or 3), Mines (three sizes), Four in a Row and Chess (both against the board, at three levels), Bimaru (battleship solitaire, three sizes, every puzzle with one solution) |
| Claude | Your Claude Code usage, the 5-hour session and the week, from your own MQTT broker |
| Settings | Language, rotation, white on black (invert screen), sound, sleep, background refresh, screen lock (a PIN), WiFi, which apps show, software update |
| About | The project's website (with a QR code), source and videos; then firmware, memory, network, battery, sensors |

Everything is described in the [guide](docs/guide.md).

## Languages

The board speaks eleven languages: English, Español, Português, Français,
Deutsch, Italiano, Русский, Türkçe, Polski, Română and Українська. Pick one in the setup
app (its first step) or on the board in **Settings → Language**. It changes
every word on the screens, the day and month names, the decimal comma, the
on-screen keyboard (a page of the language's accented letters, or the
Russian or Ukrainian layout with a globe key for the Latin one), and the language the AI
answers in (notes, recipes, Quiz and Adventure) and listens for (speech to
text gets the language as a hint).

Text from the internet shows with its accents too: calendar events, notes,
recipes, quotes and the AI's answers in any of these languages, Latin or
Cyrillic. The fonts are Adafruit GFX's FreeSans and FreeSerif with a second
table of 340 letters each (Latin-1, Latin Extended-A, Romanian's ș ț,
Cyrillic, some punctuation), so a character outside them (Chinese, Arabic,
emoji) still becomes an ASCII stand-in or nothing; Ukrainian ґ, which the fonts
lack, shows as г.

Still in English for now: the setup app, the built-in quiz questions, the
built-in adventure story and the offline quotes. Adding a language, or a
word, is described in [CONTRIBUTING.md](CONTRIBUTING.md#languages);
corrections from native speakers are very welcome.

## Install

You flash Sticky OS once over USB; after that, updates come over WiFi.
Flashing replaces the firmware the board shipped with; Seeed's
[official web flasher](https://www.seeedstudio.com/sticky/playground/official-firmware/) puts it back whenever you like (see
[going back](docs/development.md#going-back-to-seeeds-firmware)).

1. Download `sticky-os-full.bin` (and `sticky-os-full.bin.sha256`) from the
   [latest release](https://github.com/Sticky-OS/sticky-os/releases/latest).
2. Install [esptool](https://docs.espressif.com/projects/esptool/) (needs
   Python 3):

       pip install esptool            # macOS, Linux
       py -m pip install esptool      # Windows

3. Plug the board into your computer with a USB-C cable that carries data.

   **Use 115200 baud for everything.** The board's USB-serial chip is only
   reliable at `--baud 115200`; faster speeds (460800, 921600) fail part
   way through. At that speed, 1 MB takes about 97 seconds.

4. **Optional: back up the original firmware.** You don't need a backup to
   go back: Seeed's [official web flasher](https://www.seeedstudio.com/sticky/playground/official-firmware/) puts the original firmware
   (v1.2.0) back at any time, from Chrome or Edge over USB. A backup of your
   own board is only worth it if you want to keep its exact state, such as
   its pairing with Seeed's app. It reads the whole 32 MB flash, so it takes
   about **50 minutes**. It contains your WiFi password and the device's cloud
   tokens, so keep it private.

   **macOS / Linux**

       esptool --chip esp32s3 --baud 115200 read-flash 0 0x2000000 factory-32mb.bin

   **Windows**

       py -m esptool --chip esp32s3 --port COM5 --baud 115200 read-flash 0 0x2000000 factory-32mb.bin

   The file should be exactly 33,554,432 bytes. If it stops part way, run it
   again.

5. Flash Sticky OS at address 0x0. The file is about 4 MB, so this takes
   about **3 to 4 minutes**:

   **macOS / Linux**

       shasum -a 256 -c sticky-os-full.bin.sha256      # should say OK
       esptool --chip esp32s3 --baud 115200 write-flash 0x0 sticky-os-full.bin

   **Windows** (the port is the board's COM port in Device Manager)

       certutil -hashfile sticky-os-full.bin SHA256    # compare with the .sha256 file
       py -m esptool --chip esp32s3 --port COM5 --baud 115200 write-flash 0x0 sticky-os-full.bin

   esptool finds the port by itself on macOS and Linux; add
   `--port /dev/ttyACM0` (or `/dev/cu.usbmodem…`) if you have several.

The board restarts into Sticky OS when it's done. esptool puts the board in
download mode by itself through the USB-C port. If it can't connect or stops
part way: make sure you used `--baud 115200`, try another cable or USB port,
close any other program that has the port open (a serial monitor, the setup
app, a browser tab with ESP Tool), and on Linux add yourself to the
`dialout` group.

**In the browser instead:** Espressif's
[ESP Tool](https://espressif.github.io/esptool-js/) runs in Chrome or Edge
on a computer: set the baud rate to **115200** before *Connect*, pick the
board's port, set the flash address to `0x0`, choose `sticky-os-full.bin`,
*Program*.

## Set up

The first start shows a welcome screen with the setup app's address and a
QR code. Open **<https://stickyos.org/setup/>** in Chrome or Edge on
a computer (Chrome on Android for Bluetooth) and connect:

- **over USB:** plug the board in and choose USB, or
- **over Bluetooth:** on the board, Settings → *Connect to the setup app*;
  it shows its name and a 6-digit code to type on the page.

The setup app runs in your browser and sends nothing anywhere but to your
board. In it:

- **WiFi:** the networks the board may join (you can also add one on the
  board, Settings → WiFi).
- **Weather:** found from the board's internet address, or a town you set.
- **Calendar** (optional): paste up to three calendars' secret iCal links,
  each with a label if you like. The board reads them itself every 30
  minutes, straight from the calendar service. Where to find the link:
  - *Google Calendar* (on a computer): Settings → pick the calendar under
    *Settings for my calendars* → *Integrate calendar* → **Secret address
    in iCal format**.
  - *iCloud*: in the Calendar app, the calendar's share button → turn on
    **Public Calendar** → copy the link (`webcal://…` is fine).
  - *Outlook / Microsoft 365*: Settings → Calendar → Shared calendars →
    **Publish a calendar** (*Can view all details*) → copy the ICS link.

  The link is a password to that calendar: the board keeps it and never
  sends it back. If one leaks, reset it in the calendar service.
- **OpenAI or OpenRouter key** (optional): voice notes, dictation, sorting
  notes, recipes, and AI quizzes and stories. Everything else works without
  it. The requests go from the board straight to the service the key is from
  (or a relay of your own), on your account there. With an OpenRouter key the
  board asks [free models](docs/guide.md#openrouter) first.
- **For power users** (optional): an MQTT broker (Claude usage, System Monitor, telemetry),
  InfluxDB (calendar events you write there yourself; merged with the
  links), your own CA, a relay on your network.
- **Photos:** crop, preview in the board's four greys, and send.

Passwords and keys can be written but never read back. Every setting is
listed in the [guide](docs/guide.md#the-settings).

## Updates

Settings → **Software update** on the board checks the project's GitHub
releases (once a day, and on *Check now*) and shows when a new version is
out; **Install** puts it on, checks it, and restarts. If a new version
doesn't start properly, the board goes back to the one before.

Installing by itself is **off by default** (releases aren't signed yet,
see [SECURITY.md](SECURITY.md)); turn on *Install updates automatically* in
the same place, or `update.auto` in the setup app, if you want it.

## Build from source

You need [arduino-cli](https://arduino.github.io/arduino-cli/), the ESP32
core 3.3.11 and three libraries:

    arduino-cli core update-index --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
    arduino-cli core install esp32:esp32@3.3.11 --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
    arduino-cli lib install "Adafruit BusIO@1.17.4" "Adafruit GFX Library@1.12.6" "PubSubClient@2.8"

    ./upload.sh build    # build only, into firmware/sticky-os/build
    ./upload.sh          # build and flash over USB

[docs/development.md](docs/development.md) has the rest: the hardware, the
flash layout, how updates and releases work. The setup protocol is in
[docs/protocol.md](docs/protocol.md); the website and setup app are in
`site/` (`node test/run.mjs` runs the setup app's tests); the calendar
parser's tests run on your computer with `firmware/test/ics/run.sh`,
the background refresh schedule's with `firmware/test/refresh/run.sh`, and
the rules of Solitaire, Mines, Four in a Row, Chess and the daily Sudoku and Nonogram with
`firmware/test/games/run.sh`.

## Contributing, security, licence

- [CONTRIBUTING.md](CONTRIBUTING.md): bugs, ideas, pull requests, the serial
  test commands.
- [SECURITY.md](SECURITY.md): how to report a problem privately, and what
  the board does and doesn't protect.
- [MIT licence](LICENSE). The screen and touch drivers in
  `firmware/sticky-os/src/sticky_drivers/` come from Seeed's open-source
  examples, also MIT.
- The rules of Solitaire, Mines, Four in a Row and Chess in
  `firmware/sticky-os/src/crossplay/` come from
  [CrossPlay](https://github.com/ma-r-s/crossplay) by Mario Ruiz, also MIT;
  Sticky OS draws them with its own screens. The chess pieces are the
  "celtic" set by Maurizio Monge
  ([chess-art](https://github.com/maurimo/chess-art)), MIT.
