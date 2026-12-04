# DualSense-MouseToggler

Utility leggera in **C++20** per affiancare **Steam Big Picture Mode** su Windows (con architettura predisposta per macOS e Linux): permette di commutare al volo il controller **Sony DualSense (PS5)** tra il normale utilizzo su Steam e una modalità **Mouse & Tastiera** tramite una combinazione di tasti.

Ottimizzato per l'uso via **Bluetooth**.

## Come funziona

Il software resta in ascolto passivo del controller senza interferire con Steam Input:

1. **Modalità Pass-Through (Default):** il programma non invia alcun comando al sistema operativo. Steam Big Picture gestisce il DualSense nativamente.
2. **Attivazione Modalità Mouse:** premendo la combinazione configurata (default: **`Create + Options`**), il mapper intercetta gli input e muove il cursore di Windows. La barra LED del DualSense cambia colore (es. **Ciano**) per confermare l'attivazione.
3. **Ritorno a Steam:** ripremendo la stessa combinazione, l'emulazione mouse/tastiera si disattiva, il LED torna allo stato precedente e il controllo ritorna completamente a Steam.

## Architettura

```text
                  ┌──────────────────────────────────┐
                  │         State Machine            │
                  │  [PASS-THROUGH] <══> [MOUSE]     │
                  │     (Toggle: Create + Options)   │
                  └────────────────┬─────────────────┘
                                   │ (solo in MOUSE mode)
                                   ▼
[DualSense BT] ──► [HID Parser] ──► [Mapping Engine] ──► [Win32 SendInput]
   (hidapi)        (Report 0x31)    (Deadzone & Curve)    (Mouse/Tastiera)
```

- **`src/device/`** — Gestione connessione Bluetooth via `hidapi`, attivazione Extended Mode (`0x31`), parsing pacchetti e controllo barra LED (con calcolo CRC-32).
- **`src/engine/`** — Macchina a stati (Pass-Through / Mouse Mode), rilevamento combinazione di toggle (*chord*), deadzone e curve di accelerazione del cursore.
- **`src/virtual_input/`** — Astrazione multipiattaforma per inviare eventi mouse e tastiera al sistema operativo (`Win32 SendInput` su Windows; predisposto per `CoreGraphics` su macOS e `uinput` su Linux).

## Struttura della repository

```text
DualSense-MouseToggler/
├── .github/
│   ├── workflows/
│   │   └── ci.yml
│   └── pull_request_template.md
├── config/
│   └── mouse_mode.json         # Combinazione toggle, sensibilità e mappatura tasti
├── docs/
│   ├── hid_protocol.md         # Note su Bluetooth Extended Mode (0x31) e CRC-32
│   └── steam_integration.md    # Scelta delle combinazioni e convivenza con Steam
├── src/
│   ├── device/                 # Comunicazione HID DualSense
│   ├── engine/                 # State machine, chord detector, curve cursore
│   ├── virtual_input/          # Astrazione OS (win32 / macos / linux)
│   └── main.cpp                # Entry point
├── tests/                      # Test unitari su parsing byte, CRC-32 e curve
├── .clang-format
├── .gitignore
├── CMakeLists.txt
├── CMakePresets.json
├── LICENSE
└── README.md
```

## Mappatura predefinita in Modalità Mouse

| Input DualSense | Azione Windows |
| :--- | :--- |
| **`Create + Options`** | Attiva / Disattiva Modalità Mouse |
| **Stick Sinistro** | Movimento cursore |
| **Stick Destro** | Scroll verticale e orizzontale |
| **Click Touchpad** | Apre / Chiude tastiera virtuale |
| **R2** o **Croce (✕)** | Click sinistro mouse |
| **L2** o **Cerchio (○)** | Click destro mouse |
| **D-Pad** | Frecce direzionali tastiera |
| **Triangolo (△)** | `Invio` (Enter) |
| **Quadrato (□)** | `Esc` |

## Requisiti di compilazione (Windows)

- **Visual Studio 2022** (con workload *Sviluppo di applicazioni desktop con C++* e supporto CMake)
- **CMake** 3.20 o superiore

## Roadmap

- [ ] **Fase 1 — Connessione Bluetooth & LED:** rilevamento DualSense (`VID 0x054C / PID 0x0CE6`), attivazione report esteso `0x31` e cambio colore barra LED.
- [ ] **Fase 2 — State Machine & Toggle:** rilevamento pulito della combinazione `Create + Options` (con *debounce* per evitare attivazioni ripetute).
- [ ] **Fase 3 — Emulazione Mouse & Tastiera (Windows):** movimento cursore con deadzone, click sinistro/destro, scroll, tasti principali e tastiera virtuale tramite `SendInput`.
- [ ] **Fase 4 — Tuning & Configurazione:** caricamento impostazioni da `config/mouse_mode.json` e curve di risposta del cursore.
- [ ] **Fase 5 — Multipiattaforma:** backend `virtual_input` per **macOS** e **Linux**.

## Licenza

Distribuito sotto licenza MIT. Consulta il file `LICENSE` per i dettagli.