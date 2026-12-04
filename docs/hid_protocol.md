# Specifiche DualSense HID (Bluetooth)

## Identificativi USB / Bluetooth
- **Vendor ID (Sony):** `0x054C`
- **Product ID (DualSense):** `0x0CE6`
- **Product ID (DualSense Edge):** `0x0DF2`

## Attivazione Bluetooth Extended Mode (`0x31`)
Via Bluetooth, il DualSense invia inizialmente pacchetti compatibilità (`Report ID 0x01`, 10 byte) che contengono solo stick e pulsanti base, disabilitando il controllo dei LED.

Per passare alla modalità completa (`Report ID 0x31`, 78 byte):
1. Aprire il device HID tramite `hid_open()`.
2. Leggere il Feature Report di calibrazione con `hid_get_feature_report()` passando `0x05` come primo byte (buffer da 41 byte).
3. Da quel momento il controller inizierà a inviare report di input con ID `0x31` (78 byte).

## Layout Input Report Bluetooth (`0x31` — 78 byte)
Rispetto al report USB (`0x01`), i dati utili in Bluetooth sono spostati avanti di 1 byte:

- `Byte 0`: Report ID (`0x31`)
- `Byte 1`: Sequence / Bluetooth header
- `Byte 2`: Stick Sinistro X (`0x00` = sinistra, `0x80` = centro, `0xFF` = destra)
- `Byte 3`: Stick Sinistro Y (`0x00` = alto, `0x80` = centro, `0xFF` = basso)
- `Byte 4`: Stick Destro X
- `Byte 5`: Stick Destro Y
- `Byte 6`: Grilletto L2 (`0x00` - `0xFF`)
- `Byte 7`: Grilletto R2 (`0x00` - `0xFF`)
- `Byte 9`: D-Pad (bit 0-3) + Quadrato, Croce, Cerchio, Triangolo (bit 4-7)
- `Byte 10`: L1, R1, L2 digital, R2 digital, Create, Options, L3, R3
- `Byte 11`: Tasto PS (bit 0), Touchpad Click (bit 1), Mute (bit 2)

## Output Report Bluetooth (`0x31` — 78 byte) e CRC-32
Per aggiornare la barra LED via Bluetooth, si invia un report da 78 byte con ID `0x31`.
Il DualSense scarta qualsiasi pacchetto Bluetooth privo di checksum valido negli ultimi 4 byte (`Byte 74..77`):
- L'algoritmo è un **CRC-32 standard** calcolato anteponendo il byte seed `0xA2` all'intero buffer (`[0xA2, byte_0, ..., byte_73]`).